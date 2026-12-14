#pragma once
// CrystalAura Optimizado (Eclipse) - 1 tick, umbral 0.5, precision y bajo costo por tick

static uint32_t g_caTick = 0;
static uint32_t g_caLastPlace = 0;
static uint32_t g_caLastBreak = 0;
static bool g_caWas = false;
static bool g_caPendActive = false;
static vec3_ti g_caPendCell{0, 0, 0};
static uint32_t g_caPendTick = 0;

static void CaReset() {
	g_caWas = false;
	g_caLastPlace = 0;
	g_caLastBreak = 0;
	g_caPendActive = false;
	g_caPendCell = vec3_ti{0, 0, 0};
	g_caPendTick = 0;
}

static bool CaValidEnemy(const AcEntity& e) {
	return !e.self && e.rid != 0 && e.health > 0 && !e.fake;
}

static float CaDistSqPointToBox(const glm::vec3& p, const GaxBox& box) {
	const float x = ImClamp(p.x, box.lower.x, box.upper.x);
	const float y = ImClamp(p.y, box.lower.y, box.upper.y);
	const float z = ImClamp(p.z, box.lower.z, box.upper.z);
	const float dx = p.x - x, dy = p.y - y, dz = p.z - z;
	return dx * dx + dy * dy + dz * dz;
}

static void CrystalAuraOnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm) {
	if (!crystalAura) {
		if (g_caWas) CaReset();
		return;
	}
	g_caWas = true;
	g_caTick++;
	AcClearExpCache();
	if (caIDPredict) AcxNoteIds(level);
	if (panic || inMenu || !lp || !level || !gm || !GaxValid(lp) || lp->getHealth() <= 0) return;

	BlockSource* region = lp->getDimensionBlockSource();
	if (!region) return;

	const float collectRange = ImMax(caBreakRange, caPlaceRange) + 1.0f;
	std::vector<AcEntity> targets;
	for (AcEntity& e : AcCollectTargets(lp, level, collectRange + 2.0f, false)) {
		if (CaValidEnemy(e)) targets.push_back(e);
	}
	if (targets.empty()) {
		g_caPendActive = false;
		return;
	}

	std::sort(targets.begin(), targets.end(), [](const AcEntity& a, const AcEntity& b) {
		const float scoreA = a.dist - (float)a.health * 0.04f;
		const float scoreB = b.dist - (float)b.health * 0.04f;
		return scoreA < scoreB;
	});
	if (targets.size() > 3) targets.resize(3);

	std::vector<AcEntity> crystals = AcCollectCrystals(lp, level, collectRange);
	std::vector<GaxBox> boxes = AcCollectBoxes(level, lp);

	if (g_caPendActive) {
		bool seen = false;
		for (const AcEntity& c : crystals) {
			if ((int)floorf(c.pos.x) == g_caPendCell.x &&
			    (int)floorf(c.pos.z) == g_caPendCell.z &&
			    (int)floorf(c.pos.y - 1.0f) == g_caPendCell.y) {
				seen = true;
				break;
			}
		}
		if (seen || (g_caTick - g_caPendTick >= 2)) {
			g_caPendActive = false;
		}
	}

	const uint32_t minTicks = (uint32_t)ImMax(0, caMinTicks);
	const bool eating = !caWhileEating && AcEatingActive(lp);
	const GaxV3 eye = GaxPos(lp);
	const glm::vec3 eyeVec(eye.x, eye.y, eye.z);
	const GaxBox selfBox = GaxAABB(lp);
	const uint64_t selfRid = AcRuntimeId(lp);
	const float breakRangeSq = caBreakRange * caBreakRange;
	const float minEnemyDmg = ImMin(caEnemyDamage, 0.5f);

	bool broke = false;
	uint64_t brokenRid = 0;
	glm::vec3 lastAimPos(0.0f);
	bool hasAimed = false;

	void* ci = (void*)CI;
	AcSlotsBegin(lp);

	// 1. ROTURA
	if (!eating && caBreak && (g_caTick - g_caLastBreak >= minTicks)) {
		AcEntity* best = nullptr;
		float bestScore = -1e9f;

		for (AcEntity& c : crystals) {
			if (!c.actor) continue;
			const glm::vec3 exp(c.pos.x, c.pos.y, c.pos.z);
			if (CaDistSqPointToBox(eyeVec, c.box) > breakRangeSq) continue;

			const float selfD = AcDamage(selfBox, exp, AcSeenPercentCached(selfRid, region, selfBox, exp));
			if (selfD > caSelfDamage) continue;

			float maxDmg = 0.0f;
			float bestDistSq = 1e9f;
			for (const AcEntity& t : targets) {
				const float d = AcDamage(t.box, exp, AcSeenPercentCached(t.rid, region, t.box, exp));
				const float dSq = CaDistSqPointToBox(exp, t.box);
				if (d > maxDmg || (fabsf(d - maxDmg) < 0.05f && dSq < bestDistSq)) {
					maxDmg = d;
					bestDistSq = dSq;
				}
			}

			if (maxDmg < minEnemyDmg) continue;
			const float score = (maxDmg - selfD * 0.25f) - bestDistSq * 0.01f;
			if (score > bestScore) {
				bestScore = score;
				best = &c;
			}
		}

		if (best && best->actor) {
			const glm::vec3 aimTarget(best->pos.x, best->pos.y, best->pos.z);
			if (caRotate) {
				AcAimAt(eye, aimTarget);
				lastAimPos = aimTarget;
				hasAimed = true;
			}
			AcAttack(gm, best->actor);
			lp->swing();
			broke = true;
			brokenRid = best->rid;
			g_caLastBreak = g_caTick;
		}
	}

	if (broke && brokenRid != 0) {
		crystals.erase(
			std::remove_if(crystals.begin(), crystals.end(), [brokenRid](const AcEntity& c) { return c.rid == brokenRid; }),
			crystals.end());
	}

	// 2. COLOCACION
	if (!eating && caPlace && AcHasItem(lp, Ac::NameEndCrystal) && (g_caTick - g_caLastPlace >= minTicks)) {
		std::unordered_set<uint64_t> used;
		std::vector<AcPlaceCand> cands;

		AcScanPlaces(region, lp, targets[0], caPlaceRange, 0.0f, false, boxes, crystals, used, cands);
		if (cands.empty() && targets.size() > 1) {
			AcScanPlaces(region, lp, targets[1], caPlaceRange, 0.0f, false, boxes, crystals, used, cands);
		}

		const AcPlaceCand* pick = nullptr;
		float bestPickScore = -1e9f;
		for (const AcPlaceCand& c : cands) {
			if (c.enemy < minEnemyDmg || c.self > caSelfDamage) continue;
			float minDistSq = 1e9f;
			for (const AcEntity& t : targets) {
				const float dSq = CaDistSqPointToBox(c.explosion, t.box);
				if (dSq < minDistSq) minDistSq = dSq;
			}
			const float score = (c.enemy - c.self * 0.25f) - minDistSq * 0.01f;
			if (score > bestPickScore) {
				bestPickScore = score;
				pick = &c;
			}
		}

		if (pick) {
			const int slot = AcSwitchSlot(lp, ci, caSwitch, Ac::NameEndCrystal);
			if (slot >= 0) {
				if (caRotate) {
					const float dx = pick->explosion.x - lastAimPos.x;
					const float dy = pick->explosion.y - lastAimPos.y;
					const float dz = pick->explosion.z - lastAimPos.z;
					if (!hasAimed || (dx * dx + dy * dy + dz * dz) > 0.04f) {
						AcAimAt(eye, pick->explosion);
						lastAimPos = pick->explosion;
						hasAimed = true;
					}
				}

				OffhandFn<void (*)(void*, const void*, unsigned char, bool)>(Ac::GameModeBuildBlock)(
					(void*)gm, &pick->base, 0, false);

				g_caPendCell = pick->base;
				g_caPendTick = g_caTick;
				g_caPendActive = true;
				g_caLastPlace = g_caTick;

				// Multiplace en (0, 0, +1) relativo a pick->base si hay obsidiana en (0, 0, -1)
				const vec3_ti sideCell{pick->base.x, pick->base.y, pick->base.z + 1};
				const vec3_ti backCell{pick->base.x, pick->base.y, pick->base.z - 1};
				Block* backBlock = AcBlockAt(region, backCell);
				const bool hasObsidianBack = backBlock && !AcIsAir(backBlock) && AcIsObsidian(backBlock);

				if (hasObsidianBack) {
					for (const AcPlaceCand& c : cands) {
						if (c.base.x == sideCell.x && c.base.y == sideCell.y && c.base.z == sideCell.z) {
							if (c.enemy >= minEnemyDmg && c.self <= caSelfDamage) {
								if (caRotate) {
									AcAimAt(eye, c.explosion);
								}
								OffhandFn<void (*)(void*, const void*, unsigned char, bool)>(Ac::GameModeBuildBlock)(
									(void*)gm, &c.base, 0, false);
								g_caPendCell = c.base;
								g_caPendTick = g_caTick;
								g_caPendActive = true;
							}
							break;
						}
					}
				}

#if defined(__aarch64__)
				if (caIDPredict && g_acxLastId != 0) {
					const int n = ImClamp(caIDPackets, 1, 8);
					for (int i = 1; i <= n; i++) {
						AcxSendIdAttack(lp, g_acxLastId + (uint64_t)i);
					}
				}
#endif
			}
		}
	}

	AcSlotsEnd(lp, ci);
}

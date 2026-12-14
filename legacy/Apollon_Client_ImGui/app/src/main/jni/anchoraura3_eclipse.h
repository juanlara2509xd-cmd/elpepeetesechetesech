#pragma once
// AnchorAura3 (portado de Santagrifa, modulo propio del dev) a Eclipse.
// Nucleo: colocar, cargar y explotar con los tres modos (Normal, Speed, ClaudeCodeMode),
// mapa sombra (no vuelve a cargar lo que ya cargo), prioridad Distancia / Dano, EatStop y Swap.
// Las anclas que coloca se registran en AnchorHelper (AhRegister), para que las cargue y explote en bucle.
// v30: Seguro (Ratio / Dano peligroso), Extrapolar, Autotest, Proximidad, prioridad por dano real,
// espera de PacketMine, render (con fade y dano). El pilar de soporte va en pillar_eclipse.h.
// v47: prediccion con aceleracion (parabola) en Aa3Predicted; el rastreo guarda la aceleracion.

struct Aa3Shadow { vec3_ti pos{0, 0, 0}; int level = 0; bool used = false; };
struct Aa3Det { vec3_ti pos{0, 0, 0}; uint32_t readyTick = 0; bool used = false; };

struct Aa3Track {
	uint64_t rid = 0;
	GaxV3 last{0, 0, 0};
	GaxV3 vel{0, 0, 0};
	GaxV3 accel{0, 0, 0};
	bool used = false;
	int seen = 0;
};

static Aa3Shadow g_aa3Shadow[16];
static Aa3Det g_aa3Det[8];
static Aa3Track g_aa3Track[16];
static int g_aa3Frame = 0;
static int g_aa3PlaceIncr = 0;
static int g_aa3ChargeIncr = 0;
static bool g_aa3Was = false;
static ExOverlay g_aa3Overlay;
static std::vector<ExMark> g_aa3Marks;

static void Aa3Reset() {
	for (auto& s : g_aa3Shadow) s.used = false;
	for (auto& d : g_aa3Det) d.used = false;
	for (auto& k : g_aa3Track) k.used = false;
	g_aa3PlaceIncr = 0;
	g_aa3ChargeIncr = 0;
	g_aa3Marks.clear();
	ExPublish(g_aa3Overlay, {});
}

static Aa3Shadow* Aa3Find(const vec3_ti& p) {
	for (auto& s : g_aa3Shadow) if (s.used && ExSameCell(s.pos, p)) return &s;
	return nullptr;
}

static void Aa3RemoveShadow(const vec3_ti& p) {
	if (Aa3Shadow* s = Aa3Find(p)) s->used = false;
}

static Aa3Shadow* Aa3Alloc(const vec3_ti& p) {
	Aa3Shadow* slot = nullptr;
	for (auto& s : g_aa3Shadow) if (!s.used) { slot = &s; break; }
	if (!slot) slot = &g_aa3Shadow[0];
	slot->used = true;
	slot->pos = p;
	slot->level = 0;
	return slot;
}

static void Aa3QueueDetonate(const vec3_ti& p, uint32_t readyTick) {
	for (auto& d : g_aa3Det) {
		if (d.used && ExSameCell(d.pos, p)) {
			if (readyTick < d.readyTick) d.readyTick = readyTick;
			return;
		}
	}
	for (auto& d : g_aa3Det) {
		if (!d.used) { d.used = true; d.pos = p; d.readyTick = readyTick; return; }
	}
	g_aa3Det[0] = Aa3Det{p, readyTick, true};
}

static Aa3Track* Aa3TrackOf(uint64_t rid) {
	for (auto& k : g_aa3Track) if (k.used && k.rid == rid) return &k;
	return nullptr;
}

static void Aa3TrackUpdate(const AcEntity& t) {
	Aa3Track* k = Aa3TrackOf(t.rid);
	if (!k) {
		for (auto& c : g_aa3Track) if (!c.used) { k = &c; break; }
		if (!k) {
			k = &g_aa3Track[0];
			for (auto& c : g_aa3Track) if (c.seen < k->seen) k = &c;
		}
		*k = Aa3Track();
		k->used = true;
		k->rid = t.rid;
		k->last = t.pos;
		k->seen = g_aa3Frame;
		return;
	}
	GaxV3 newVel{t.pos.x - k->last.x, t.pos.y - k->last.y, t.pos.z - k->last.z};
	const float lenSq = newVel.x * newVel.x + newVel.y * newVel.y + newVel.z * newVel.z;
	if (!std::isfinite(lenSq) || lenSq > 4.0f) {
		newVel = GaxV3{0, 0, 0};
	}
	k->accel = GaxV3{newVel.x - k->vel.x, newVel.y - k->vel.y, newVel.z - k->vel.z};
	k->vel = newVel;
	k->last = t.pos;
	k->seen = g_aa3Frame;
}

static AcEntity Aa3Predicted(const AcEntity& t) {
	if (!aa3Extrapolate || t.self) return t;
	const Aa3Track* k = Aa3TrackOf(t.rid);
	if (!k) return t;
	const float n = (float)ImClamp(aa3ExtrapolateTicks, 1, 5);
	const float accFactor = 0.25f * n * n;
	const GaxV3 d{
		ImClamp(k->vel.x * n + k->accel.x * accFactor, -3.5f, 3.5f),
		ImClamp(k->vel.y * n + k->accel.y * accFactor, -2.0f, 2.0f),
		ImClamp(k->vel.z * n + k->accel.z * accFactor, -3.5f, 3.5f)
	};
	AcEntity p = t;
	p.pos = GaxV3{t.pos.x + d.x, t.pos.y + d.y, t.pos.z + d.z};
	p.box.lower = GaxV3{t.box.lower.x + d.x, t.box.lower.y + d.y, t.box.lower.z + d.z};
	p.box.upper = GaxV3{t.box.upper.x + d.x, t.box.upper.y + d.y, t.box.upper.z + d.z};
	return p;
}

static bool Aa3CellOk(BlockSource* region, const GaxV3& eye, const AcEntity& e, const vec3_ti& cell) {
	if (ExDistToBlock(eye, cell) > (float)aa3PlaceRange) return false;
	if (!AcIsAir(AcBlockAt(region, cell))) return false;
	if (!ExHasSupport(region, cell.x, cell.y, cell.z)) return false;
	const float eps = 0.001f;
	const float x0 = (float)cell.x, y0 = (float)cell.y, z0 = (float)cell.z;
	const GaxBox& b = e.box;
	if (b.upper.x > x0 + eps && b.lower.x < x0 + 1.0f - eps &&
	    b.upper.y > y0 + eps && b.lower.y < y0 + 1.0f - eps &&
	    b.upper.z > z0 + eps && b.lower.z < z0 + 1.0f - eps) return false;
	return true;
}

static bool Aa3Place(LocalPlayer* lp, BlockSource* region, GameMode* gm, const vec3_ti& cell) {
	if (aa3Mode == 0 && g_aa3PlaceIncr < aa3PlaceDelay) { g_aa3PlaceIncr++; return false; }
	g_aa3PlaceIncr = 0;
	vec3_ti clicked{0, 0, 0};
	unsigned char face = 0;
	if (!ExAnchor(region, cell, clicked, face)) return false;
	void* ci = (void*)CI;
	if (aa3Swap && AcSwitchSlot(lp, ci, aaSwitch, Ex::NameRespawnAnchor) < 0) return false;
	AcAimAt(GaxPos(lp), ExCenterOf(cell));
	ExBuildAt(gm, clicked, face);
	Aa3Alloc(cell);
	AhRegister(cell);
	return true;
}

static bool Aa3Charge(LocalPlayer* lp, BlockSource* region, GameMode* gm, const vec3_ti& cell) {
	Block* blk = AcBlockAt(region, cell);
	if (!ExIsAnchorBlock(blk)) {
		Aa3RemoveShadow(cell);
		return false;
	}
	Aa3Shadow* sh = Aa3Find(cell);
	const int realCharge = ExAnchorCharge(blk);
	if (realCharge >= 1) {
		if (sh) sh->level = realCharge;
		return true;
	}
	if (sh && sh->level >= 1) return true;
	if (aa3Mode == 0) {
		if (g_aa3ChargeIncr < aa3BreakDelay) { g_aa3ChargeIncr++; return false; }
		g_aa3ChargeIncr = 0;
	}
	vec3_ti clicked{0, 0, 0};
	unsigned char face = 0;
	if (!ExAnchor(region, cell, clicked, face)) return false;
	void* ci = (void*)CI;
	if (aa3Swap && AcSwitchSlot(lp, ci, aaSwitch, Ex::NameGlowstone) < 0) return false;
	AcAimAt(GaxPos(lp), ExCenterOf(cell));
	ExBuildAt(gm, clicked, face);
	if (!sh) sh = Aa3Alloc(cell);
	sh->level = std::min(4, sh->level + 1);
	return true;
}

static bool Aa3Explode(LocalPlayer* lp, BlockSource* region, GameMode* gm, const vec3_ti& cell) {
	Block* blk = AcBlockAt(region, cell);
	if (!ExIsAnchorBlock(blk)) {
		Aa3RemoveShadow(cell);
		return true;
	}
	vec3_ti clicked{0, 0, 0};
	unsigned char face = 0;
	if (!ExAnchor(region, cell, clicked, face)) return false;
	void* ci = (void*)CI;
	int slot = ExNonGlowstoneSlot(lp);
	if (slot < 0) return false;
	if (aa3Swap) {
		slot = ExSwitchTo(lp, ci, aaSwitch, slot);
		if (slot < 0) return false;
	}
	AcAimAt(GaxPos(lp), ExCenterOf(cell));
	ExBuildAt(gm, clicked, face);
	if (Aa3Shadow* s = Aa3Find(cell)) s->level = 0;
	return true;
}

static void Aa3Sequence(LocalPlayer* lp, BlockSource* region, GameMode* gm, const vec3_ti& cell) {
	Block* blk = AcBlockAt(region, cell);
	const bool there = ExIsAnchorBlock(blk) || Aa3Find(cell) != nullptr;
	if (aa3Mode == 0) {
		if (!there) Aa3Place(lp, region, gm, cell);
		if (Aa3Charge(lp, region, gm, cell)) Aa3Explode(lp, region, gm, cell);
	} else if (aa3Mode == 1) {
		const bool ok = there ? true : Aa3Place(lp, region, gm, cell);
		if (ok && Aa3Charge(lp, region, gm, cell)) Aa3Explode(lp, region, gm, cell);
	} else {
		const bool ok = there ? true : Aa3Place(lp, region, gm, cell);
		if (ok && Aa3Charge(lp, region, gm, cell)) {
			const bool hasCharge = ExAnchorCharge(AcBlockAt(region, cell)) >= 1 ||
			                       (Aa3Find(cell) != nullptr && Aa3Find(cell)->level >= 1);
			Aa3QueueDetonate(cell, hasCharge ? g_acTick : (g_acTick + 1));
		}
	}
}

static void Aa3Damage(BlockSource* region, const AcEntity& t, const AcEntity* self, const vec3_ti& cell, float& enemy, float& selfD) {
	enemy = ExDamageTo(t, region, ExCenterOf(cell), nullptr);
	selfD = self ? ExDamageTo(*self, region, ExCenterOf(cell), nullptr) : 0.0f;
}

static bool Aa3Safe(const AcEntity& t, float enemy, float selfD) {
	if (!aa3Safety || t.self) return true;
	if (selfD > aa3DangerDmg) return false;
	if (selfD * aa3Ratio > enemy) return false;
	return true;
}

static float Aa3Score(BlockSource* region, const AcEntity& t) {
	const vec3_ti head{(int)floorf(t.pos.x), (int)floorf(t.pos.y) + 1, (int)floorf(t.pos.z)};
	return ExDamageTo(t, region, ExCenterOf(head), nullptr);
}

static void Aa3Mark(const vec3_ti& cell, float enemy, float selfD) {
	ExMark m = ExMarkCell(cell, EXM_ANCHOR, 0);
	if (aa3RenderDmg) { m.enemy = enemy; m.self = selfD; }
	g_aa3Marks.clear();
	g_aa3Marks.push_back(m);
}

static void Aa3Tick(LocalPlayer* lp, Level* level, GameMode* gm) {
	if (!anchorAura3 || panic || inMenu || !lp || !gm || !GaxValid(lp) || lp->getHealth() <= 0) {
		if (g_aa3Was) {
			g_aa3Was = false;
			Aa3Reset();
		}
		return;
	}
	g_aa3Was = true;

	static int s_pmTick = 0, s_pmResume = -1000000;
	++s_pmTick;
	const bool pmBusy = PmActive();
	if (pmBusy) s_pmResume = s_pmTick + aa3PacketMineWait;
	if (aa3PacketMineReq && (pmBusy || s_pmTick < s_pmResume)) return;

	if (aa3EatStop && AcEatingActive(lp)) return;
	BlockSource* region = lp->getDimensionBlockSource();
	if (!region) return;

	void* ci = (void*)CI;
	bool began = false;
	auto begin = [&]() { if (!began) { AcSlotsBegin(lp); began = true; } };

	for (auto& d : g_aa3Det) {
		if (!d.used) continue;
		if (!ExIsAnchorBlock(AcBlockAt(region, d.pos))) { Aa3RemoveShadow(d.pos); d.used = false; continue; }
		if (g_acTick < d.readyTick) continue;
		begin();
		if (Aa3Explode(lp, region, gm, d.pos)) d.used = false;
	}

	std::vector<AcEntity> targets = AcCollectTargets(lp, level, (float)aa3TargetRange, aa3SelfTest);
	if (targets.empty()) {
		if (began) AcSlotsEnd(lp, ci);
		return;
	}

	// `targets` no se reordena: el puntero a `self` sigue siendo valido.
	const AcEntity* self = nullptr;
	for (const AcEntity& e : targets) {
		if (e.self) { self = &e; break; }
	}
	if (!self && aa3SelfTest) {
		static std::vector<AcEntity> s_selfList;
		s_selfList = AcCollectTargets(lp, level, 2.0f, true);
		for (const AcEntity& e : s_selfList) {
			if (e.self) { self = &e; break; }
		}
	}

	for (const AcEntity& raw : targets) Aa3TrackUpdate(raw);

	std::vector<AcEntity> predTargets;
	predTargets.reserve(targets.size());
	for (const AcEntity& raw : targets) predTargets.push_back(Aa3Predicted(raw));

	if (aa3Priority == 1) {
		std::stable_sort(predTargets.begin(), predTargets.end(), [&](const AcEntity& a, const AcEntity& b) {
			return Aa3Score(region, a) > Aa3Score(region, b);
		});
	} else {
		std::stable_sort(predTargets.begin(), predTargets.end(), [](const AcEntity& a, const AcEntity& b) {
			const float scoreA = a.dist - (float)a.health * 0.04f;
			const float scoreB = b.dist - (float)b.health * 0.04f;
			return scoreA < scoreB;
		});
	}

	const GaxV3 eye = GaxPos(lp);
	const float maxProxSq = ((float)aa3Proximity + 1.5f) * ((float)aa3Proximity + 1.5f);

	for (size_t idx = 0; idx < predTargets.size(); ++idx) {
		const AcEntity& t = predTargets[idx];
		const int bx = (int)floorf(t.pos.x), by = (int)floorf(t.pos.y) - 1, bz = (int)floorf(t.pos.z);

		vec3_ti bestExisting{0, 0, 0};
		float bestExistingScore = -1e9f, bestExistingEnemy = -1.0f, bestExistingSelf = 0.0f;
		const int span = ImClamp(aa3Proximity, 1, 5);

		for (int dy = 0; dy <= span; dy++)
		for (int dx = -span; dx <= span; dx++)
		for (int dz = -span; dz <= span; dz++) {
			const vec3_ti cell{bx + dx, by + dy, bz + dz};
			Block* cb = AcBlockAt(region, cell);
			if (!ExIsAnchorBlock(cb) && !Aa3Find(cell)) continue;
			float enemy = 0.0f, selfD = 0.0f;
			Aa3Damage(region, t, self, cell, enemy, selfD);
			if (enemy < aa3EnemyDmg) continue;
			if (self && !t.self && selfD > aa3SelfDmg) continue;
			if (!Aa3Safe(t, enemy, selfD)) continue;
			const float exScore = enemy - 0.35f * selfD;
			if (exScore > bestExistingScore) {
				bestExistingScore = exScore;
				bestExistingEnemy = enemy;
				bestExisting = cell;
				bestExistingSelf = selfD;
			}
		}
		if (bestExistingEnemy >= 0.0f) {
			begin();
			Aa3Mark(bestExisting, bestExistingEnemy, bestExistingSelf);
			Aa3Sequence(lp, region, gm, bestExisting);
			break;
		}

		const vec3_ti headPos{bx, by + 2, bz};
		Block* headBlock = AcBlockAt(region, headPos);
		const bool sidesOnly = AcBlockIs(headBlock, "obsidian") || AcBlockIs(headBlock, "bedrock");
		std::vector<vec3_ti> cands;
		if (sidesOnly) {
			cands = {
				{bx + 1, by + 2, bz}, {bx - 1, by + 2, bz}, {bx, by + 2, bz + 1}, {bx, by + 2, bz - 1},
				{bx + 1, by + 1, bz}, {bx - 1, by + 1, bz}, {bx, by + 1, bz + 1}, {bx, by + 1, bz - 1}
			};
		} else {
			cands = {
				{bx, by + 2, bz}, {bx + 1, by + 1, bz}, {bx - 1, by + 1, bz}, {bx, by + 1, bz + 1},
				{bx, by + 1, bz - 1}, {bx + 1, by, bz}, {bx - 1, by, bz}, {bx, by, bz + 1}, {bx, by, bz - 1}
			};
		}

		bool found = false;
		vec3_ti best{0, 0, 0};
		float bestScore = -1e9f, bestEnemy = -1.0f, bestSelf = 0.0f;
		for (const vec3_ti& cell : cands) {
			const float px = (float)cell.x + 0.5f - t.pos.x;
			const float py = (float)cell.y + 0.5f - t.pos.y;
			const float pz = (float)cell.z + 0.5f - t.pos.z;
			if ((px * px + py * py + pz * pz) > maxProxSq) continue;
			if (!Aa3CellOk(region, eye, t, cell)) continue;
			vec3_ti clicked{0, 0, 0};
			unsigned char face = 0;
			if (!ExAnchor(region, cell, clicked, face)) continue;
			float enemy = 0.0f, selfD = 0.0f;
			Aa3Damage(region, t, self, cell, enemy, selfD);
			if ((!t.self && selfD >= aa3SelfDmg) || enemy < aa3EnemyDmg) continue;
			if (!Aa3Safe(t, enemy, selfD)) continue;
			const float candScore = enemy - 0.35f * selfD;
			if (candScore > bestScore) {
				bestScore = candScore;
				bestEnemy = enemy;
				best = cell;
				bestSelf = selfD;
				found = true;
			}
		}
		if (found) {
			begin();
			Aa3Mark(best, bestEnemy, bestSelf);
			Aa3Sequence(lp, region, gm, best);
			break;
		}

		if (aa3Support) {
			if (began) { AcSlotsEnd(lp, ci); began = false; }
			const GaxV3 eyeP = GaxPos(lp);
			PilBuildPillar(lp, gm, region, eyeP, t);
		}
		if (aa3Priority != 1) break;
	}
	if (began) AcSlotsEnd(lp, ci);
}

static void AnchorAura3OnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm) {
	++g_aa3Frame;
	for (auto& k : g_aa3Track) if (k.used && k.seen + 3 < g_aa3Frame) k.used = false;
	g_aa3Marks.clear();
	Aa3Tick(lp, level, gm);
	ExPublish(g_aa3Overlay, (anchorAura3 && aa3Render) ? g_aa3Marks : std::vector<ExMark>());
}

static void RenderAnchorAura3(ImDrawList* dl) {
	ExRenderOverlay(dl, g_aa3Overlay, anchorAura3 && aa3Render, aa3Fade, blastFillColor, blastLineColor);
}

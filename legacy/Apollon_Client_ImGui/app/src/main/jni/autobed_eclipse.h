#pragma once
// AutoBed: pone camas junto al rival y las hace explotar. Portado del BedAura
// de GatoClient con las rutas de la suite.
//
//   - Solo explotan en el Nether y el End (en el Overworld la cama fija el
//     spawn): la dimension sale de la vtable del Dimension del BlockSource.
//   - Una cama son dos celdas: el pie (donde se hace clic) y la cabeza, que va
//     hacia donde mira el jugador. Las dos tienen que ser de aire, con un
//     bloque macizo debajo y libres de entidades. El pie se apoya en un vecino
//     que no reaccione al clic (nada de cofres ni mesas).
//   - Orientacion (ExRunBed): el servidor usa el yaw del ultimo paquete de
//     movimiento que proceso, y el paquete de un tick sale DESPUES de la
//     colocacion de ese tick. Por eso, con Rotacion, el modulo primero apunta
//     el yaw (spoof del PlayerAuthInputPacket) y coloca al tick siguiente, ya
//     con el yaw entregado. Sin Rotacion coloca de inmediato y la cabeza queda
//     donde caiga.
//   - Dano de la explosion (potencia 5, radio 10) en el pie y en la cabeza: al
//     rival se le cuenta el menor de los dos y a ti el mayor, para no
//     equivocarse con el centro exacto.
//   - Colocar -> explotar en el mismo tick si el cliente ya ve la cama; si no,
//     se retoma al tick siguiente con la cama "viva". Las camas que ya estan
//     junto al rival tambien son candidatas: se explotan antes de poner otra.
//   - Render: la cama se dibuja plana y orientada, con la almohada en la
//     cabeza, desliza entre posiciones y muestra el dano; al explotar deja una
//     onda.

enum AutoBedStatus {
	AB_ST_IDLE, AB_ST_NO_TARGET, AB_ST_OVERWORLD, AB_ST_NO_BED, AB_ST_NO_SPOT, AB_ST_LOW_DAMAGE,
	AB_ST_SELF_DAMAGE, AB_ST_WORKING, AB_ST_AIMING, AB_ST_PAUSED, AB_ST_NO_SWITCH,
};
static std::atomic<int> g_abStatus{AB_ST_IDLE};
static std::atomic<int> g_abStatLow{0}, g_abStatSelf{0};

static std::string AutoBedStatusText() {
	switch (g_abStatus.load()) {
		case AB_ST_NO_TARGET: return T(S_AcxStNoTarget);
		case AB_ST_OVERWORLD: return T(S_AbStOverworld);
		case AB_ST_NO_BED: return T(S_AbStNoBed);
		case AB_ST_NO_SPOT: return T(S_AbStNoSpot);
		case AB_ST_LOW_DAMAGE: return TF(S_AcxStLowDamage, g_abStatLow.load(), abEnemyDamage);
		case AB_ST_SELF_DAMAGE: return TF(S_AaStSelfDamage, g_abStatSelf.load(), abSelfDamage);
		case AB_ST_WORKING: return T(S_AaStWorking);
		case AB_ST_AIMING: return T(S_AbStAiming);
		case AB_ST_PAUSED: return T(S_AcxStPaused);
		case AB_ST_NO_SWITCH: return T(S_AcxStNoSwitch);
	}
	return T(S_AcxStOff);
}

static ExOverlay g_abOverlay;

#if defined(__aarch64__)

struct AbTrack {
	uint64_t rid = 0;
	GaxV3 last{0, 0, 0};
	GaxV3 vel{0, 0, 0};
	GaxV3 accel{0, 0, 0};
	bool used = false;
	int seen = 0;
};

static const int kAbRetryTicks = 3;
static const int kAbLiveTicks = 50;
static bool g_abWas = false;
static uint32_t g_abLastAct = 0;
static AcRetryRing g_abRetry;
static ExBedJob g_abJob;
static ExBedAim g_abAim;
static AbTrack g_abTrack[16];
static int g_abFrame = 0;

// Último plan elegido para mantener estabilidad direccional entre ticks.
static vec3_ti g_abPlanFoot{0, 0, 0};
static float g_abPlanYaw = 0.0f;
static uint32_t g_abPlanTick = 0;

static AbTrack* AbTrackOf(uint64_t rid) {
	for (auto& k : g_abTrack) if (k.used && k.rid == rid) return &k;
	return nullptr;
}

static void AbTrackUpdate(const AcEntity& t) {
	AbTrack* k = AbTrackOf(t.rid);
	if (!k) {
		for (auto& c : g_abTrack) if (!c.used) { k = &c; break; }
		if (!k) {
			k = &g_abTrack[0];
			for (auto& c : g_abTrack) if (c.seen < k->seen) k = &c;
		}
		*k = AbTrack();
		k->used = true;
		k->rid = t.rid;
		k->last = t.pos;
		k->seen = g_abFrame;
		return;
	}
	GaxV3 newVel{t.pos.x - k->last.x, t.pos.y - k->last.y, t.pos.z - k->last.z};
	const float lenSq = newVel.x * newVel.x + newVel.y * newVel.y + newVel.z * newVel.z;
	if (!std::isfinite(lenSq) || lenSq > 2.56f) {
		newVel = GaxV3{0, 0, 0};
	}
	k->accel = GaxV3{newVel.x - k->vel.x, newVel.y - k->vel.y, newVel.z - k->vel.z};
	k->vel = newVel;
	k->last = t.pos;
	k->seen = g_abFrame;
}

static AcEntity AbPredicted(const AcEntity& t) {
	if (t.self) return t;
	const AbTrack* k = AbTrackOf(t.rid);
	if (!k) return t;
	const float n = 1.25f;
	const GaxV3 d{
		k->vel.x * n + 0.35f * k->accel.x * n * n,
		k->vel.y * n + 0.35f * k->accel.y * n * n,
		k->vel.z * n + 0.35f * k->accel.z * n * n
	};
	AcEntity p = t;
	p.pos = GaxV3{t.pos.x + d.x, t.pos.y + d.y, t.pos.z + d.z};
	p.box.lower = GaxV3{t.box.lower.x + d.x, t.box.lower.y + d.y, t.box.lower.z + d.z};
	p.box.upper = GaxV3{t.box.upper.x + d.x, t.box.upper.y + d.y, t.box.upper.z + d.z};
	return p;
}

static void AbReset() {
	g_abWas = false;
	g_abLastAct = 0;
	g_abRetry.Clear();
	g_abJob = ExBedJob();
	g_abAim = ExBedAim();
	g_abPlanFoot = vec3_ti{0, 0, 0};
	g_abPlanYaw = 0.0f;
	g_abPlanTick = 0;
	for (auto& k : g_abTrack) k.used = false;
	ExPublish(g_abOverlay, {});
}

struct AbDir {
	int dx, dz;
	float yaw;
};
static const AbDir kAbDirs[4] = {{1, 0, -90.0f}, {-1, 0, 90.0f}, {0, 1, 0.0f}, {0, -1, 180.0f}};

static ExMark AbBedMark(const vec3_ti& foot, const vec3_ti& head, float enemy, float self) {
	ExMark m = ExMarkCell(foot, EXM_BED, 1);
	m.hx = (int8_t)ImClamp(head.x - foot.x, -1, 1);
	m.hz = (int8_t)ImClamp(head.z - foot.z, -1, 1);
	m.enemy = enemy;
	m.self = self;
	snprintf(m.label, sizeof(m.label), "BED");
	return m;
}

static bool AbCellClearPhase(BlockSource* region, const vec3_ti& cell) {
	Block* b = AcBlockAt(region, cell);
	return AcIsAir(b) || ExIsLiquid(b);
}

static void AutoBedOnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm) {
	++g_abFrame;
	for (auto& k : g_abTrack) if (k.used && k.seen + 3 < g_abFrame) k.used = false;

	if (!autoBed) {
		if (g_abWas) AbReset();
		g_abWas = false;
		g_abStatus = AB_ST_IDLE;
		return;
	}
	g_abWas = true;
	AcAdvanceTick();
	if (panic || inMenu || !lp || !level || !gm || !GaxValid(lp) || lp->getHealth() <= 0) return;
	BlockSource* region = lp->getDimensionBlockSource();
	if (!region) return;

	if (!ExBedExplodes(ExDimensionOf(region))) {
		g_abStatus = AB_ST_OVERWORLD;
		ExPublish(g_abOverlay, {});
		return;
	}

	// Detección rápida de cama detonada / expirada
	if (g_abJob.valid) {
		bool expired = AcTicksSince(g_abJob.tick) > kAbLiveTicks;
		bool gone = AcTicksSince(g_abJob.tick) > 1 &&
		            !ExIsBedBlock(AcBlockAt(region, g_abJob.foot)) &&
		            !ExIsBedBlock(AcBlockAt(region, g_abJob.head));
		if (gone && g_abJob.detonatedAt) {
			glm::vec3 c = (ExCenterOf(g_abJob.foot) + ExCenterOf(g_abJob.head)) * 0.5f;
			ExPushBurst(c.x, c.y, c.z, blastLineColor, 1.0f);
		}
		if (expired || gone) {
			g_abJob = ExBedJob();
			g_abPlanTick = 0;
		}
	}

	if (abEatStop && AcEatingActive(lp)) {
		g_abStatus = AB_ST_PAUSED;
		return;
	}

	const int effDelay = ImMax(0, abDelay);
	if (g_abLastAct && effDelay > 0 && AcTicksSince(g_abLastAct) < (uint32_t)effDelay) return;

	AcEntity me = AcSelfEntity(lp);
	bool selfImmune = !lp->isAttackableGamemode();
	const GaxV3 eye = GaxPos(lp);
	std::vector<AcEntity> targets = AcCollectTargets(lp, level, abTargetRange, false);
	if (targets.empty()) {
		g_abStatus = AB_ST_NO_TARGET;
		ExPublish(g_abOverlay, {});
		return;
	}

	for (const AcEntity& raw : targets) AbTrackUpdate(raw);

	// Priorización por proximidad y menor salud restante
	std::sort(targets.begin(), targets.end(), [](const AcEntity& a, const AcEntity& b) {
		const float scoreA = a.dist - (float)a.health * 0.035f;
		const float scoreB = b.dist - (float)b.health * 0.035f;
		return scoreA < scoreB;
	});
	if (targets.size() > 4) targets.resize(4);

	std::unordered_map<uint64_t, float> enemyCache, selfCache;
	enemyCache.reserve(64);
	selfCache.reserve(64);

	auto enemyAt = [&](const vec3_ti& cell) {
		const uint64_t k = AcPackCell(cell.x, cell.y, cell.z);
		auto it = enemyCache.find(k);
		if (it != enemyCache.end()) return it->second;
		float best = 0.0f;
		for (const AcEntity& t : targets) {
			AcEntity pred = AbPredicted(t);
			best = ImMax(best, ExDamageTo(pred, region, ExCenterOf(cell), nullptr));
		}
		enemyCache[k] = best;
		return best;
	};
	auto selfAt = [&](const vec3_ti& cell) {
		if (selfImmune) return 0.0f;
		const uint64_t k = AcPackCell(cell.x, cell.y, cell.z);
		auto it = selfCache.find(k);
		if (it != selfCache.end()) return it->second;
		const float d = ExDamageTo(me, region, ExCenterOf(cell), nullptr);
		selfCache[k] = d;
		return d;
	};
	auto bedEnemy = [&](const vec3_ti& foot, const vec3_ti& head) { return ImMin(enemyAt(foot), enemyAt(head)); };
	auto bedSelf = [&](const vec3_ti& foot, const vec3_ti& head) { return ImMax(selfAt(foot), selfAt(head)); };
	auto selfSafe = [&](float d) { return selfImmune || (d <= abSelfDamage && d < (float)lp->getHealth()); };

	vec3_ti planFoot{0, 0, 0}, planHead{0, 0, 0}, planClicked{0, 0, 0};
	unsigned char planFace = 0;
	float planYaw = 0.0f, planEnemy = 0.0f, planSelf = 0.0f;
	bool havePlan = false;
	int statLow = 0, statSelf = 0;

	// 1. Prioridad máxima: detonar/terminar cama ya colocada y válida
	if (g_abJob.valid) {
		const bool footBed = ExIsBedBlock(AcBlockAt(region, g_abJob.foot));
		const bool headBed = ExIsBedBlock(AcBlockAt(region, g_abJob.head));
		if (footBed || headBed) {
			const float enemy = bedEnemy(g_abJob.foot, g_abJob.head);
			const float self = bedSelf(g_abJob.foot, g_abJob.head);
			if (enemy >= abEnemyDamage * 0.45f && selfSafe(self)) {
				planFoot = g_abJob.foot;
				planHead = g_abJob.head;
				planEnemy = enemy;
				planSelf = self;
				havePlan = true;
			}
		}
	}

	// 2. Búsqueda de mejor cama nueva o existente cerca del objetivo (con soporte phase/huecos estrechos)
	if (!havePlan) {
		const int span = ImClamp(abProximity, 1, 5);
		float minX = 1e9f, minY = 1e9f, minZ = 1e9f, maxX = -1e9f, maxY = -1e9f, maxZ = -1e9f;
		for (const AcEntity& t : targets) {
			AcEntity pred = AbPredicted(t);
			minX = ImMin(minX, pred.box.lower.x); maxX = ImMax(maxX, pred.box.upper.x);
			minY = ImMin(minY, pred.box.lower.y); maxY = ImMax(maxY, pred.box.upper.y);
			minZ = ImMin(minZ, pred.box.lower.z); maxZ = ImMax(maxZ, pred.box.upper.z);
		}
		StCollectBlockers(level, minX - span - 2, minY - 2, minZ - span - 2, maxX + span + 2, maxY + 4, maxZ + span + 2);

		float bestScore = -1e9f;
		int checked = 0;
		for (const AcEntity& t : targets) {
			AcEntity pred = AbPredicted(t);
			const ExFootprint f = ExFootprintOf(pred.box);
			for (int dx = -span; dx <= span && checked < 220; dx++) {
				for (int dz = -span; dz <= span && checked < 220; dz++) {
					for (int dy = -1; dy <= 1 && checked < 220; dy++) {
						const vec3_ti foot{f.x0 + dx, f.feetY + dy, f.z0 + dz};
						if (ExDistToBlock(eye, foot) > abPlaceRange) continue;
						Block* fb = AcBlockAt(region, foot);

						// Camas ya puestas junto al rival: detonar primero
						if (ExIsBedBlock(fb)) {
							checked++;
							const float enemy = enemyAt(foot);
							if (enemy < abEnemyDamage) { statLow++; continue; }
							const float self = selfAt(foot);
							if (!selfSafe(self)) { statSelf++; continue; }
							const float score = (abPriority == 0 ? enemy - 0.55f * self : 0.0f) + 4.0f;
							if (score > bestScore) {
								bestScore = score;
								planFoot = planHead = foot;
								planEnemy = enemy;
								planSelf = self;
								havePlan = true;
							}
							continue;
						}

						if (!AbCellClearPhase(region, foot) || !ExHasSupport(region, foot.x, foot.y, foot.z)) continue;
						if (g_abRetry.Recent(AcPackCell(foot.x, foot.y, foot.z), kAbRetryTicks)) continue;
						vec3_ti clicked{0, 0, 0};
						unsigned char face = 0;
						if (!ExAnchor(region, foot, clicked, face)) continue;

						checked++;
						for (const AbDir& d : kAbDirs) {
							const vec3_ti head{foot.x + d.dx, foot.y, foot.z + d.dz};
							if (ExDistToBlock(eye, head) > abPlaceRange + 1.25f) continue;
							if (!AbCellClearPhase(region, head) || !ExHasSupport(region, head.x, head.y, head.z)) continue;
							// En modo phase/espacios pegados, solo bloquea si el bloqueador ocupa casi toda la celda
							if (!StCellFree(foot.x, foot.y, foot.z) && !StCellFree(head.x, head.y, head.z)) continue;

							const float enemy = bedEnemy(foot, head);
							if (enemy < abEnemyDamage) { statLow++; continue; }
							const float self = bedSelf(foot, head);
							if (!selfSafe(self)) { statSelf++; continue; }

							const float ddx = (float)foot.x + 0.5f - pred.pos.x;
							const float ddy = (float)foot.y + 0.5f - pred.pos.y;
							const float ddz = (float)foot.z + 0.5f - pred.pos.z;
							const float distSq = ddx * ddx + ddy * ddy + ddz * ddz;

							float score = abPriority == 0 ? (enemy - 0.55f * self - 0.15f * distSq) : -distSq;
							if (AcTicksSince(g_abPlanTick) <= 2 && ExSameCell(foot, g_abPlanFoot) &&
							    fabsf(AcWrap180(g_abPlanYaw - d.yaw)) < 0.5f) {
								score += 5.0f;
							}
							if (score > bestScore) {
								bestScore = score;
								planFoot = foot;
								planHead = head;
								planClicked = clicked;
								planFace = face;
								planYaw = d.yaw;
								planEnemy = enemy;
								planSelf = self;
								havePlan = true;
							}
						}
					}
				}
			}
		}
		if (havePlan) {
			g_abPlanFoot = planFoot;
			g_abPlanYaw = planYaw;
			g_abPlanTick = g_acTick;
		}
	}
	g_abStatLow = statLow;
	g_abStatSelf = statSelf;

	if (!havePlan) {
		g_abStatus = statSelf > 0 && statLow == 0 ? AB_ST_SELF_DAMAGE : (statLow > 0 ? AB_ST_LOW_DAMAGE : AB_ST_NO_SPOT);
		g_abAim = ExBedAim();
		ExPublish(g_abOverlay, {});
		return;
	}
	if (abRender) ExPublish(g_abOverlay, {AbBedMark(planFoot, planHead, planEnemy, selfImmune ? -1.0f : planSelf)});
	else ExPublish(g_abOverlay, {});

	switch (ExRunBed(lp, gm, region, planFoot, planHead, planClicked, planFace, planYaw, abRotate, abSwitch, g_abJob, g_abAim, g_abRetry)) {
		case EXR_NO_ITEM: g_abStatus = AB_ST_NO_BED; break;
		case EXR_NO_SWITCH: g_abStatus = AB_ST_NO_SWITCH; break;
		case EXR_AIMING: g_abStatus = AB_ST_AIMING; return;
		default:
			g_abStatus = AB_ST_WORKING;
			if (!g_abJob.valid && ExSameCell(planFoot, planHead)) {
				g_abJob.valid = true;
				g_abJob.foot = g_abJob.head = planFoot;
				g_abJob.tick = g_acTick;
				g_abJob.detonatedAt = g_acTick;
			}
			break;
	}
	g_abLastAct = g_acTick;
}

#else
static void AutoBedOnNormalTick(LocalPlayer*, Level*, GameMode*) {}
#endif

static void RenderAutoBed(ImDrawList* dl) {
	ExRenderOverlay(dl, g_abOverlay, autoBed && abRender, abFade, blastFillColor, blastLineColor);
}

#pragma once
// PistonCrystal Optimizado (Eclipse v56)
// Ciclo ordenado: Pistón -> Cristal -> Espera de spawn -> Redstone (empuje) -> Rotura segura.

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

static bool g_pcWas = false;
static int g_pcStep = 0;          // 0 libre, 1 pistón, 2 cristal, 3 redstone
static int g_pcRotCount = 0;
static int g_pcDelayCount = 0;
static int g_pcWaitTicks = 0;
static const int kPcMaxWaitTicks = 5;
static bool g_pcChain = false;    // el siguiente ciclo salta el delay
static int g_pcStall = 0;
static bool g_pcHasLocked = false;
static vec3_ti g_pcLockedTarget{0, 0, 0};
static ExOverlay g_pcOverlay;

// Rastreo para predicción de movimiento
struct PcTrack {
	uint64_t rid = 0;
	GaxV3 last{0, 0, 0};
	GaxV3 vel{0, 0, 0};
	bool used = false;
	int seen = 0;
};
static PcTrack g_pcTrack[16];
static int g_pcFrame = 0;

struct PcPlan {
	bool valid = false;
	int dir = 0;                  // 0 X+, 1 X-, 2 Z+, 3 Z-
	vec3_ti piston{0, 0, 0};
	vec3_ti crystal{0, 0, 0};
	vec3_ti redstone{0, 0, 0};
};
static PcPlan g_pcCur, g_pcLocked;

static const int kPcDX[4] = {1, -1, 0, 0};
static const int kPcDZ[4] = {0, 0, 1, -1};
static const int kPcPerp[4][2][2] = {
	{{0, -1}, {0, 1}},
	{{0, 1}, {0, -1}},
	{{1, 0}, {-1, 0}},
	{{-1, 0}, {1, 0}},
};

static float PcYaw(int dir) {
	static const float kYaw[4] = {-90.0f, 90.0f, 0.0f, 180.0f};
	return kYaw[dir];
}

static bool PcSame(const vec3_ti& a, const vec3_ti& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static vec3_ti PcAdd(const vec3_ti& a, int dx, int dy, int dz) { return vec3_ti{a.x + dx, a.y + dy, a.z + dz}; }
static vec3_ti PcCellOf(const GaxV3& p) { return vec3_ti{(int)floorf(p.x), (int)floorf(p.y), (int)floorf(p.z)}; }

static void PcClearCycleState() {
	g_pcStep = 0;
	g_pcRotCount = 0;
	g_pcWaitTicks = 0;
	g_pcCur = PcPlan();
}

// ---------------------------------------------------------------------------
// Rastreo y predicción de objetivos
// ---------------------------------------------------------------------------
static PcTrack* PcTrackOf(uint64_t rid) {
	for (auto& k : g_pcTrack) if (k.used && k.rid == rid) return &k;
	return nullptr;
}

static void PcTrackUpdate(const AcEntity& t) {
	PcTrack* k = PcTrackOf(t.rid);
	if (!k) {
		for (auto& c : g_pcTrack) if (!c.used) { k = &c; break; }
		if (!k) {
			k = &g_pcTrack[0];
			for (auto& c : g_pcTrack) if (c.seen < k->seen) k = &c;
		}
		*k = PcTrack();
		k->used = true;
		k->rid = t.rid;
		k->last = t.pos;
		k->seen = g_pcFrame;
		return;
	}
	GaxV3 v{t.pos.x - k->last.x, t.pos.y - k->last.y, t.pos.z - k->last.z};
	const float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
	if (!std::isfinite(lenSq) || lenSq > 2.25f) v = GaxV3{0, 0, 0};
	k->vel = v;
	k->last = t.pos;
	k->seen = g_pcFrame;
}

static AcEntity PcPredicted(const AcEntity& t) {
	if (t.self) return t;
	const PcTrack* k = PcTrackOf(t.rid);
	if (!k) return t;
	const float n = 2.0f;
	const GaxV3 d{k->vel.x * n, k->vel.y * n, k->vel.z * n};
	AcEntity p = t;
	p.pos = GaxV3{t.pos.x + d.x, t.pos.y + d.y, t.pos.z + d.z};
	p.box.lower = GaxV3{t.box.lower.x + d.x, t.box.lower.y + d.y, t.box.lower.z + d.z};
	p.box.upper = GaxV3{t.box.upper.x + d.x, t.box.upper.y + d.y, t.box.upper.z + d.z};
	return p;
}

// ---------------------------------------------------------------------------
// Gestión de ítems y slots en hotbar
// ---------------------------------------------------------------------------
static bool PcStackNamed(void* stack, const char* name) {
	return stack && std::strcmp(AcItemName(stack), name) == 0;
}

static int PcFindNamed(LocalPlayer* lp, const char* name) {
	void* container = AcContainer(lp);
	if (!container) return -1;
	for (int i = 0; i < kAcHotbarSlots; i++) {
		if (PcStackNamed(AcItemInSlot(container, i), name)) return i;
	}
	return -1;
}

static bool PcHasNamed(LocalPlayer* lp, const char* name) { return PcFindNamed(lp, name) >= 0; }

static int PcSwitchNamed(LocalPlayer* lp, void* ci, int mode, const char* name) {
	int client = AcClientSlot(lp);
	bool inHand = client >= 0 && client < kAcHotbarSlots && PcStackNamed(AcItemInSlot(AcContainer(lp), client), name);
	int slot = inHand ? client : PcFindNamed(lp, name);
	if (slot < 0) return -1;
	if (mode == AC_SW_NONE) return client == slot ? slot : -1;
	if (client != slot) {
		AcWriteClientSlot(lp, slot);
		g_acSlots.wroteClient = true;
	}
	g_acSlots.switched = slot;
	if (mode != AC_SW_SILENT && g_acSlots.server != slot) {
		AcSendMobEquipment(lp, ci, slot);
		g_acSlots.server = slot;
	}
	return slot;
}

static bool PcHasItems(LocalPlayer* lp) {
	return AcHasItem(lp, Ac::NameEndCrystal) && PcHasNamed(lp, "piston") && PcHasNamed(lp, "redstone_block");
}

// ---------------------------------------------------------------------------
// Geometría, validación y detección de entidades
// ---------------------------------------------------------------------------
static bool PcCellFree(BlockSource* region, const vec3_ti& c) {
	Block* b = AcBlockAt(region, c);
	return AcIsAir(b) || ExIsLiquid(b);
}

static bool PcCanCrystal(BlockSource* region, const vec3_ti& crystal) {
	return AcCanPlaceAt(region, PcAdd(crystal, 0, -1, 0), false);
}

static bool PcBoxHitsCell(const GaxBox& b, const vec3_ti& c) {
	return b.lower.x < c.x + 1.0f && b.upper.x > (float)c.x
		&& b.lower.y < c.y + 1.0f && b.upper.y > (float)c.y
		&& b.lower.z < c.z + 1.0f && b.upper.z > (float)c.z;
}

static bool PcBoxHitsPlan(const GaxBox& b, const PcPlan& p) {
	return PcBoxHitsCell(b, p.crystal) || PcBoxHitsCell(b, PcAdd(p.crystal, 0, 1, 0))
		|| PcBoxHitsCell(b, p.piston) || PcBoxHitsCell(b, p.redstone);
}

static bool PcInReachSq(const GaxV3& pos, const vec3_ti& crystal, float maxRange) {
	const float dx = pos.x - (crystal.x + 0.5f);
	const float dy = pos.y - (crystal.y + 0.5f);
	const float dz = pos.z - (crystal.z + 0.5f);
	return (dx * dx + dy * dy + dz * dz) <= (maxRange * maxRange);
}

static bool PcCrystalAt(const std::vector<AcEntity>& crystals, const vec3_ti& crystal) {
	for (const AcEntity& c : crystals) {
		if (std::fabs(c.pos.x - (crystal.x + 0.5f)) < 0.9f &&
		    std::fabs(c.pos.z - (crystal.z + 0.5f)) < 0.9f &&
		    std::fabs(c.pos.y - (float)crystal.y) < 0.9f) {
			return true;
		}
	}
	return false;
}

static bool PcCrystalSpawned(const std::vector<AcEntity>& crystals, const vec3_ti& crystal) {
	for (const AcEntity& c : crystals) {
		const float dx = std::fabs(c.pos.x - (crystal.x + 0.5f));
		const float dz = std::fabs(c.pos.z - (crystal.z + 0.5f));
		const float dy = std::fabs(c.pos.y - (float)(crystal.y + 1));
		if (dx < 1.0f && dz < 1.0f && dy < 1.2f) return true;
	}
	return PcCrystalAt(crystals, crystal);
}

static bool PcCrystalNear(const std::vector<AcEntity>& crystals, const GaxV3& t) {
	for (const AcEntity& c : crystals) {
		const float dx = t.x - c.pos.x, dy = t.y - c.pos.y, dz = t.z - c.pos.z;
		if ((dx * dx + dy * dy + dz * dz) < 9.0f) return true;
	}
	return false;
}

static PcPlan PcCalc(const vec3_ti& t, int dir, int y, bool dynamic, int shift) {
	PcPlan p;
	p.dir = dir;
	const int dx = kPcDX[dir], dz = kPcDZ[dir];
	p.crystal = vec3_ti{t.x + dx, t.y + y, t.z + dz};
	if (dynamic) {
		const int si = shift == -1 ? 0 : 1;
		const int px = kPcPerp[dir][si][0], pz = kPcPerp[dir][si][1];
		p.piston = vec3_ti{t.x + 2 * dx + px, t.y + y, t.z + 2 * dz + pz};
		p.redstone = vec3_ti{p.piston.x + px, p.piston.y, p.piston.z + pz};
	} else {
		p.piston = vec3_ti{t.x + 2 * dx, t.y + y, t.z + 2 * dz};
		p.redstone = vec3_ti{t.x + 3 * dx, t.y + y, t.z + 3 * dz};
	}
	return p;
}

static bool PcValid(BlockSource* region, const AcEntity& t, const GaxBox& self, PcPlan& p) {
	if (!PcCanCrystal(region, p.crystal)) return false;
	if (!PcCellFree(region, p.piston) || !PcCellFree(region, p.redstone)) return false;
	if (!PcInReachSq(t.pos, p.crystal, 6.0f)) return false;
	if (PcBoxHitsPlan(t.box, p)) return false;
	if (PcBoxHitsPlan(self, p)) return false;
	p.valid = true;
	return true;
}

static bool PcFindPlan(BlockSource* region, const AcEntity& t, const GaxV3& me, const GaxBox& self, PcPlan& out) {
	const vec3_ti tc = PcCellOf(t.pos);
	int order[4] = {0, 1, 2, 3};
	float distSq[4];
	for (int i = 0; i < 4; i++) {
		const float tx = (float)(tc.x + kPcDX[i] * 3), ty = (float)tc.y, tz = (float)(tc.z + kPcDZ[i] * 3);
		const float dx = me.x - tx, dy = me.y - ty, dz = me.z - tz;
		distSq[i] = dx * dx + dy * dy + dz * dz;
	}
	std::sort(order, order + 4, [&](int a, int b) { return distSq[a] < distSq[b]; });
	for (int k = 0; k < 4; k++) {
		const int dir = order[k];
		for (int y = 0; y <= 1; y++) {
			PcPlan p = PcCalc(tc, dir, y, false, 0);
			if (PcValid(region, t, self, p)) { out = p; return true; }
			for (int shift = -1; shift <= 1; shift += 2) {
				p = PcCalc(tc, dir, y, true, shift);
				if (PcValid(region, t, self, p)) { out = p; return true; }
			}
		}
	}
	return false;
}

static bool PcUseLocked(BlockSource* region, const AcEntity& t, const GaxBox& self, const std::vector<AcEntity>& crystals) {
	if (!g_pcHasLocked) return false;
	auto drop = [] { g_pcHasLocked = false; g_pcStall = 0; };
	if (!PcSame(g_pcLockedTarget, PcCellOf(t.pos))) { drop(); return false; }
	PcPlan& p = g_pcLocked;
	if (!PcInReachSq(t.pos, p.crystal, 6.0f) || PcBoxHitsPlan(t.box, p) || PcBoxHitsPlan(self, p)) { drop(); return false; }
	const bool exists = PcCrystalAt(crystals, p.crystal);
	const bool placeable = PcCanCrystal(region, p.crystal);
	if (!exists && !placeable) {
		if (++g_pcStall > 1) drop();
		return false;
	}
	g_pcStall = 0;
	p.valid = true;
	g_pcCur = p;
	return true;
}

// ---------------------------------------------------------------------------
// Colocación y ejecución paso a paso (Pistón -> Cristal -> Redstone)
// ---------------------------------------------------------------------------
static bool PcPlaceItem(LocalPlayer* lp, GameMode* gm, BlockSource* region, void* ci, const vec3_ti& cell, const char* name) {
	vec3_ti clicked{0, 0, 0};
	unsigned char face = 0;
	if (!ExAnchor(region, cell, clicked, face)) return false;
	const int slot = name ? PcSwitchNamed(lp, ci, pcSwitch, name) : AcSwitchSlot(lp, ci, pcSwitch, Ac::NameEndCrystal);
	if (slot < 0) return false;
	ExBuildAt(gm, clicked, face);
	return true;
}

static void PcSupport(LocalPlayer* lp, GameMode* gm, BlockSource* region, void* ci, const vec3_ti& cell) {
	if (!pcBasePlace) return;
	const vec3_ti below = PcAdd(cell, 0, -1, 0);
	if (!PcCellFree(region, below)) return;
	PcPlaceItem(lp, gm, region, ci, below, "obsidian");
}

static void PcExecuteStep(LocalPlayer* lp, GameMode* gm, BlockSource* region, void* ci, const PcPlan& p,
                          const std::vector<AcEntity>& crystals) {
	if (!p.valid) { PcClearCycleState(); return; }

	if (++g_pcRotCount < ImMax(pcRotDelay, 1)) return;
	g_pcRotCount = 0;

	if (g_pcStep == 1) {
		ExAimYaw(lp, PcYaw(p.dir));
		PcSupport(lp, gm, region, ci, p.piston);
		PcPlaceItem(lp, gm, region, ci, p.piston, "piston");
		g_pcStep = 2;
		g_pcWaitTicks = 0;
		return;
	}

	if (g_pcStep == 2) {
		AcAimAt(GaxPos(lp), glm::vec3(p.crystal.x + 0.5f, (float)p.crystal.y, p.crystal.z + 0.5f));
		PcSupport(lp, gm, region, ci, p.crystal);
		PcPlaceItem(lp, gm, region, ci, p.crystal, nullptr);
		g_pcStep = 3;
		g_pcWaitTicks = 0;
		return;
	}

	if (g_pcStep == 3) {
		// Espera hasta kPcMaxWaitTicks a que aparezca la entidad del cristal antes de activar con redstone
		if (!PcCrystalSpawned(crystals, p.crystal) && g_pcWaitTicks < kPcMaxWaitTicks) {
			g_pcWaitTicks++;
			AcAimAt(GaxPos(lp), glm::vec3(p.crystal.x + 0.5f, (float)p.crystal.y + 0.5f, p.crystal.z + 0.5f));
			return;
		}
		g_pcWaitTicks = 0;
		AcAimAt(GaxPos(lp), glm::vec3(p.redstone.x + 0.5f, p.redstone.y + 0.5f, p.redstone.z + 0.5f));
		PcSupport(lp, gm, region, ci, p.redstone);
		PcPlaceItem(lp, gm, region, ci, p.redstone, "redstone_block");
		g_pcChain = g_pcHasLocked;
		PcClearCycleState();
		if (pcAutoToggle) pistonCrystal = false;
	}
}

static void PcBreakNearbyCrystals(LocalPlayer* lp, GameMode* gm, const GaxV3& me,
                                 const std::vector<AcEntity>& crystals, const vec3_ti* protectedCrystal) {
	if (crystals.empty()) return;

	const AcEntity* nearest = nullptr;
	float bestSq = 1e9f;
	uint64_t highest = 0;
	bool haveId = false;

	for (const AcEntity& c : crystals) {
		if (protectedCrystal && PcCrystalSpawned({c}, *protectedCrystal)) {
			continue;
		}
		const float dx = me.x - c.pos.x, dy = me.y - c.pos.y, dz = me.z - c.pos.z;
		const float dSq = dx * dx + dy * dy + dz * dz;
		if (!nearest || dSq < bestSq) { nearest = &c; bestSq = dSq; }
		if (!c.actor) continue;
		if (!haveId || c.rid > highest) { highest = c.rid; haveId = true; }
		for (int i = 0; i < pcHitAttempts; i++) {
			if (pcPacketAttack) AcxSendIdAttack(lp, c.rid);
			else AcAttack(gm, c.actor);
		}
	}

	if (nearest) AcAimAt(me, glm::vec3(nearest->pos.x, nearest->pos.y, nearest->pos.z));
	if (pcIDPredict && haveId && g_pcHasLocked) {
		for (int i = 0; i < pcIDPackets; i++) AcxSendIdAttack(lp, highest + (uint64_t)i);
	}
}

// ---------------------------------------------------------------------------
// Estado, render y tick principal
// ---------------------------------------------------------------------------
static void PcPublish() {
	std::vector<ExMark> marks;
	const PcPlan* show = nullptr;
	if (pistonCrystal) {
		if (g_pcCur.valid && g_pcStep > 0) show = &g_pcCur;
		else if (g_pcHasLocked && g_pcLocked.valid) show = &g_pcLocked;
	}
	if (show) {
		marks.push_back(ExMarkCell(show->piston, EXM_BOX));
		marks.push_back(ExMarkCell(show->crystal, EXM_BOX));
		marks.push_back(ExMarkCell(show->redstone, EXM_BOX));
	}
	ExPublish(g_pcOverlay, marks);
}

static void PcReset() {
	PcClearCycleState();
	g_pcDelayCount = 0;
	g_pcChain = false;
	g_pcStall = 0;
	g_pcHasLocked = false;
	g_pcLocked = PcPlan();
	for (auto& k : g_pcTrack) k.used = false;
	ExPublish(g_pcOverlay, {});
}

struct PcSlotScope {
	LocalPlayer* lp;
	void* ci;
	PcSlotScope(LocalPlayer* p, void* c) : lp(p), ci(c) { AcSlotsBegin(lp); }
	~PcSlotScope() { AcSlotsEnd(lp, ci); }
};

struct PcPublishGuard {
	~PcPublishGuard() { PcPublish(); }
};

static void PistonCrystalOnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm) {
	++g_pcFrame;
	for (auto& k : g_pcTrack) if (k.used && k.seen + 3 < g_pcFrame) k.used = false;

	if (!pistonCrystal) {
		if (g_pcWas) { g_pcWas = false; PcReset(); }
		return;
	}
	if (!g_pcWas) { g_pcWas = true; PcReset(); }
	PcPublishGuard publish;
	if (panic || inMenu || !lp || !level || !gm || !GaxValid(lp) || lp->getHealth() <= 0) return;
	BlockSource* region = lp->getDimensionBlockSource();
	if (!region) return;
	if (PmActive()) return;
	if (pcEatStop && AcEatingActive(lp)) return;
	void* ci = (void*)CI;
	PcSlotScope slots(lp, ci);

	const GaxV3 me = GaxPos(lp);
	std::vector<AcEntity> crystals = AcCollectCrystals(lp, level, pcRange + 2.0f);

	// 1. Continuar ciclo activo antes de iniciar nuevos escaneos
	if (g_pcStep > 0) {
		PcExecuteStep(lp, gm, region, ci, g_pcCur, crystals);
		return;
	}

	// Guardar el estado de cadena antes de reiniciarlo: lo usa la protección del cristal.
	const bool chainActive = g_pcChain;
	if (!chainActive && g_pcDelayCount < pcDelay) {
		g_pcDelayCount++;
		return;
	}
	g_pcDelayCount = 0;
	g_pcChain = false;

	// 2. Recolectar, actualizar tracking y priorizar objetivos
	std::vector<AcEntity> rawTargets = AcCollectTargets(lp, level, pcRange + 2.0f, pcSelf);
	if (rawTargets.empty()) return;

	for (const AcEntity& raw : rawTargets) PcTrackUpdate(raw);

	std::vector<AcEntity> targets;
	for (AcEntity& e : rawTargets) {
		if (e.self || CaValidEnemy(e)) targets.push_back(PcPredicted(e));
	}
	if (targets.empty()) return;

	std::sort(targets.begin(), targets.end(), [&](const AcEntity& a, const AcEntity& b) {
		const float scoreA = a.dist - (float)a.health * 0.04f;
		const float scoreB = b.dist - (float)b.health * 0.04f;
		return scoreA < scoreB;
	});

	const AcEntity target = targets[0];

	// 3. Romper cristales cercanos protegiendo cualquier ciclo activo
	// Proteger el cristal bloqueado mientras el ciclo anterior completa el empuje
	const vec3_ti* protectedCrystal = nullptr;
	if (chainActive && g_pcHasLocked && g_pcLocked.valid) {
		protectedCrystal = &g_pcLocked.crystal;
	}

	PcBreakNearbyCrystals(lp, gm, me, crystals, protectedCrystal);

	if (PcCrystalNear(crystals, target.pos)) return;
	if (!PcHasItems(lp)) return;

	// 4. Reutilizar plan bloqueado o calcular nuevo plan de colocación
	const GaxBox self = AcSelfEntity(lp).box;
	if (PcUseLocked(region, target, self, crystals)) {
		ExAimYaw(lp, PcYaw(g_pcCur.dir));
		g_pcStep = 1;
		g_pcRotCount = 0;
		g_pcWaitTicks = 0;
		return;
	}
	if (g_pcHasLocked) return;

	PcPlan plan;
	if (PcFindPlan(region, target, me, self, plan)) {
		g_pcCur = plan;
		g_pcLocked = plan;
		g_pcLockedTarget = PcCellOf(target.pos);
		g_pcHasLocked = true;
		g_pcStall = 0;
		ExAimYaw(lp, PcYaw(plan.dir));
		g_pcStep = 1;
		g_pcRotCount = 0;
		g_pcWaitTicks = 0;
	}
}

static void RenderPistonCrystal(ImDrawList* dl) {
	ExRenderOverlay(dl, g_pcOverlay, pistonCrystal && pcRender, true, pcFillColor, pcLineColor);
}

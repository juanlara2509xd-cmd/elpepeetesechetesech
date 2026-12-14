#pragma once
// AutoAnchor: coloca respawn anchors junto al rival, los carga con glowstone y
// los detona. Portado del AnchorAura de GatoClient (colocar -> cargar ->
// detonar por estado) con las rutas de la suite y estas mejoras:
//
//   - Solo explota fuera del Nether (en el Nether el anchor fija el spawn): la
//     dimension sale de la vtable del Dimension del BlockSource.
//   - Dano propio de la explosion (potencia 5, radio 10) con la exposicion del
//     juego reimplementada y la armadura de cada uno; no actua si el dano al
//     rival queda por debajo del minimo ni si el tuyo pasa el tope o te mataria.
//   - La carga se LEE del bloque (ExAnchorCharge): solo se pone glowstone si el
//     anchor esta en 0, y se detona con un item que no sea bloque. Antes se
//     daba por cargado y se "detonaba" con lo que hubiera en la mano: si la
//     carga no habia llegado y en la mano habia un bloque (otro anchor), el clic
//     lo colocaba encima, y asi se apilaban sin explotar.
//   - Un anchor a medias (puesto o cargado sin explotar) se termina antes de
//     poner otro, y los anchors que ya estan junto al rival (propios o ajenos)
//     son candidatos: se detonan en vez de colocar uno nuevo. Si el servidor no
//     acepta la carga de un anchor, se abandona y no se vuelve a intentar un
//     rato.
//   - Candidatos nuevos: celdas de aire alrededor del rival (Proximity), dentro
//     del alcance, con un vecino macizo donde apoyarlas (nunca un cofre, mesa
//     o cualquier bloque que reaccione al clic) y libres de entidades. Mejor
//     por dano (con el dano propio restando) o por distancia.
//   - Render: la caja del anchor desliza entre posiciones, muestra sus cargas
//     arriba y el dano; al explotar deja una onda.
//   - v46: prediccion de movimiento. Cada objetivo se rastrea por RID; el dano
//     y la busqueda de celdas usan su posicion 2 ticks adelante (AaPredicted).
//     Un salto de mas de 1.5 bloques por tick (teletransporte) no cuenta.

enum AutoAnchorStatus {
	AA_ST_IDLE, AA_ST_NO_TARGET, AA_ST_NETHER, AA_ST_NO_ANCHOR, AA_ST_NO_GLOWSTONE, AA_ST_NO_SPOT,
	AA_ST_LOW_DAMAGE, AA_ST_SELF_DAMAGE, AA_ST_WORKING, AA_ST_PAUSED, AA_ST_NO_SWITCH, AA_ST_NO_DETONATOR,
	AA_ST_REJECTED,
};
static std::atomic<int> g_aaStatus{AA_ST_IDLE};
static std::atomic<int> g_aaStatLow{0}, g_aaStatSelf{0};

static std::string AutoAnchorStatusText() {
	switch (g_aaStatus.load()) {
		case AA_ST_NO_TARGET: return T(S_AcxStNoTarget);
		case AA_ST_NETHER: return T(S_AaStNether);
		case AA_ST_NO_ANCHOR: return T(S_AaStNoAnchor);
		case AA_ST_NO_GLOWSTONE: return T(S_AaStNoGlowstone);
		case AA_ST_NO_SPOT: return T(S_AaStNoSpot);
		case AA_ST_LOW_DAMAGE: return TF(S_AcxStLowDamage, g_aaStatLow.load(), aaEnemyDamage);
		case AA_ST_SELF_DAMAGE: return TF(S_AaStSelfDamage, g_aaStatSelf.load(), aaSelfDamage);
		case AA_ST_WORKING: return T(S_AaStWorking);
		case AA_ST_PAUSED: return T(S_AcxStPaused);
		case AA_ST_NO_SWITCH: return T(S_AcxStNoSwitch);
		case AA_ST_NO_DETONATOR: return T(S_AaStNoDetonator);
		case AA_ST_REJECTED: return T(S_AaStRejected);
	}
	return T(S_AcxStOff);
}

static ExOverlay g_aaOverlay;

#if defined(__aarch64__)

struct AaTrack {
	uint64_t rid = 0;
	GaxV3 last{0, 0, 0};
	GaxV3 vel{0, 0, 0};
	bool used = false;
	int seen = 0;
};
static AaTrack g_aaTrack[12];
static int g_aaFrame = 0;

static AaTrack* AaTrackOf(uint64_t rid) {
	for (auto& k : g_aaTrack) if (k.used && k.rid == rid) return &k;
	return nullptr;
}

static void AaTrackUpdate(const AcEntity& t) {
	AaTrack* k = AaTrackOf(t.rid);
	if (!k) {
		for (auto& c : g_aaTrack) if (!c.used) { k = &c; break; }
		if (!k) k = &g_aaTrack[0];
		*k = AaTrack();
		k->used = true;
		k->rid = t.rid;
		k->last = t.pos;
		k->seen = g_aaFrame;
		return;
	}
	GaxV3 v{t.pos.x - k->last.x, t.pos.y - k->last.y, t.pos.z - k->last.z};
	const float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
	if (!std::isfinite(lenSq) || lenSq > 3.0f) v = GaxV3{0, 0, 0};
	k->vel = v;
	k->last = t.pos;
	k->seen = g_aaFrame;
}

static AcEntity AaPredicted(const AcEntity& t) {
	if (t.self) return t;
	const AaTrack* k = AaTrackOf(t.rid);
	if (!k) return t;
	const float n = 1.25f;
	const GaxV3 d{
		ImClamp(k->vel.x * n, -2.5f, 2.5f),
		ImClamp(k->vel.y * n, -1.5f, 1.5f),
		ImClamp(k->vel.z * n, -2.5f, 2.5f)
	};
	AcEntity p = t;
	p.pos = GaxV3{t.pos.x + d.x, t.pos.y + d.y, t.pos.z + d.z};
	p.box.lower = GaxV3{t.box.lower.x + d.x, t.box.lower.y + d.y, t.box.lower.z + d.z};
	p.box.upper = GaxV3{t.box.upper.x + d.x, t.box.upper.y + d.y, t.box.upper.z + d.z};
	return p;
}

static const int kAaRetryTicks = 3;
static const int kAaJobTicks = 60;
static const int kAaRejectTicks = 150;
static const int kAaMaxSlots = 2;
static bool g_aaWas = false;
static uint32_t g_aaLastAct = 0;
static AcRetryRing g_aaRetry;
static ExAnchorJob g_aaJobs[kAaMaxSlots];
static std::unordered_map<uint64_t, uint32_t> g_aaAvoid;
static uint32_t g_aaNoNewUntil = 0;
static int g_aaFailures = 0;
static const int kAaBackoffTicks = 45;

static void AaAvoidSet(const vec3_ti& c, int ticks) {
	if (g_aaAvoid.size() > 64) g_aaAvoid.clear();
	g_aaAvoid[AcPackCell(c.x, c.y, c.z)] = g_acTick + ticks;
}

static void AaReset() {
	g_aaWas = false;
	g_aaLastAct = 0;
	g_aaRetry.Clear();
	for (auto& j : g_aaJobs) j = ExAnchorJob();
	g_aaAvoid.clear();
	g_aaNoNewUntil = 0;
	g_aaFailures = 0;
	for (auto& k : g_aaTrack) k.used = false;
	ExPublish(g_aaOverlay, {});
}

static void AaFailure() {
	if (++g_aaFailures >= 2) g_aaNoNewUntil = g_acTick + kAaBackoffTicks;
}

static bool AaAvoided(const vec3_ti& c) {
	auto it = g_aaAvoid.find(AcPackCell(c.x, c.y, c.z));
	return it != g_aaAvoid.end() && (int32_t)(it->second - g_acTick) > 0;
}

static int AaFindJobSlot(const vec3_ti& cell) {
	for (int i = 0; i < kAaMaxSlots; ++i) {
		if (g_aaJobs[i].valid && ExSameCell(g_aaJobs[i].cell, cell)) return i;
	}
	return -1;
}

static int AaAllocJobSlot() {
	for (int i = 0; i < kAaMaxSlots; ++i) {
		if (!g_aaJobs[i].valid) return i;
	}
	return 0;
}

// Detecta si el objetivo está encerrado lateralmente (surround) a la altura de sus pies/piernas
static bool AaIsSurrounded(BlockSource* region, int cx, int feetY, int cz) {
	static const int kDirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
	int solidSides = 0;
	for (const auto& d : kDirs) {
		Block* b = AcBlockAt(region, vec3_ti{cx + d[0], feetY, cz + d[1]});
		if (!AcIsAir(b) && !ExIsLiquid(b)) solidSides++;
	}
	return solidSides >= 3;
}

struct AaPlanItem {
	vec3_ti cell{0, 0, 0};
	vec3_ti clicked{0, 0, 0};
	unsigned char face = 0;
	float enemy = 0.0f;
	float self = 0.0f;
	float score = -1e9f;
	int jobSlot = -1;
};

static void AutoAnchorOnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm) {
	++g_aaFrame;

	// Constantes del tick: en modo rápido (aaSpeed) se reintenta antes y se castiga menos
	const bool fast = aaSpeed;
	const int retryTicks = fast ? 2 : kAaRetryTicks;
	const int backoffTicks = fast ? 25 : kAaBackoffTicks;
	const int rejectTicks = fast ? 80 : kAaRejectTicks;
	const int maxChecked = fast ? 12 : 10;
	const float secondRatio = fast ? 0.78f : 0.85f;
	for (auto& k : g_aaTrack) if (k.used && k.seen + 3 < g_aaFrame) k.used = false;

	if (!autoAnchor) {
		if (g_aaWas) AaReset();
		g_aaWas = false;
		g_aaStatus = AA_ST_IDLE;
		return;
	}
	g_aaWas = true;
	AcAdvanceTick();
	if (panic || inMenu || !lp || !level || !gm || !GaxValid(lp) || lp->getHealth() <= 0) return;
	BlockSource* region = lp->getDimensionBlockSource();
	if (!region) return;

	if (!ExAnchorExplodes(ExDimensionOf(region))) {
		g_aaStatus = AA_ST_NETHER;
		ExPublish(g_aaOverlay, {});
		return;
	}

	for (int i = 0; i < kAaMaxSlots; ++i) {
		ExAnchorJob& job = g_aaJobs[i];
		if (!job.valid) continue;
		if (!ExIsAnchorBlock(AcBlockAt(region, job.cell)) && AcTicksSince(job.tick) > 1) {
			if (job.detonatedAt) {
				ExBurstAtCell(job.cell, blastLineColor, 1.0f);
				g_aaFailures = 0;
			}
			job = ExAnchorJob();
			continue;
		}
		if (AcTicksSince(job.tick) > kAaJobTicks) {
			AaAvoidSet(job.cell, rejectTicks);
			job = ExAnchorJob();
			AaFailure();
		}
	}

	if (aaEatStop && AcEatingActive(lp)) {
		g_aaStatus = AA_ST_PAUSED;
		return;
	}

	const int effDelay = aaSpeed ? 0 : ImMax(0, aaDelay);
	if (g_aaLastAct && effDelay > 0 && AcTicksSince(g_aaLastAct) < (uint32_t)effDelay) return;

	AcEntity me = AcSelfEntity(lp);
	const bool selfImmune = !lp->isAttackableGamemode();
	const GaxV3 eye = GaxPos(lp);

	std::vector<AcEntity> rawTargets = AcCollectTargets(lp, level, aaTargetRange, false);
	if (rawTargets.empty()) {
		g_aaStatus = AA_ST_NO_TARGET;
		ExPublish(g_aaOverlay, {});
		return;
	}

	for (const AcEntity& raw : rawTargets) AaTrackUpdate(raw);
	std::sort(rawTargets.begin(), rawTargets.end(), [](const AcEntity& a, const AcEntity& b) {
		return a.dist < b.dist;
	});
	if (rawTargets.size() > 2) rawTargets.resize(2);

	AcEntity target = AaPredicted(rawTargets[0]);
	auto selfSafe = [&](float d) { return selfImmune || (d <= aaSelfDamage && d < (float)lp->getHealth()); };

	std::vector<AaPlanItem> candidates;
	candidates.reserve(8);
	int statLow = 0, statSelf = 0;

	// 1. Reusar anchors activos existentes que sigan siendo válidos y seguros
	for (int i = 0; i < kAaMaxSlots; ++i) {
		const ExAnchorJob& job = g_aaJobs[i];
		if (!job.valid || !ExIsAnchorBlock(AcBlockAt(region, job.cell))) continue;
		if (ExDistToBlock(eye, job.cell) > aaPlaceRange + 0.5f) continue;

		const float enemy = ExDamageTo(target, region, ExCenterOf(job.cell), nullptr);
		const float self = selfImmune ? 0.0f : ExDamageTo(me, region, ExCenterOf(job.cell), nullptr);
		if (enemy < aaEnemyDamage * 0.5f || !selfSafe(self)) continue;

		candidates.push_back({job.cell, job.cell, 1, enemy, self, enemy * 1.4f - 0.35f * self + 3.0f, i});
	}

	// 2. Posiciones de máximo daño: arriba de la cabeza (si está rodeado) o a la altura de las piernas
	const bool allowNew = (int32_t)(g_aaNoNewUntil - g_acTick) <= 0;
	const ExFootprint f = ExFootprintOf(target.box);
	const bool surrounded = AaIsSurrounded(region, f.x0, f.feetY, f.z0);
	const vec3_ti aboveHead{f.x0, f.feetY + 2, f.z0};

	// Si el rival está encerrado y el pilar de apoyo está activo, construir el soporte para poder usar arriba de la cabeza
	if (allowNew && surrounded && aaSupport && AcIsAir(AcBlockAt(region, aboveHead))) {
		if (!ExHasSupport(region, aboveHead.x, aboveHead.y, aboveHead.z) &&
		    ExDistToBlock(eye, aboveHead) <= aaPlaceRange) {
			PilBuildPillar(lp, gm, region, eye, target);
		}
	}

	if (allowNew) {
		StCollectBlockers(level, f.x0 - 3, f.feetY - 2, f.z0 - 3, f.x1 + 3, f.feetY + 4, f.z1 + 3);

		// Candidatos: arriba de la cabeza, y lados a la altura de piernas (feetY) y pies (feetY - 1)
		std::vector<std::pair<vec3_ti, float>> zoneCells;
		zoneCells.reserve(10);
		zoneCells.push_back({aboveHead, surrounded ? 8.0f : 2.0f});

		static const int kSideOffsets[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
		for (const auto& s : kSideOffsets) {
			zoneCells.push_back({vec3_ti{f.x0 + s[0], f.feetY, f.z0 + s[1]}, surrounded ? 0.0f : 5.0f});
			zoneCells.push_back({vec3_ti{f.x0 + s[0], f.feetY - 1, f.z0 + s[1]}, surrounded ? 0.0f : 4.0f});
		}

		int checked = 0;
		for (const auto& entry : zoneCells) {
			if (checked >= maxChecked) break;
			const vec3_ti cell = entry.first;
			const float zoneBonus = entry.second;
			if (ExDistToBlock(eye, cell) > aaPlaceRange) continue;
			if (AaAvoided(cell) || AaFindJobSlot(cell) >= 0) continue;

			Block* b = AcBlockAt(region, cell);
			const bool existing = ExIsAnchorBlock(b);
			vec3_ti clicked{0, 0, 0};
			unsigned char face = 0;
			if (!existing) {
				if (!AcIsAir(b) || !StCellFree(cell.x, cell.y, cell.z)) continue;
				if (g_aaRetry.Recent(AcPackCell(cell.x, cell.y, cell.z), retryTicks)) continue;
				if (!ExAnchor(region, cell, clicked, face)) continue;
			} else {
				clicked = cell;
				face = 1;
			}

			checked++;
			const float enemy = ExDamageTo(target, region, ExCenterOf(cell), nullptr);
			if (enemy < aaEnemyDamage) { statLow++; continue; }
			const float self = selfImmune ? 0.0f : ExDamageTo(me, region, ExCenterOf(cell), nullptr);
			if (!selfSafe(self)) { statSelf++; continue; }

			// Mayor daño enemigo, con bono de zona (cabeza si está rodeado, piernas si no)
			const float score = enemy * 1.5f - 0.35f * self + zoneBonus + (existing ? 2.5f : 0.0f);
			candidates.push_back({cell, clicked, face, enemy, self, score, -1});
		}
	}

	g_aaStatLow = statLow;
	g_aaStatSelf = statSelf;

	if (candidates.empty()) {
		g_aaStatus = statSelf > 0 && statLow == 0 ? AA_ST_SELF_DAMAGE : (statLow > 0 ? AA_ST_LOW_DAMAGE : AA_ST_NO_SPOT);
		ExPublish(g_aaOverlay, {});
		return;
	}

	std::sort(candidates.begin(), candidates.end(), [](const AaPlanItem& a, const AaPlanItem& b) {
		return a.score > b.score;
	});

	// Concentrar en la mejor celda; una segunda solo si su daño está cerca del máximo y no es la misma
	std::vector<AaPlanItem> selected;
	selected.reserve(kAaMaxSlots);
	selected.push_back(candidates[0]);
	for (size_t i = 1; i < candidates.size() && (int)selected.size() < kAaMaxSlots; ++i) {
		if (candidates[i].enemy >= candidates[0].enemy * secondRatio &&
		    !ExSameCell(candidates[i].cell, selected[0].cell)) {
			selected.push_back(candidates[i]);
		}
	}

	if (aaRotate) AcAimAt(eye, ExCenterOf(selected[0].cell));

	int lastStatus = AA_ST_WORKING;
	std::vector<ExMark> marks;
	marks.reserve(selected.size());

	for (AaPlanItem& item : selected) {
		int slot = item.jobSlot >= 0 ? item.jobSlot : AaAllocJobSlot();
		ExAnchorJob& job = g_aaJobs[slot];
		if (!job.valid || !ExSameCell(job.cell, item.cell)) {
			job = ExAnchorJob();
			job.valid = true;
			job.cell = item.cell;
			job.tick = g_acTick;
		}

		g_exFast = aaSpeed;
		g_exShadowCharge = aaShadow ? 1 : -1;
		g_exSingleCharge = true;   // v67: AutoAnchor detona con una sola carga
		int r = ExRunAnchor(lp, gm, region, item.cell, item.clicked, item.face, aaSwitch, job, g_aaRetry);
		g_exSingleCharge = false;
		g_exFast = false;
		g_exShadowCharge = -1;
		AhRegister(item.cell);

		if (r == EXR_NO_ITEM) lastStatus = AA_ST_NO_ANCHOR;
		else if (r == EXR_NO_GLOWSTONE) lastStatus = AA_ST_NO_GLOWSTONE;
		else if (r == EXR_NO_SWITCH) lastStatus = AA_ST_NO_SWITCH;
		else if (r == EXR_NO_DETONATOR) { lastStatus = AA_ST_NO_DETONATOR; g_aaNoNewUntil = g_acTick + backoffTicks; }
		else if (r == EXR_REJECTED) { lastStatus = AA_ST_REJECTED; AaAvoidSet(item.cell, rejectTicks); job = ExAnchorJob(); AaFailure(); }

		if (aaRender) {
			ExMark m = ExMarkCell(item.cell, EXM_ANCHOR, 1);
			m.enemy = item.enemy;
			m.self = selfImmune ? -1.0f : item.self;
			m.charge = (int8_t)ExAnchorCharge(AcBlockAt(region, item.cell));
			snprintf(m.label, sizeof(m.label), m.charge >= 0 ? "ANCHOR %d/4" : "ANCHOR", (int)m.charge);
			marks.push_back(m);
		}
	}

	g_aaStatus = lastStatus;
	g_aaLastAct = g_acTick;
	ExPublish(g_aaOverlay, aaRender ? marks : std::vector<ExMark>());
}

#else
static void AutoAnchorOnNormalTick(LocalPlayer*, Level*, GameMode*) {}
#endif

static void RenderAutoAnchor(ImDrawList* dl) {
	ExRenderOverlay(dl, g_aaOverlay, autoAnchor && aaRender, aaFade, blastFillColor, blastLineColor);
}

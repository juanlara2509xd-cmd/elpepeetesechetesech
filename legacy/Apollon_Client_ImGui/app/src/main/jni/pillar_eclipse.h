#pragma once
// Pilar de soporte para AnchorAura3 (de AutoAnchor de Santagrifa): si no hay un punto para el
// ancla, levanta obsidiana junto al rival, de abajo hacia arriba. Usa su propio registro de
// reintentos y su propio lado, para no tocar el estado de AutoAnchor.

struct PilCell { vec3_ti cell, clicked; unsigned char face; uint64_t key; };
static const int kPilMaxBpt = 4;          // bloques por tick
static const int kPilRetryTicks = 2;
static const float kPilReach = 5.5f;      // mas alla el servidor rechaza la colocacion
static AcRetryRing g_pilRetry;
static int g_pilDir = -1;                 // lado del pilar (0 +X, 1 -X, 2 +Z, 3 -Z)

// Apoyo para una celda: bloque real (sin liquido ni interactivo) o una que este mismo tick pone.
static bool PilSupport(BlockSource* region, const vec3_ti& cell, const PilCell* virt, int virtCount, vec3_ti& clicked, unsigned char& face) {
	static const int kDirs[6][4] = {{0, -1, 0, 1}, {1, 0, 0, 4}, {-1, 0, 0, 5}, {0, 0, 1, 2}, {0, 0, -1, 3}, {0, 1, 0, 0}};
	for (const auto& d : kDirs) {
		vec3_ti n{cell.x + d[0], cell.y + d[1], cell.z + d[2]};
		Block* b = AcBlockAt(region, n);
		bool solid = !AcIsAir(b) && !ExIsLiquid(b) && !ExIsInteractive(b);
		if (!solid && AcIsAir(b)) {
			for (int i = 0; i < virtCount; i++) {
				if (ExSameCell(virt[i].cell, n)) { solid = true; break; }
			}
		}
		if (!solid) continue;
		clicked = n;
		face = (unsigned char)d[3];
		return true;
	}
	return false;
}

// Planifica el pilar junto al rival. Devuelve true si el pilar sigue incompleto.
static bool PilPlan(BlockSource* region, const AcEntity& t, const GaxV3& eye, int maxOut, PilCell* out, int& n) {
	n = 0;
	const ExFootprint f = ExFootprintOf(t.box);
	const int top = f.feetY + 2;
	auto column = [&](int d, int& x, int& z) {
		x = d == 0 ? f.x1 + 1 : (d == 1 ? f.x0 - 1 : f.x0);
		z = d == 2 ? f.z1 + 1 : (d == 3 ? f.z0 - 1 : f.z0);
	};
	int order[4] = {0, 1, 2, 3};
	float dist[4];
	for (int d = 0; d < 4; d++) {
		int x, z;
		column(d, x, z);
		float dx = eye.x - ((float)x + 0.5f), dz = eye.z - ((float)z + 0.5f);
		dist[d] = dx * dx + dz * dz;
	}
	std::sort(order, order + 4, [&](int a, int b) {
		if (a == g_pilDir) return b != g_pilDir;
		if (b == g_pilDir) return false;
		return dist[a] < dist[b];
	});
	bool plannedAny = false;
	for (int oi = 0; oi < 4; oi++) {
		const int d = order[oi];
		int x, z;
		column(d, x, z);
		int y = f.feetY - 1, steps = 0;
		while (steps < 8 && AcIsAir(AcBlockAt(region, vec3_ti{x, y, z}))) { y--; steps++; }
		if (steps >= 8) continue;
		if (ExIsLiquid(AcBlockAt(region, vec3_ti{x, y, z}))) continue;
		const int start = y + 1;
		std::vector<vec3_ti> need;
		bool bad = false;
		for (int yy = start; yy <= top; yy++) {
			Block* b = AcBlockAt(region, vec3_ti{x, yy, z});
			if (ExIsLiquid(b)) { bad = true; break; }
			if (AcIsAir(b)) need.push_back(vec3_ti{x, yy, z});
		}
		if (bad || need.empty()) continue;
		if (ExDistToBlock(eye, need.front()) > kPilReach) continue;
		g_pilDir = d;
		plannedAny = true;
		for (const vec3_ti& c : need) {
			if (n >= maxOut) break;
			if (ExDistToBlock(eye, c) > kPilReach) break;
			const uint64_t key = AcPackCell(c.x, c.y, c.z);
			if (g_pilRetry.Recent(key, kPilRetryTicks)) break;  // espera al servidor
			vec3_ti clicked{0, 0, 0};
			unsigned char face = 0;
			if (!PilSupport(region, c, out, n, clicked, face)) break;
			if (!StCellFree(c.x, c.y, c.z)) break;
			out[n++] = PilCell{c, clicked, face, key};
		}
		break;  // una sola columna por tick
	}
	return plannedAny;
}

// Un tick del pilar. Devuelve true si este tick lo ocupa el pilar; false si no hay nada que construir.
static bool PilBuildPillar(LocalPlayer* lp, GameMode* gm, BlockSource* region, const GaxV3& eye, const AcEntity& target) {
	PilCell cand[kPilMaxBpt];
	int n = 0;
	const int budget = ImClamp(aa3BuildBlocks, 1, kPilMaxBpt);
	if (!PilPlan(region, target, eye, budget, cand, n)) return false;
	if (n == 0) return true;  // esperando al servidor o a que se aparte una entidad
	void* ci = (void*)CI;
	AcSlotsBegin(lp);
	int slot = AcSwitchSlot(lp, ci, aaSwitch, Ac::NameObsidian);
	if (slot < 0) slot = AcSwitchSlot(lp, ci, aaSwitch, Ac::NameNetheriteBlock);
	if (slot < 0) { AcSlotsEnd(lp, ci); return true; }
	AcAimAt(eye, ExCenterOf(cand[0].cell));
	for (int i = 0; i < n; i++) {
		OffhandFn<void (*)(void*, const void*, unsigned char, bool)>(Ac::GameModeBuildBlock)(
			(void*)gm, &cand[i].clicked, cand[i].face, false);
		g_pilRetry.Note(cand[i].key);
	}
	lp->swing();
	AcSlotsEnd(lp, ci);
	return true;
}

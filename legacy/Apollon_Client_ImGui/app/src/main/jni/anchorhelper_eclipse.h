#pragma once
// AnchorHelper (v13): carga y explota en bucle SOLO las anclas que AutoAnchor (o AnchorAura3,
// cuando se porte) ha colocado. Las anclas que pone el jugador no se tocan.
// Reusa ExRunAnchor (colocar / cargar / explotar) de explosives_eclipse.h, igual que AutoAnchor.

struct AhSlot {
	vec3_ti cell{0, 0, 0};
	ExAnchorJob job;
	AcRetryRing retry;
	bool used = false;
};
static const int kAhSlots = 8;
static AhSlot g_ahSlots[kAhSlots];

// Registro de anclas propias: lo llaman AutoAnchor (y mas adelante AnchorAura3) al usar una celda.
static void AhRegister(const vec3_ti& cell) {
	for (auto& s : g_ahSlots) if (s.used && ExSameCell(s.cell, cell)) return;
	for (auto& s : g_ahSlots) {
		if (!s.used) {
			s.used = true;
			s.cell = cell;
			s.job = ExAnchorJob();
			s.retry = AcRetryRing();  // v33: un slot reutilizado no hereda reintentos
			return;
		}
	}
	// lleno: se reemplaza el slot con el trabajo mas antiguo (menor tick), no el primero
	AhSlot* oldest = &g_ahSlots[0];
	for (auto& s : g_ahSlots) if (s.job.tick < oldest->job.tick) oldest = &s;
	oldest->cell = cell;
	oldest->job = ExAnchorJob();
	oldest->retry = AcRetryRing();
}

static void AhClear() {
	for (auto& s : g_ahSlots) {
		s.used = false;
		s.retry = AcRetryRing();  // v33: sin reintentos heredados
	}
}

static void AnchorHelperOnNormalTick(LocalPlayer* lp, Level* level, GameMode* gm) {
	(void)level;
	if (!anchorHelper || !lp || !gm || !GaxValid(lp) || lp->getHealth() <= 0) {
		AhClear();
		return;
	}
	BlockSource* region = lp->getDimensionBlockSource();
	if (!region) return;
	GaxV3 eye = GaxPos(lp);
	eye.y += 1.62f;
	for (auto& s : g_ahSlots) {
		if (!s.used) continue;
		if (!ExIsAnchorBlock(AcBlockAt(region, s.cell))) {  // ya no existe: se suelta
			s.used = false;
			continue;
		}
		if (ExDistToBlock(eye, s.cell) > ahRange) continue;  // fuera de alcance: se espera
		vec3_ti clicked{0, 0, 0};
		unsigned char face = 0;
		if (!ExAnchor(region, s.cell, clicked, face)) continue;
		ExRunAnchor(lp, gm, region, s.cell, clicked, face, aaSwitch, s.job, s.retry);
		break;  // una ancla por tick: como AutoAnchor, sin reventar el ritmo del juego
	}
}

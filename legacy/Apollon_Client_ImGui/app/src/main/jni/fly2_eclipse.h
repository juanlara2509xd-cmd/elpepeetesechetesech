#pragma once
// Fly2, portado de Fly2 Bypass (Man Lay214) a Eclipse.
//
// Diferencias con el original, por la base de Eclipse:
//  - La entrada es el joystick (FlyReadInput), no WASD: en Android no hay
//    teclado. Salto y agacharse vienen de los botones, como en Fly.
//  - Velocidades por entorno (aire, tierra, agua) en f2Env.
//  - Sin sneak automatico: el agachado lo maneja Fly con sus paquetes.
// Fly2 tiene prioridad: mientras esta activo, Fly y BypassFly no escriben la
// velocidad (ver FlyOnNormalTick en fly_eclipse.h).

static uint32_t g_f2Tick = 0;
static float g_f2Boost = 0.0f;
static bool g_f2Was = false;

static void Fly2OnNormalTick(LocalPlayer* player) {
	if (!fly2) {
		if (g_f2Was) { g_f2Was = false; g_f2Tick = 0; g_f2Boost = 0.0f; }
		return;
	}
	if (!g_f2Was) { g_f2Was = true; g_f2Tick = 0; g_f2Boost = 0.0f; }
	if (!player) return;
	g_f2Tick++;

	const vec3_t pos = *FlyStateVector(player);
	const FlyInput in = FlyReadInput(player);

	// Agua o lava a la altura de los pies y de la cintura (detección por bloque).
	BlockSource* region = player->getDimensionBlockSource();
	auto liquidAt = [&](int x, int y, int z) {
		Block* b = AcBlockAt(region, vec3_ti{x, y, z});
		return b && !AcIsAir(b) && ExIsLiquid(b);
	};
	const int bx = (int)floorf(pos.x), by = (int)floorf(pos.y), bz = (int)floorf(pos.z);
	const bool water = region && (liquidAt(bx, by, bz) || liquidAt(bx, by + 1, bz));
	bool ground = false;
	if (region && !water) {
		Block* b = AcBlockAt(region, vec3_ti{bx, by - 1, bz});
		ground = b && !AcIsAir(b) && !ExIsLiquid(b);
	}
	const float* e = f2Env[water ? 2 : (ground ? 1 : 0)];

	// Reduccion de velocidad lejos del origen (normalizacion de Fly2).
	const float threshold = (float)ImMax(1, f2Distance);
	const float minMult = ImClamp(f2SpeedMin, 0.1f, 1.0f);
	float mult = 1.0f;
	const float dist = sqrtf(pos.x * pos.x + pos.z * pos.z);
	if (dist > threshold) {
		const float k = (dist - threshold) / threshold;
		const float reduction = ImClamp(k * f2Normalize, 0.0f, 1.0f);
		mult = 1.0f - (1.0f - minMult) * reduction;
	}

	// Vertical: planeo mas la velocidad del salto o del agacharse.
	float glide = e[F2_GLIDE];
	if (in.up != in.down) {
		if (in.up) glide += in.moving ? e[F2_VER_UP] : e[F2_VER_ONLY_UP];
		else glide -= in.moving ? e[F2_VER_DOWN] : e[F2_VER_ONLY_DOWN];
	}
	if (f2Stab && g_f2Tick % 20 == 0) glide *= 0.98f;

	// El impulso de tiempo solo acumula con movimiento hacia arriba.
	if (!(f2Timer && in.moving && in.up)) g_f2Boost = 0.0f;

	if (!in.moving) {
		FlySetVelocity(player, 0.0f, glide, 0.0f);
		return;
	}

	// Horizontal: la base, o la del salto / agacharse si se pulsa.
	float speed = e[F2_HOR];
	if (in.up != in.down) speed = in.up ? e[F2_HOR_UP] : e[F2_HOR_DOWN];
	speed *= mult;
	if (f2Timer && in.up) {
		g_f2Boost += 0.1f;
		if (g_f2Boost >= 1.0f) {
			speed *= 1.1f;
			g_f2Boost = 0.0f;
		}
	}

	// Retardo de paquetes: el horizontal solo se escribe en algunos ticks.
	const int period = 1 + (int)(f2PacketDelay * 20.0f);
	if (g_f2Tick % period == 0) FlySetVelocity(player, in.dirX * speed, glide, in.dirZ * speed);
	else FlyVelocity(player)->y = glide;
}

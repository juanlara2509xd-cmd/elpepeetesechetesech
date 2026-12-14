#pragma once
// Proteccion anticrash (modulo "Anti-crash", pagina Otros). Usa solo offsets verificados del proyecto:
// BlockSource::getBlock (Offsets64::GetBlock, el mismo que usa hook_classes.h).
// Lo que hace: si el hook recibe un BlockSource nulo devuelve nullptr en vez de desreferenciarlo.
// Fuera de eso no toca nada: no escribe en mapas ni en otros hilos, y no cambia la ruta caliente.
// No cubre ActorEvent ni nombres de items: Eclipse no tiene offsets verificados para esos.

// safeGuard se declara en variables.h (control desde el modulo)
static Block* (*old_BlockSourceGetBlockSafe)(BlockSource*, const vec3_ti&) = nullptr;

static Block* new_BlockSourceGetBlockSafe(BlockSource* region, const vec3_ti& pos) {
	if (!old_BlockSourceGetBlockSafe) return nullptr;  // hook sin trampolin: no llamar a un puntero vacio
	if (safeGuard && !region) return nullptr;
	return old_BlockSourceGetBlockSafe(region, pos);
}

static void SafeGuardInstall() {
	A64HookFunction((void*)getAbsoluteAddress(MineLib, Offsets64::GetBlock),
		(void*)new_BlockSourceGetBlockSafe, (void**)&old_BlockSourceGetBlockSafe);
}

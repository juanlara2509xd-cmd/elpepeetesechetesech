#pragma once

#include "fly_eclipse.h"
#include "killaurar_eclipse.h"
#include "crystalaura_eclipse.h"

namespace EclipseClient {

    // NOTA: Se elimina 'InitializeSystems' para evitar sobrescribir Eclipse.json.
    // Los estados (gatoAuraX, crystalAura, testFly, etc.) deben ser cargados
    // y gestionados exclusivamente por el sistema de configuracion del cliente.

    // Bucle unificado. Todavia no esta conectado: main.cpp conserva sus llamadas individuales.
    static void OnGlobalNormalTick(LocalPlayer* lp, Level* level, GameMode* gm, BlockSource* region) {
        if (!lp || !level || !gm) return;

        // 1. Movimiento y anti-lagback
        FlyOnNormalTick(lp);

        // 2. Combate y rotaciones (KillauraR)
        KillauraROnNormalTick(lp, level, gm, region);

        // 3. AutoCrystal fluido
        CrystalAuraOnNormalTick(lp, level, gm);
    }

    // Renderizado unificado. Todavia no esta conectado: menu.h conserva su llamada.
    static void OnGlobalRender(ImDrawList* draw_list, vec3_t cameraPos, glm::vec2 axisFov, glm::mat4 viewMatrix) {
        RenderKillauraRTarget(draw_list, cameraPos, axisFov, viewMatrix);
    }
}

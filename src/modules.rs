// Generado por tools/gen_modules.py a partir de lang_eclipse.h (ECLIPSE_MODULES).
// No editar a mano: regenerar con el script si cambia el registro.

use super::flags;
use super::Page;

pub struct ModuleInfo {
    /// Clave de config. Igual al nombre de la variable en C++ (no renombrar).
    pub key: &'static str,
    pub page: Page,
    pub flags: u32,
    /// [espanol, ingles]
    pub name: [&'static str; 2],
    /// [espanol, ingles]
    pub desc: [&'static str; 2],
}

pub const MOD_COUNT: usize = 191;

pub static MODULES: [ModuleInfo; MOD_COUNT] = [
    ModuleInfo {
        key: "alwaysSprinting",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Correr siempre", "Always sprint"],
        desc: ["Mantiene el sprint activo sin tocar el botón de correr.", "Keeps you sprinting without holding the sprint button."],
    },
    ModuleInfo {
        key: "noSlowDown",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Sin ralentización", "No slowdown"],
        desc: ["Comer, usar el escudo o tensar el arco ya no te frena.", "Eating, blocking or drawing a bow no longer slows you down."],
    },
    ModuleInfo {
        key: "offSlowdownTrigger",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Sin telarañas", "No cobweb"],
        desc: ["Las telarañas y bloques parecidos ya no te frenan.", "Cobwebs and similar blocks no longer slow you down."],
    },
    ModuleInfo {
        key: "noJumpDelay",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Salto sin espera", "No jump delay"],
        desc: ["Quita la pausa entre saltos seguidos.", "Removes the pause between consecutive jumps."],
    },
    ModuleInfo {
        key: "fastFall",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Caída rápida", "Fast fall"],
        desc: ["Caes más rápido al dejar un borde.", "You fall faster after leaving a ledge."],
    },
    ModuleInfo {
        key: "step",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Subir bloques", "Step"],
        desc: ["Subes bloques completos caminando, sin saltar.", "Walk up full blocks without jumping."],
    },
    ModuleInfo {
        key: "ladderFly",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Vuelo en escaleras", "Ladder fly"],
        desc: ["Subes escaleras y enredaderas a gran velocidad.", "Climb ladders and vines at high speed."],
    },
    ModuleInfo {
        key: "noclip",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Noclip", "Noclip"],
        desc: ["Atraviesas bloques. Combínalo con vuelo para no caer.", "Move through blocks. Combine it with flight to avoid falling."],
    },
    ModuleInfo {
        key: "creativeFly",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Vuelo creativo", "Creative fly"],
        desc: ["Te permite volar como en modo creativo.", "Lets you fly like in creative mode."],
    },
    ModuleInfo {
        key: "forceCreativeFly",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Forzar vuelo creativo", "Force creative fly"],
        desc: ["Mantiene el vuelo aunque el servidor intente quitarlo.", "Keeps flight on even if the server tries to remove it."],
    },
    ModuleInfo {
        key: "offWaterTrigger",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Sin agua", "No water"],
        desc: ["El agua deja de frenarte y de empujarte.", "Water no longer slows or pushes you."],
    },
    ModuleInfo {
        key: "strafe",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Strafe", "Strafe"],
        desc: ["Cambias de dirección en el aire sin perder impulso.", "Change direction mid-air without losing momentum."],
    },
    ModuleInfo {
        key: "offDrown",
        page: Page::Movement,
        flags: flags::LIST,
        name: ["Sin ahogo", "No drowning"],
        desc: ["Evita el daño por ahogo en agua y lava.", "Prevents drowning damage in water and lava."],
    },
    ModuleInfo {
        key: "damageFly",
        page: Page::Movement,
        flags: flags::LIST,
        name: ["Vuelo por daño", "Damage fly"],
        desc: ["Te impulsa al recibir daño. Corre para controlarlo.", "Boosts you when you take damage. Sprint to control it."],
    },
    ModuleInfo {
        key: "gatoFly",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Fly", "Fly"],
        desc: ["Vuelo de GatoClient. El joystick te mueve; salta para subir y toca agacharse para bajar (otro toque lo para).", "GatoClient flight. The joystick moves you; jump to rise and tap sneak to descend (tap again to stop)."],
    },
    ModuleInfo {
        key: "bypassFly",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["BypassFly", "BypassFly"],
        desc: ["Vuelo de GatoClient con fase de bypass al subir mientras te mueves. Mismos controles que Fly.", "GatoClient flight with a bypass phase while rising and moving. Same controls as Fly."],
    },
    ModuleInfo {
        key: "flyLookControl",
        page: Page::Movement,
        flags: flags::NONE,
        name: ["Subir y bajar mirando", "Rise and descend by looking"],
        desc: ["Además de los botones, mirar hacia arriba o abajo sube o baja. Sin conexión a un servidor siempre está activo.", "Besides the buttons, looking up or down rises or descends. Always on when not connected to a server."],
    },
    ModuleInfo {
        key: "flyDynamic",
        page: Page::Movement,
        flags: flags::NONE,
        name: ["Velocidad dinámica", "Dynamic speed"],
        desc: ["Al subir usa las velocidades dinámicas en lugar de las normales.", "Uses the dynamic speeds instead of the normal ones while rising."],
    },
    ModuleInfo {
        key: "flyAntiKick",
        page: Page::Movement,
        flags: flags::NONE,
        name: ["Anti-expulsión", "Anti-kick"],
        desc: ["Oscila un poco en el aire cuando estás quieto para que el servidor no te expulse por volar.", "Bobs slightly in the air while idle so the server doesn't kick you for flying."],
    },
    ModuleInfo {
        key: "fly2",
        page: Page::Movement,
        flags: flags::NOLAN | flags::LIST,
        name: ["Fly2", "Fly2"],
        desc: ["Vuelo de Fly2 (Man Lay214) con velocidades por entorno. Usa el joystick y los botones de salto y agacharse; tiene prioridad sobre Fly y BypassFly.", "Fly2 flight (Man Lay214) with speeds per environment. Uses the joystick and the jump and sneak buttons; takes priority over Fly and BypassFly."],
    },
    ModuleInfo {
        key: "killAura",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["KillAura", "KillAura"],
        desc: ["Ataca automáticamente a los jugadores dentro del alcance.", "Automatically attacks players within range."],
    },
    ModuleInfo {
        key: "gatoAuraX",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["KillauraR", "KillauraR"],
        desc: ["Aura de GatoClient con 16 modos de rotación: ataca a los jugadores dentro del alcance y gira hacia ellos.", "GatoClient aura with 16 rotation modes: attacks players within range and turns toward them."],
    },
    ModuleInfo {
        key: "gaxHurttime",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Respetar invulnerabilidad", "Hurttime check"],
        desc: ["No golpea mientras el objetivo sigue invulnerable por el golpe anterior.", "Doesn't hit while the target is still invulnerable from the last hit."],
    },
    ModuleInfo {
        key: "gaxAttackMobs",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Atacar mobs", "Attack mobs"],
        desc: ["También ataca a los mobs dentro del alcance.", "Also attacks mobs within range."],
    },
    ModuleInfo {
        key: "gaxRandomizeHit",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Golpes aleatorios", "Randomize hit"],
        desc: ["Usa la probabilidad de golpe para saltarse algunos ataques.", "Uses the hit chance to skip some attacks."],
    },
    ModuleInfo {
        key: "gaxTargetVisualize",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Marcar objetivo", "Target visualize"],
        desc: ["Dibuja la caja del objetivo actual.", "Draws the current target's box."],
    },
    ModuleInfo {
        key: "gaxNoSwing",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Sin animación de golpe", "No swing"],
        desc: ["Ataca sin mover el brazo.", "Attacks without swinging the arm."],
    },
    ModuleInfo {
        key: "gaxMoveCamera",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Girar la cámara", "Turn the camera"],
        desc: ["Además de la cabeza y de lo que recibe el servidor, gira tu cámara hacia el objetivo, como en GatoClient.", "Besides your head and what the server receives, turns your camera toward the target, like GatoClient."],
    },
    ModuleInfo {
        key: "offhand",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["Offhand", "Offhand"],
        desc: ["Mantiene un tótem o un escudo en la segunda mano, moviéndolo desde el inventario.", "Keeps a totem or a shield in your offhand, moving it from your inventory."],
    },
    ModuleInfo {
        key: "offhandSmart",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Modo inteligente", "Smart mode"],
        desc: ["Escudo con vida alta y tótem con vida baja.", "Shield at high health, totem at low health."],
    },
    ModuleInfo {
        key: "offhandSurroundOnly",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Escudo solo rodeado", "Shield only when surrounded"],
        desc: ["Solo pone el escudo si los cuatro bloques alrededor de tus pies son sólidos.", "Only uses the shield if the four blocks around your feet are solid."],
    },
    ModuleInfo {
        key: "popCounter",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["PopCounter", "PopCounter"],
        desc: ["Cuenta los tótems que usa cada jugador y lo avisa en tu chat, como el PopCounter de GatoClient. También avisa cuántos usó al morir.", "Counts the totems each player uses and tells you in your chat, like GatoClient's PopCounter. It also tells you how many they used when they die."],
    },
    ModuleInfo {
        key: "popCountSelf",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Contar los tuyos", "Track self"],
        desc: ["También avisa cuando tú usas un tótem.", "Also tells you when you use a totem."],
    },
    ModuleInfo {
        key: "popCountFriends",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Contar amigos", "Track friends"],
        desc: ["También avisa cuando un amigo usa un tótem.", "Also tells you when a friend uses a totem."],
    },
    ModuleInfo {
        key: "popSendPop",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Mensaje al popear", "Send pop message"],
        desc: ["Escribe en el chat del servidor cuando un enemigo usa un tótem, con uno de tus mensajes.", "Writes in the server chat when an enemy uses a totem, with one of your messages."],
    },
    ModuleInfo {
        key: "popSendDeath",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Mensaje al morir", "Send death message"],
        desc: ["Escribe en el chat del servidor cuántos tótems usó un enemigo al morir.", "Writes in the server chat how many totems an enemy used when they die."],
    },
    ModuleInfo {
        key: "popRandomMessage",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Mensajes al azar", "Random messages"],
        desc: ["Elige un mensaje al azar de la lista. Apagado, los usa en orden.", "Picks a random message from the list. When off, they're used in order."],
    },
    ModuleInfo {
        key: "useGeyserCooldown",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Espera de Geyser", "Geyser cooldown"],
        desc: ["Sincroniza los golpes con la recarga de ataque de los servidores Geyser.", "Syncs hits with the attack cooldown used by Geyser servers."],
    },
    ModuleInfo {
        key: "hitBox",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["HitBox", "HitBox"],
        desc: ["Agranda la caja de impacto de los jugadores para acertar más fácil.", "Enlarges players' hitboxes so they are easier to hit."],
    },
    ModuleInfo {
        key: "swing",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Animación de golpe", "Swing"],
        desc: ["Muestra la animación del brazo al atacar.", "Plays the arm swing animation when attacking."],
    },
    ModuleInfo {
        key: "rotations",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Rotaciones", "Rotations"],
        desc: ["Gira la cabeza y el cuerpo hacia el objetivo.", "Turns your head and body toward the target."],
    },
    ModuleInfo {
        key: "targetLock",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Fijar objetivo", "Target lock"],
        desc: ["Mueve tu cámara para seguir al objetivo.", "Moves your camera to follow the target."],
    },
    ModuleInfo {
        key: "hurtCheck",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Respetar invulnerabilidad", "Hurt check"],
        desc: ["No ataca mientras el objetivo sigue invulnerable por el golpe anterior.", "Skips attacks while the target is still invulnerable from the last hit."],
    },
    ModuleInfo {
        key: "emulateNativeAttack",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["Simular ataque nativo", "Simulate native attack"],
        desc: ["Ataca como si tocaras la pantalla. Se recomienda activar el toque dividido.", "Attacks as if you tapped the screen. Split touch is recommended."],
    },
    ModuleInfo {
        key: "mobAura",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["MobAura", "MobAura"],
        desc: ["Ataca automáticamente a las criaturas cercanas.", "Automatically attacks nearby mobs."],
    },
    ModuleInfo {
        key: "killItems",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["Destruir objetos cercanos", "Kill nearby items"],
        desc: ["Golpea los objetos tirados en el suelo a tu alrededor.", "Hits dropped items lying around you."],
    },
    ModuleInfo {
        key: "antiFireball",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["Anti bola de fuego", "Anti fireball"],
        desc: ["Devuelve las bolas de fuego que se acercan.", "Deflects incoming fireballs."],
    },
    ModuleInfo {
        key: "autoClicker",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["Autoclic", "Auto clicker"],
        desc: ["Ataca o rompe una y otra vez con el retraso elegido.", "Attacks or breaks repeatedly with the chosen delay."],
    },
    ModuleInfo {
        key: "antiKnockback",
        page: Page::Combat,
        flags: flags::NOLAN | flags::LIST,
        name: ["Anti empuje", "Anti knockback"],
        desc: ["Anula el retroceso al recibir golpes.", "Cancels knockback when you get hit."],
    },
    ModuleInfo {
        key: "clickAutoMine",
        page: Page::Building,
        flags: flags::LIST,
        name: ["Minado con un toque", "One-tap auto mine"],
        desc: ["Mina el bloque completo con un solo toque.", "Mines the whole block with a single tap."],
    },
    ModuleInfo {
        key: "fastBridge",
        page: Page::Building,
        flags: flags::LIST,
        name: ["Construcción automática", "Auto build"],
        desc: ["Coloca bloques sin parar mientras mantienes el botón de construir.", "Keeps placing blocks while you hold the build button."],
    },
    ModuleInfo {
        key: "blockReach",
        page: Page::Building,
        flags: flags::LIST,
        name: ["Alcance creativo", "Creative block reach"],
        desc: ["Usa el alcance de colocación del modo creativo.", "Uses creative mode block placement reach."],
    },
    ModuleInfo {
        key: "antiBot",
        page: Page::Players,
        flags: flags::NONE,
        name: ["Anti bot", "Anti bot"],
        desc: ["Detecta jugadores falsos del servidor y los ignora en la lista, el ESP y el aura.", "Detects fake server players and ignores them in the list, the ESP and the aura."],
    },
    ModuleInfo {
        key: "fakePlayer",
        page: Page::Players,
        flags: flags::LIST,
        name: ["Jugador falso", "Fake player"],
        desc: ["Agrega un jugador de prueba con física, vida, armadura y tótems que solo existe en tu cliente, como el FakePlayer de GatoClient.", "Adds a test player with physics, health, armor and totems that only exists on your client, like GatoClient's FakePlayer."],
    },
    ModuleInfo {
        key: "fakePlayerGapples",
        page: Page::Players,
        flags: flags::NONE,
        name: ["Come manzanas doradas", "Eats golden apples"],
        desc: ["Con poca vida come una manzana dorada: absorción y regeneración, como un jugador.", "At low health it eats a golden apple: absorption and regeneration, like a player."],
    },
    ModuleInfo {
        key: "fakePlayerMove",
        page: Page::Players,
        flags: flags::NONE,
        name: ["Caminar en círculo", "Walk in circles"],
        desc: ["El jugador falso da vueltas alrededor de donde apareció.", "The fake player walks around where it appeared."],
    },
    ModuleInfo {
        key: "fakePlayerCombat",
        page: Page::Players,
        flags: flags::NONE,
        name: ["Pelea simulada", "Simulated fight"],
        desc: ["Recibe golpes tuyos cada poco, con el arma que tengas en la mano: usa sus tótems, muere y reaparece.", "Takes hits from you every so often, with the weapon in your hand: uses its totems, dies and respawns."],
    },
    ModuleInfo {
        key: "fakePlayerNoKnockback",
        page: Page::Players,
        flags: flags::NONE,
        name: ["Sin empuje", "No knockback"],
        desc: ["Los golpes y las explosiones no lo mueven, como el FakePlayer de GatoClient: se queda en su sitio para probar cristales y auras.", "Hits and explosions don't move it, like GatoClient's FakePlayer: it stays put to test crystals and auras."],
    },
    ModuleInfo {
        key: "fakePlayerInfinite",
        page: Page::Players,
        flags: flags::NONE,
        name: ["Vida infinita", "Infinite health"],
        desc: ["Nunca muere: cada golpe mortal le hace usar un tótem que no se gasta y vuelve con la vida llena, como en GatoClient. El contador de pops los cuenta igual.", "Never dies: every lethal hit pops a totem that never runs out and it comes back at full health, like in GatoClient. The pop counter still counts them."],
    },
    ModuleInfo {
        key: "xrayDefault",
        page: Page::Visuals,
        flags: flags::XRAY | flags::LIST,
        name: ["Xray", "Xray"],
        desc: ["Muestra los minerales elegidos a través de los bloques.", "Shows the selected ores through blocks."],
    },
    ModuleInfo {
        key: "xrayCaves",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Xray de cuevas", "Xray caves"],
        desc: ["Deja ver las cuevas a través del terreno.", "Lets you see caves through terrain."],
    },
    ModuleInfo {
        key: "xrayCam",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Cámara Xray", "Xray camera"],
        desc: ["En tercera persona, la cámara atraviesa los bloques.", "In third person, the camera passes through blocks."],
    },
    ModuleInfo {
        key: "enableFov",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["FOV personalizado", "Custom FOV"],
        desc: ["Cambia el campo de visión con el control deslizante.", "Changes the field of view with the slider."],
    },
    ModuleInfo {
        key: "customFov",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["FOV sin límite", "Unlimited FOV"],
        desc: ["Reemplaza el campo de visión por un valor fijo de 1 a 359, como el CustomFov de GatoClient.", "Replaces the field of view with a fixed value from 1 to 359, like GatoClient's CustomFov."],
    },
    ModuleInfo {
        key: "fullBright",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Brillo total", "Full bright"],
        desc: ["Ilumina todo como si fuera de día.", "Lights everything up as if it were daytime."],
    },
    ModuleInfo {
        key: "osmtBoost",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Optimización OSMT", "OSMT boost"],
        desc: ["Simplifica el renderizado para ganar FPS.", "Simplifies rendering to gain FPS."],
    },
    ModuleInfo {
        key: "look360",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Vista libre", "Freelook"],
        desc: ["Mueve la cámara sin girar a tu personaje.", "Move the camera without turning your character."],
    },
    ModuleInfo {
        key: "noHurtCam",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Sin sacudida por daño", "No hurt cam"],
        desc: ["Quita el temblor de cámara al recibir daño.", "Removes the camera shake when you take damage."],
    },
    ModuleInfo {
        key: "noCamDist",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Sin distorsión de cámara", "No camera distortion"],
        desc: ["Quita la distorsión de las náuseas y los portales.", "Removes nausea and portal distortion."],
    },
    ModuleInfo {
        key: "noBoatRotation",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Giro libre en bote", "No boat rotation limit"],
        desc: ["Te deja mirar en cualquier dirección desde un bote.", "Look in any direction while in a boat."],
    },
    ModuleInfo {
        key: "noCamSleep",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Sin viñeta al dormir", "No sleep vignette"],
        desc: ["Quita el oscurecimiento al acostarte.", "Removes the darkening when you lie in bed."],
    },
    ModuleInfo {
        key: "placeCam",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Fijar cámara", "Place camera"],
        desc: ["En tercera persona, deja la cámara fija en un punto.", "In third person, keeps the camera fixed in place."],
    },
    ModuleInfo {
        key: "antiInvis",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Ver invisibles", "Anti invisibility"],
        desc: ["Muestra a los jugadores con invisibilidad.", "Reveals players under the invisibility effect."],
    },
    ModuleInfo {
        key: "derp",
        page: Page::Visuals,
        flags: flags::NOLAN | flags::LIST,
        name: ["Derp", "Derp"],
        desc: ["Tu cabeza gira sin parar para los demás jugadores.", "Your head spins constantly for other players."],
    },
    ModuleInfo {
        key: "noBlur",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Sin desenfoque", "No blur"],
        desc: ["Quita el desenfoque detrás de los menús del juego.", "Removes the blur behind game menus."],
    },
    ModuleInfo {
        key: "antiBlind",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Anti ceguera", "Anti blindness"],
        desc: ["Anula la ceguera y la oscuridad, y activa la niebla despejada.", "Cancels blindness and darkness, and turns on clear fog."],
    },
    ModuleInfo {
        key: "showPaperdoll",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Mostrar siempre el muñeco", "Always show paperdoll"],
        desc: ["Deja visible el modelo del jugador en la esquina de la pantalla.", "Keeps the player model visible in the corner of the screen."],
    },
    ModuleInfo {
        key: "noCaveVignette",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Sin viñeta de cueva", "No cave vignette"],
        desc: ["Quita el borde oscuro dentro de las cuevas.", "Removes the dark border inside caves."],
    },
    ModuleInfo {
        key: "deathPosition",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Posición de muerte", "Death position"],
        desc: ["Marca en el mundo el lugar de tu última muerte.", "Marks the place of your last death in the world."],
    },
    ModuleInfo {
        key: "esp",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["ESP", "ESP"],
        desc: ["Dibuja información de los jugadores a través de las paredes.", "Draws player information through walls."],
    },
    ModuleInfo {
        key: "espBox",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Caja", "Box"],
        desc: ["Dibuja una caja alrededor de cada jugador.", "Draws a box around each player."],
    },
    ModuleInfo {
        key: "espLine",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Líneas", "Tracers"],
        desc: ["Traza una línea desde el origen elegido hasta cada jugador.", "Draws a line from the chosen origin to each player."],
    },
    ModuleInfo {
        key: "espDistance",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Distancia", "Distance"],
        desc: ["Muestra a cuántos bloques está cada jugador.", "Shows how many blocks away each player is."],
    },
    ModuleInfo {
        key: "espNametag",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Nombre", "Nametag"],
        desc: ["Muestra el nombre del jugador con sus colores.", "Shows the player's name with its colors."],
    },
    ModuleInfo {
        key: "espHealth",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Vida", "Health"],
        desc: ["Muestra la vida en números junto a un corazón.", "Shows health as a number next to a heart."],
    },
    ModuleInfo {
        key: "espPlatform",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Plataforma", "Platform"],
        desc: ["Muestra el dispositivo desde el que juega cada jugador.", "Shows the device each player is playing on."],
    },
    ModuleInfo {
        key: "espHealthBar",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Barra de vida", "Health bar"],
        desc: ["Dibuja una barra de vida al costado de cada jugador.", "Draws a health bar beside each player."],
    },
    ModuleInfo {
        key: "espHealthColor",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Color por vida", "Health color"],
        desc: ["Colorea la caja y las líneas según la vida restante.", "Colors the box and tracers by remaining health."],
    },
    ModuleInfo {
        key: "espHealthGradient",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Degradado de vida", "Health gradient"],
        desc: ["Usa un degradado suave de rojo a verde en lugar de tres colores fijos.", "Uses a smooth red-to-green gradient instead of three fixed colors."],
    },
    ModuleInfo {
        key: "espDistanceScale",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Escalar por distancia", "Scale by distance"],
        desc: ["Engrosa las líneas de los jugadores cercanos y afina las de los lejanos.", "Thicker lines for close players, thinner for distant ones."],
    },
    ModuleInfo {
        key: "espPaletteColor",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Usar la paleta compartida", "Use shared palette"],
        desc: ["Pinta a los jugadores con la paleta en lugar de un color fijo.", "Colors players with the palette instead of a fixed color."],
    },
    ModuleInfo {
        key: "tracerGradient",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Líneas con degradado", "Gradient tracers"],
        desc: ["La línea pasa del color secundario al color del jugador.", "The line blends from the secondary color to the player's color."],
    },
    ModuleInfo {
        key: "damageIndicators",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Números de daño", "Damage numbers"],
        desc: ["Muestra el daño y la curación sobre los jugadores.", "Shows damage and healing above players."],
    },
    ModuleInfo {
        key: "espPops",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Tótems usados", "Totem pops"],
        desc: ["Muestra junto al nombre cuántos tótems usó el jugador desde su última muerte.", "Shows next to the name how many totems the player used since their last death."],
    },
    ModuleInfo {
        key: "pearlTracker",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["PearlTracker", "PearlTracker"],
        desc: ["Dibuja el recorrido de las perlas de ender en el aire, como el PearlTracker de GatoClient.", "Draws the path of ender pearls in flight, like GatoClient's PearlTracker."],
    },
    ModuleInfo {
        key: "pearlPredict",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Predecir caída", "Predict landing"],
        desc: ["Sigue la trayectoria de cada perla y marca dónde va a caer.", "Follows each pearl's trajectory and marks where it will land."],
    },
    ModuleInfo {
        key: "pearlOwner",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Mostrar quién la tiró", "Show thrower"],
        desc: ["Escribe el nombre del jugador más cercano al punto de lanzamiento.", "Shows the name of the player closest to where it was thrown."],
    },
    ModuleInfo {
        key: "logSpot",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["LogSpot", "LogSpot"],
        desc: ["Marca con una caja el lugar donde un jugador cercano se desconectó.", "Marks with a box where a nearby player logged out."],
    },
    ModuleInfo {
        key: "logSpotNotify",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Avisar en el chat", "Notify in chat"],
        desc: ["Escribe en tu chat quién se desconectó y dónde.", "Writes in your chat who logged out and where."],
    },
    ModuleInfo {
        key: "waypoints",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Waypoints", "Waypoints"],
        desc: ["Muestra en el mundo los puntos que guardaste, con su nombre.", "Shows the points you saved in the world, with their names."],
    },
    ModuleInfo {
        key: "waypointDistance",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Mostrar distancia", "Show distance"],
        desc: ["Agrega a cuántos bloques está cada punto.", "Adds how many blocks away each point is."],
    },
    ModuleInfo {
        key: "chunkBorders",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Bordes de chunk", "Chunk borders"],
        desc: ["Dibuja los límites del chunk donde estás y las esquinas de los vecinos.", "Draws the edges of the chunk you're in and the corners of its neighbors."],
    },
    ModuleInfo {
        key: "screenTint",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Tinte de pantalla", "Screen tint"],
        desc: ["Cubre la pantalla del juego con un color translúcido.", "Covers the game screen with a translucent color."],
    },
    ModuleInfo {
        key: "holeEsp",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["HoleESP", "HoleESP"],
        desc: ["Marca los hoyos de bedrock y obsidiana donde los cristales no te alcanzan, como el HoleESP de GatoClient.", "Marks the bedrock and obsidian holes where crystals can't reach you, like GatoClient's HoleESP."],
    },
    ModuleInfo {
        key: "holeEspFill",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Relleno degradado", "Gradient fill"],
        desc: ["Rellena cada hoyo con un degradado que se desvanece hacia arriba.", "Fills each hole with a gradient that fades upward."],
    },
    ModuleInfo {
        key: "holeEspOutline",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Contorno", "Outline"],
        desc: ["Dibuja el borde del suelo de cada hoyo.", "Draws the edge of each hole's floor."],
    },
    ModuleInfo {
        key: "allEsp",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["AllESP", "AllESP"],
        desc: ["Resalta los bloques y las entidades que elijas, a través de las paredes, como el AllESP de GatoClient.", "Highlights the blocks and entities you choose, through walls, like GatoClient's AllESP."],
    },
    ModuleInfo {
        key: "allEspPlayers",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Jugadores", "Players"],
        desc: ["Caja en cada jugador.", "A box on every player."],
    },
    ModuleInfo {
        key: "allEspMobs",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Mobs", "Mobs"],
        desc: ["Caja en cada animal o monstruo.", "A box on every animal or monster."],
    },
    ModuleInfo {
        key: "allEspItems",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Items tirados", "Dropped items"],
        desc: ["Caja en los items que hay en el suelo.", "A box on items lying on the ground."],
    },
    ModuleInfo {
        key: "allEspXp",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Orbes de experiencia", "XP orbs"],
        desc: ["Caja en cada orbe de experiencia.", "A box on every experience orb."],
    },
    ModuleInfo {
        key: "allEspCrystals",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Cristales del End", "End crystals"],
        desc: ["Caja en cada cristal del End.", "A box on every end crystal."],
    },
    ModuleInfo {
        key: "allEspTnt",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["TNT encendida", "Lit TNT"],
        desc: ["Caja en la TNT a punto de explotar.", "A box on TNT about to explode."],
    },
    ModuleInfo {
        key: "allEspBoats",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Botes", "Boats"],
        desc: ["Caja en cada bote.", "A box on every boat."],
    },
    ModuleInfo {
        key: "allEspMinecarts",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Vagonetas", "Minecarts"],
        desc: ["Caja en cada vagoneta.", "A box on every minecart."],
    },
    ModuleInfo {
        key: "noRender",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["NoRender", "NoRender"],
        desc: ["Deja de dibujar lo que elijas para ganar FPS o ver mejor, como el NoRender de GatoClient. Solo cambia lo que ves tú.", "Stops drawing what you choose to gain FPS or see better, like GatoClient's NoRender. Only changes what you see."],
    },
    ModuleInfo {
        key: "noRenderEntities",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Entidades", "Entities"],
        desc: ["Oculta jugadores, mobs, items y demás entidades.", "Hides players, mobs, items and other entities."],
    },
    ModuleInfo {
        key: "noRenderBlockEntities",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Bloques con entidad", "Block entities"],
        desc: ["Oculta cofres, carteles, cabezas, estandartes y bloques parecidos.", "Hides chests, signs, heads, banners and similar blocks."],
    },
    ModuleInfo {
        key: "noRenderParticles",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Partículas", "Particles"],
        desc: ["Oculta las partículas: explosiones, golpes, pociones y demás.", "Hides particles: explosions, hits, potions and the rest."],
    },
    ModuleInfo {
        key: "noRenderWeather",
        page: Page::Visuals,
        flags: flags::NONE,
        name: ["Clima", "Weather"],
        desc: ["Oculta la lluvia y la nieve.", "Hides rain and snow."],
    },
    ModuleInfo {
        key: "watermark",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Marca de agua", "Watermark"],
        desc: ["Muestra el nombre del cliente y datos de la partida.", "Shows the client name and game stats."],
    },
    ModuleInfo {
        key: "watermarkFps",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Mostrar FPS", "Show FPS"],
        desc: ["Agrega los FPS actuales a la marca de agua.", "Adds the current FPS to the watermark."],
    },
    ModuleInfo {
        key: "watermarkTps",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Mostrar TPS", "Show TPS"],
        desc: ["Agrega los ticks por segundo del mundo.", "Adds the world's ticks per second."],
    },
    ModuleInfo {
        key: "watermarkCoords",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Mostrar coordenadas", "Show coordinates"],
        desc: ["Agrega tu posición a la marca de agua.", "Adds your position to the watermark."],
    },
    ModuleInfo {
        key: "watermarkVersion",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Mostrar versión", "Show version"],
        desc: ["Agrega la versión y el número de build de Eclipse.", "Adds Eclipse's version and build number."],
    },
    ModuleInfo {
        key: "showPosition",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Panel de posición", "Position panel"],
        desc: ["Muestra tus coordenadas en un panel que puedes mover.", "Shows your coordinates in a panel you can move."],
    },
    ModuleInfo {
        key: "hudCoordsDecimals",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Coordenadas con decimales", "Coordinates with decimals"],
        desc: ["Muestra dos decimales en lugar de números enteros.", "Shows two decimals instead of whole numbers."],
    },
    ModuleInfo {
        key: "playerNear",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Contador de jugadores", "Player counter"],
        desc: ["Cuenta los jugadores y amigos que hay cerca.", "Counts nearby players and friends."],
    },
    ModuleInfo {
        key: "hudFpsGraph",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Gráfico de FPS", "FPS graph"],
        desc: ["Dibuja los FPS de los últimos segundos.", "Plots FPS over the last few seconds."],
    },
    ModuleInfo {
        key: "hudArrayList",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Lista de módulos activos", "Active module list"],
        desc: ["Muestra en pantalla los módulos encendidos.", "Shows the modules you have turned on."],
    },
    ModuleInfo {
        key: "targetHud",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["TargetHUD", "TargetHUD"],
        desc: ["Tarjeta con la vida, la distancia y los tótems del jugador que atacas o del más cercano.", "Card with the health, distance and totems of the player you attack or the nearest one."],
    },
    ModuleInfo {
        key: "targetHudCompare",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Comparar vida", "Compare health"],
        desc: ["Indica si vas ganando según tu vida y la del objetivo.", "Shows whether you're winning based on your health and the target's."],
    },
    ModuleInfo {
        key: "targetHudFollow",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Sobre el objetivo", "Above the target"],
        desc: ["La tarjeta sigue al jugador y se dibuja encima de su cabeza. Si no está en pantalla, vuelve a su lugar del HUD.", "The card follows the player and is drawn above their head. When they're off screen it goes back to its HUD spot."],
    },
    ModuleInfo {
        key: "targetHudTotems",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Tótems del objetivo", "Target totems"],
        desc: ["Indica si tiene un tótem en la segunda mano y cuántos usó.", "Shows whether they hold a totem in their offhand and how many they used."],
    },
    ModuleInfo {
        key: "itemCounter",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Contador de items", "Item counter"],
        desc: ["Muestra cuántos tótems, manzanas doradas, cristales, perlas y botellas de experiencia llevas.", "Shows how many totems, golden apples, crystals, pearls and experience bottles you carry."],
    },
    ModuleInfo {
        key: "itemCounterVertical",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["En columna", "Vertical"],
        desc: ["Pone los items uno debajo del otro.", "Stacks the items one below the other."],
    },
    ModuleInfo {
        key: "itemCounterHideZero",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Ocultar los que no tienes", "Hide empty"],
        desc: ["No muestra los items de los que no llevas ninguno.", "Hides the items you carry none of."],
    },
    ModuleInfo {
        key: "hudInfo",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Panel de información", "Info panel"],
        desc: ["Muestra hacia dónde miras y tu velocidad.", "Shows where you're facing and your speed."],
    },
    ModuleInfo {
        key: "hudInfoDirection",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Dirección", "Direction"],
        desc: ["Agrega el punto cardinal y el ángulo.", "Adds the cardinal direction and the angle."],
    },
    ModuleInfo {
        key: "hudInfoBps",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Velocidad", "Speed"],
        desc: ["Agrega los bloques por segundo.", "Adds blocks per second."],
    },
    ModuleInfo {
        key: "sessionHud",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Sesión", "Session"],
        desc: ["Cuenta el tiempo, las kills, las muertes, los tótems que hiciste usar y la distancia desde que entraste al mundo.", "Counts time, kills, deaths, totems you popped and distance since you joined the world."],
    },
    ModuleInfo {
        key: "customText",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Texto propio", "Custom text"],
        desc: ["Muestra un texto tuyo con el color de la paleta.", "Shows your own text with the palette color."],
    },
    ModuleInfo {
        key: "hudImage",
        page: Page::Hud,
        flags: flags::NONE,
        name: ["Imagen en el HUD", "HUD image"],
        desc: ["Muestra una imagen tuya (hud.png en la carpeta de Eclipse) en la pantalla.", "Shows your own image (hud.png in the Eclipse folder) on screen."],
    },
    ModuleInfo {
        key: "uiAnimations",
        page: Page::Appearance,
        flags: flags::NONE,
        name: ["Animaciones", "Animations"],
        desc: ["Activa las transiciones del menú, el fondo animado y el degradado.", "Enables menu transitions, the animated background and the gradient."],
    },
    ModuleInfo {
        key: "uiTooltips",
        page: Page::Appearance,
        flags: flags::NONE,
        name: ["Descripciones emergentes", "Tooltips"],
        desc: ["Muestra qué hace cada ajuste al dejar el cursor o el dedo encima.", "Shows what each setting does when you hover or hold over it."],
    },
    ModuleInfo {
        key: "uiBgImage",
        page: Page::Appearance,
        flags: flags::NONE,
        name: ["Imagen de fondo", "Background image"],
        desc: ["Usa tu propia imagen como fondo del menú.", "Uses your own image as the menu background."],
    },
    ModuleInfo {
        key: "notifEnabled",
        page: Page::Appearance,
        flags: flags::NONE,
        name: ["Notificaciones", "Notifications"],
        desc: ["Muestra avisos al usar keybinds, guardar o restablecer.", "Shows alerts for keybinds, saving and resets."],
    },
    ModuleInfo {
        key: "screenButtonsLocked",
        page: Page::Keybinds,
        flags: flags::NONE,
        name: ["Bloquear botones", "Lock buttons"],
        desc: ["Los botones en pantalla dejan de moverse al arrastrarlos.", "On-screen buttons stop moving when dragged."],
    },
    ModuleInfo {
        key: "unlockMarket",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Desbloquear el Marketplace", "Unlock Marketplace items"],
        desc: ["Habilita los objetos del Marketplace en el juego.", "Enables Marketplace items in the game."],
    },
    ModuleInfo {
        key: "safeGuard",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Anti-crash", "Anti-crash"],
        desc: ["Protege contra punteros nulos en el acceso a bloques (GetBlock). Solo guarda, no cambia nada mas.", "Guards null pointers in block access (GetBlock). Only guards, changes nothing else."],
    },
    ModuleInfo {
        key: "fastDrop",
        page: Page::Other,
        flags: flags::LIST,
        name: ["Soltar objetos rápido", "Fast item drop"],
        desc: ["Suelta pilas de objetos sin esperar.", "Drops item stacks without waiting."],
    },
    ModuleInfo {
        key: "noEmoteCooldown",
        page: Page::Other,
        flags: flags::LIST,
        name: ["Gestos sin espera", "No emote cooldown"],
        desc: ["Quita la espera entre gestos.", "Removes the cooldown between emotes."],
    },
    ModuleInfo {
        key: "chatModule",
        page: Page::Other,
        flags: flags::LIST,
        name: ["Chat", "Chat"],
        desc: ["Cambia los mensajes que mandas al chat, como el módulo Chat de GatoClient. No toca los comandos.", "Changes the chat messages you send, like GatoClient's Chat module. Commands are left alone."],
    },
    ModuleInfo {
        key: "chatGreenText",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Texto verde", "Green text"],
        desc: ["Agrega \"> \" al principio del mensaje.", "Adds \"> \" at the start of the message."],
    },
    ModuleInfo {
        key: "chatFancy",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Letras pequeñas", "Small caps"],
        desc: ["Escribe el mensaje con letras versalitas (ᴀʙᴄ) y números pequeños.", "Writes the message in small caps (ᴀʙᴄ) and small digits."],
    },
    ModuleInfo {
        key: "chatClientSuffix",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Nombre del cliente al final", "Client name suffix"],
        desc: ["Agrega \" | Eclipse\" (o tu nombre) al final del mensaje.", "Adds \" | Eclipse\" (or your own name) at the end of the message."],
    },
    ModuleInfo {
        key: "chatPrefixTag",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Etiqueta antes", "Tag before"],
        desc: ["Agrega letras al azar antes del mensaje.", "Adds random characters before the message."],
    },
    ModuleInfo {
        key: "chatPrefixUpper",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Mayúsculas (antes)", "Uppercase (before)"],
        desc: ["La etiqueta de antes usa mayúsculas.", "The tag before uses uppercase letters."],
    },
    ModuleInfo {
        key: "chatPrefixLower",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Minúsculas (antes)", "Lowercase (before)"],
        desc: ["La etiqueta de antes usa minúsculas.", "The tag before uses lowercase letters."],
    },
    ModuleInfo {
        key: "chatPrefixNums",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Números (antes)", "Numbers (before)"],
        desc: ["La etiqueta de antes usa números.", "The tag before uses numbers."],
    },
    ModuleInfo {
        key: "chatSuffixTag",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Etiqueta después", "Tag after"],
        desc: ["Agrega letras al azar después del mensaje.", "Adds random characters after the message."],
    },
    ModuleInfo {
        key: "chatSuffixUpper",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Mayúsculas (después)", "Uppercase (after)"],
        desc: ["La etiqueta de después usa mayúsculas.", "The tag after uses uppercase letters."],
    },
    ModuleInfo {
        key: "chatSuffixLower",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Minúsculas (después)", "Lowercase (after)"],
        desc: ["La etiqueta de después usa minúsculas.", "The tag after uses lowercase letters."],
    },
    ModuleInfo {
        key: "chatSuffixNums",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Números (después)", "Numbers (after)"],
        desc: ["La etiqueta de después usa números.", "The tag after uses numbers."],
    },
    ModuleInfo {
        key: "autoCrystal",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["AutoCrystal", "AutoCrystal"],
        desc: ["Coloca cristales sobre los bloques que más daño harán y rompe los cercanos, como el AutoCrystal de GatoClient.", "Places crystals on the blocks that would deal the most damage and breaks nearby ones, like GatoClient's AutoCrystal."],
    },
    ModuleInfo {
        key: "autoCrystalX",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["AutoCrystalX", "AutoCrystalX"],
        desc: ["La versión dinámica del cristal: estima el movimiento del objetivo, puede armar terreno de obsidiana y ajusta cada golpe.", "The dynamic version: estimates target movement, can build obsidian terrain and tunes every hit."],
    },
    ModuleInfo {
        key: "crystalPlacer",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["CrystalPlacer", "CrystalPlacer"],
        desc: ["Al tocar obsidiana con obsidiana en la mano deja listo el cristal de encima, como el CrystalPlacer de GatoClient.", "When you tap obsidian while holding obsidian it lines up the crystal on top, like GatoClient's CrystalPlacer."],
    },
    ModuleInfo {
        key: "crystalHelper",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["CrystalHelper", "CrystalHelper"],
        desc: ["Con un cristal en la mano, cualquier toque activa un rastreo corto que golpea el cristal más cercano.", "Holding a crystal, any tap starts a short scan that hits the closest crystal."],
    },
    ModuleInfo {
        key: "selfTrap",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["SelfTrap", "SelfTrap"],
        desc: ["Rodea tu posición con obsidiana (o netherite): elige la altura y el grosor de las paredes. Coloca rápido y solo cuando falta algún bloque, como el SelfTrap de GatoClient.", "Surrounds you with obsidian (or netherite): pick the walls' height and thickness. Places fast and only when a block is missing, like GatoClient's SelfTrap."],
    },
    ModuleInfo {
        key: "surround",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["Surround", "Surround"],
        desc: ["Rodea tus pies con obsidiana y pone el bloque de abajo, para que los cristales no te alcancen. Como el Surround de GatoClient.", "Surrounds your feet with obsidian and places the block below you so crystals can't reach you. Like GatoClient's Surround."],
    },
    ModuleInfo {
        key: "packetMine",
        page: Page::Building,
        flags: flags::LIST,
        name: ["PacketMine", "PacketMine"],
        desc: ["Termina de minar el bloque aunque sueltes el dedo: lleva su propio progreso con la mejor herramienta y manda el golpe final. Como el PacketMine de GatoClient.", "Finishes mining the block even if you let go: it tracks its own progress with the best tool and sends the final break. Like GatoClient's PacketMine."],
    },
    ModuleInfo {
        key: "autoTrap",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["AutoTrap", "AutoTrap"],
        desc: ["Encierra a los otros jugadores con obsidiana (o netherite): paredes, tapa y piso opcional. Como el SelfTrap pero con el rival, igual que el AutoTrap de GatoClient.", "Traps other players with obsidian (or netherite): walls, lid and an optional floor. Like SelfTrap but on the target, as GatoClient's AutoTrap."],
    },
    ModuleInfo {
        key: "autoAnchor",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["AutoAnchor", "AutoAnchor"],
        desc: ["Coloca respawn anchors junto al rival, los carga con glowstone y los detona cuando el daño vale la pena. No explotan en el Nether.", "Places respawn anchors next to the target, charges them with glowstone and detonates them when the damage is worth it. They don't explode in the Nether."],
    },
    ModuleInfo {
        key: "crystalAura",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["CrystalAura", "CrystalAura"],
        desc: ["CrystalSantagrifa renombrado: rompe y coloca cristales en el mismo tick.", "CrystalSantagrifa renamed: breaks and places crystals in the same tick."],
    },
    ModuleInfo {
        key: "pistonCrystal",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["PistonCrystal", "PistonCrystal"],
        desc: ["Coloca pistón, cristal y redstone alrededor del objetivo para empujarlo con la explosión. Port de PistonAura.", "Places a piston, crystal and redstone around the target to push it with the blast. Port of PistonAura."],
    },
    ModuleInfo {
        key: "anchorAura3",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["AnchorAura3", "AnchorAura3"],
        desc: ["Coloca, carga y explota anclas con Normal, Speed o ClaudeCodeMode, con pilar de soporte.", "Places, charges and detonates anchors with Normal, Speed or ClaudeCodeMode, with support pillar."],
    },
    ModuleInfo {
        key: "anchorHelper",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["AnchorHelper", "AnchorHelper"],
        desc: ["Carga y explota en bucle solo las anclas que colocaron AutoAnchor o AnchorAura3.", "Charges and detonates in a loop only the anchors placed by AutoAnchor or AnchorAura3."],
    },
    ModuleInfo {
        key: "autoBed",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["AutoBed", "AutoBed"],
        desc: ["Pone camas junto al rival y las hace explotar. Solo funciona en el Nether y el End; orienta la cama con el yaw.", "Places beds next to the target and makes them explode. Only works in the Nether and the End; orients the bed with the yaw."],
    },
    ModuleInfo {
        key: "autoCity",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["AutoCity", "AutoCity"],
        desc: ["Cuando el rival se encierra, rompe el bloque junto a él con el motor de PacketMine y remata con cristal, anchor o cama.", "When the target is holed up, breaks the block next to it with the PacketMine engine and finishes with a crystal, anchor or bed."],
    },
    ModuleInfo {
        key: "platform",
        page: Page::Building,
        flags: flags::LIST,
        name: ["Plataforma", "Platform"],
        desc: ["Pone el bloque que tienes en la mano debajo de ti y alrededor, como el Platform de GatoClient.", "Places the block in your hand under you and around you, like GatoClient's Platform."],
    },
    ModuleInfo {
        key: "antiCrystal",
        page: Page::Combat,
        flags: flags::NONE,
        name: ["AntiCrystal", "AntiCrystal"],
        desc: ["Mueve tu posición dentro del paquete de movimiento para desplazar el punto de contacto de los cristales enemigos.", "Moves your position inside the motion packet to shift where enemy crystals hit you."],
    },
    ModuleInfo {
        key: "crystalChams",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["CrystalChams", "CrystalChams"],
        desc: ["Cristales rellenos con la profundidad del mundo, con giro, balanceo y colores propios.", "Solid crystals rendered with world depth, with rotation, bobbing and your own colors."],
    },
    ModuleInfo {
        key: "chatFakeName",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Nombre falso", "Fake name"],
        desc: ["Manda tus mensajes con otro nombre de autor. El servidor puede ignorarlo.", "Sends your messages with another author name. The server may ignore it."],
    },
    ModuleInfo {
        key: "charms",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Charms", "Charms"],
        desc: ["Efectos de pelea: un fantasma cuando alguien usa un tótem, un efecto cuando muere y partículas al golpear.", "Combat effects: a ghost when someone pops a totem, an effect when they die and particles when you hit."],
    },
    ModuleInfo {
        key: "plus999Aura",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["+999 Aura", "+999 Aura"],
        desc: ["El Killaura +999 de GatoClient: 12 modos de rotación (5 con predicción propia), cambio de arma y tridente con lluvia o agua.", "GatoClient's +999 Killaura: 12 rotation modes (5 with their own prediction), weapon switch and trident in rain or water."],
    },
    ModuleInfo {
        key: "autoHotbar",
        page: Page::Combat,
        flags: flags::LIST,
        name: ["AutoHotbar", "AutoHotbar"],
        desc: ["Pone solos en la hotbar los items que elijas, cada uno en su slot, trayéndolos del inventario. Como el AutoHotbar de GatoClient.", "Puts the items you choose in the hotbar by itself, each in its slot, pulling them from the inventory. Like GatoClient's AutoHotbar."],
    },
    ModuleInfo {
        key: "nametags",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["Nametags", "Nametags"],
        desc: ["Nombres en un recuadro con los tótems usados, los amigos en degradado y la armadura arriba, como los NoveraNametags de GatoClient.", "Names in a box with the totems used, friends in a gradient and their armor above, like GatoClient's NoveraNametags."],
    },
    ModuleInfo {
        key: "viewModel",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["ViewModel", "ViewModel"],
        desc: ["Mueve, gira y cambia el tamaño del item o la mano que ves en pantalla, por separado para cada mano. Como el ViewModel de GatoClient.", "Moves, rotates and resizes the item or hand you see on screen, separately for each hand. Like GatoClient's ViewModel."],
    },
    ModuleInfo {
        key: "swingSpeed",
        page: Page::Visuals,
        flags: flags::LIST,
        name: ["SwingSpeed", "SwingSpeed"],
        desc: ["Cambia la velocidad de la animación de la mano al pegar o picar. Solo la ves tú.", "Changes how fast your hand animates when hitting or mining. Only you see it."],
    },
    ModuleInfo {
        key: "chatCustomBefore",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Frase antes", "Phrase before"],
        desc: ["Pone una frase o símbolo tuyo antes de cada mensaje.", "Puts your own phrase or symbol before every message."],
    },
    ModuleInfo {
        key: "chatCustomAfter",
        page: Page::Other,
        flags: flags::NONE,
        name: ["Frase después", "Phrase after"],
        desc: ["Pone una frase o símbolo tuyo después de cada mensaje.", "Puts your own phrase or symbol after every message."],
    },
];

// Indices MOD_* en el mismo orden que el registro de C++.
pub const MOD_alwaysSprinting: usize = 0;
pub const MOD_noSlowDown: usize = 1;
pub const MOD_offSlowdownTrigger: usize = 2;
pub const MOD_noJumpDelay: usize = 3;
pub const MOD_fastFall: usize = 4;
pub const MOD_step: usize = 5;
pub const MOD_ladderFly: usize = 6;
pub const MOD_noclip: usize = 7;
pub const MOD_creativeFly: usize = 8;
pub const MOD_forceCreativeFly: usize = 9;
pub const MOD_offWaterTrigger: usize = 10;
pub const MOD_strafe: usize = 11;
pub const MOD_offDrown: usize = 12;
pub const MOD_damageFly: usize = 13;
pub const MOD_gatoFly: usize = 14;
pub const MOD_bypassFly: usize = 15;
pub const MOD_flyLookControl: usize = 16;
pub const MOD_flyDynamic: usize = 17;
pub const MOD_flyAntiKick: usize = 18;
pub const MOD_fly2: usize = 19;
pub const MOD_killAura: usize = 20;
pub const MOD_gatoAuraX: usize = 21;
pub const MOD_gaxHurttime: usize = 22;
pub const MOD_gaxAttackMobs: usize = 23;
pub const MOD_gaxRandomizeHit: usize = 24;
pub const MOD_gaxTargetVisualize: usize = 25;
pub const MOD_gaxNoSwing: usize = 26;
pub const MOD_gaxMoveCamera: usize = 27;
pub const MOD_offhand: usize = 28;
pub const MOD_offhandSmart: usize = 29;
pub const MOD_offhandSurroundOnly: usize = 30;
pub const MOD_popCounter: usize = 31;
pub const MOD_popCountSelf: usize = 32;
pub const MOD_popCountFriends: usize = 33;
pub const MOD_popSendPop: usize = 34;
pub const MOD_popSendDeath: usize = 35;
pub const MOD_popRandomMessage: usize = 36;
pub const MOD_useGeyserCooldown: usize = 37;
pub const MOD_hitBox: usize = 38;
pub const MOD_swing: usize = 39;
pub const MOD_rotations: usize = 40;
pub const MOD_targetLock: usize = 41;
pub const MOD_hurtCheck: usize = 42;
pub const MOD_emulateNativeAttack: usize = 43;
pub const MOD_mobAura: usize = 44;
pub const MOD_killItems: usize = 45;
pub const MOD_antiFireball: usize = 46;
pub const MOD_autoClicker: usize = 47;
pub const MOD_antiKnockback: usize = 48;
pub const MOD_clickAutoMine: usize = 49;
pub const MOD_fastBridge: usize = 50;
pub const MOD_blockReach: usize = 51;
pub const MOD_antiBot: usize = 52;
pub const MOD_fakePlayer: usize = 53;
pub const MOD_fakePlayerGapples: usize = 54;
pub const MOD_fakePlayerMove: usize = 55;
pub const MOD_fakePlayerCombat: usize = 56;
pub const MOD_fakePlayerNoKnockback: usize = 57;
pub const MOD_fakePlayerInfinite: usize = 58;
pub const MOD_xrayDefault: usize = 59;
pub const MOD_xrayCaves: usize = 60;
pub const MOD_xrayCam: usize = 61;
pub const MOD_enableFov: usize = 62;
pub const MOD_customFov: usize = 63;
pub const MOD_fullBright: usize = 64;
pub const MOD_osmtBoost: usize = 65;
pub const MOD_look360: usize = 66;
pub const MOD_noHurtCam: usize = 67;
pub const MOD_noCamDist: usize = 68;
pub const MOD_noBoatRotation: usize = 69;
pub const MOD_noCamSleep: usize = 70;
pub const MOD_placeCam: usize = 71;
pub const MOD_antiInvis: usize = 72;
pub const MOD_derp: usize = 73;
pub const MOD_noBlur: usize = 74;
pub const MOD_antiBlind: usize = 75;
pub const MOD_showPaperdoll: usize = 76;
pub const MOD_noCaveVignette: usize = 77;
pub const MOD_deathPosition: usize = 78;
pub const MOD_esp: usize = 79;
pub const MOD_espBox: usize = 80;
pub const MOD_espLine: usize = 81;
pub const MOD_espDistance: usize = 82;
pub const MOD_espNametag: usize = 83;
pub const MOD_espHealth: usize = 84;
pub const MOD_espPlatform: usize = 85;
pub const MOD_espHealthBar: usize = 86;
pub const MOD_espHealthColor: usize = 87;
pub const MOD_espHealthGradient: usize = 88;
pub const MOD_espDistanceScale: usize = 89;
pub const MOD_espPaletteColor: usize = 90;
pub const MOD_tracerGradient: usize = 91;
pub const MOD_damageIndicators: usize = 92;
pub const MOD_espPops: usize = 93;
pub const MOD_pearlTracker: usize = 94;
pub const MOD_pearlPredict: usize = 95;
pub const MOD_pearlOwner: usize = 96;
pub const MOD_logSpot: usize = 97;
pub const MOD_logSpotNotify: usize = 98;
pub const MOD_waypoints: usize = 99;
pub const MOD_waypointDistance: usize = 100;
pub const MOD_chunkBorders: usize = 101;
pub const MOD_screenTint: usize = 102;
pub const MOD_holeEsp: usize = 103;
pub const MOD_holeEspFill: usize = 104;
pub const MOD_holeEspOutline: usize = 105;
pub const MOD_allEsp: usize = 106;
pub const MOD_allEspPlayers: usize = 107;
pub const MOD_allEspMobs: usize = 108;
pub const MOD_allEspItems: usize = 109;
pub const MOD_allEspXp: usize = 110;
pub const MOD_allEspCrystals: usize = 111;
pub const MOD_allEspTnt: usize = 112;
pub const MOD_allEspBoats: usize = 113;
pub const MOD_allEspMinecarts: usize = 114;
pub const MOD_noRender: usize = 115;
pub const MOD_noRenderEntities: usize = 116;
pub const MOD_noRenderBlockEntities: usize = 117;
pub const MOD_noRenderParticles: usize = 118;
pub const MOD_noRenderWeather: usize = 119;
pub const MOD_watermark: usize = 120;
pub const MOD_watermarkFps: usize = 121;
pub const MOD_watermarkTps: usize = 122;
pub const MOD_watermarkCoords: usize = 123;
pub const MOD_watermarkVersion: usize = 124;
pub const MOD_showPosition: usize = 125;
pub const MOD_hudCoordsDecimals: usize = 126;
pub const MOD_playerNear: usize = 127;
pub const MOD_hudFpsGraph: usize = 128;
pub const MOD_hudArrayList: usize = 129;
pub const MOD_targetHud: usize = 130;
pub const MOD_targetHudCompare: usize = 131;
pub const MOD_targetHudFollow: usize = 132;
pub const MOD_targetHudTotems: usize = 133;
pub const MOD_itemCounter: usize = 134;
pub const MOD_itemCounterVertical: usize = 135;
pub const MOD_itemCounterHideZero: usize = 136;
pub const MOD_hudInfo: usize = 137;
pub const MOD_hudInfoDirection: usize = 138;
pub const MOD_hudInfoBps: usize = 139;
pub const MOD_sessionHud: usize = 140;
pub const MOD_customText: usize = 141;
pub const MOD_hudImage: usize = 142;
pub const MOD_uiAnimations: usize = 143;
pub const MOD_uiTooltips: usize = 144;
pub const MOD_uiBgImage: usize = 145;
pub const MOD_notifEnabled: usize = 146;
pub const MOD_screenButtonsLocked: usize = 147;
pub const MOD_unlockMarket: usize = 148;
pub const MOD_safeGuard: usize = 149;
pub const MOD_fastDrop: usize = 150;
pub const MOD_noEmoteCooldown: usize = 151;
pub const MOD_chatModule: usize = 152;
pub const MOD_chatGreenText: usize = 153;
pub const MOD_chatFancy: usize = 154;
pub const MOD_chatClientSuffix: usize = 155;
pub const MOD_chatPrefixTag: usize = 156;
pub const MOD_chatPrefixUpper: usize = 157;
pub const MOD_chatPrefixLower: usize = 158;
pub const MOD_chatPrefixNums: usize = 159;
pub const MOD_chatSuffixTag: usize = 160;
pub const MOD_chatSuffixUpper: usize = 161;
pub const MOD_chatSuffixLower: usize = 162;
pub const MOD_chatSuffixNums: usize = 163;
pub const MOD_autoCrystal: usize = 164;
pub const MOD_autoCrystalX: usize = 165;
pub const MOD_crystalPlacer: usize = 166;
pub const MOD_crystalHelper: usize = 167;
pub const MOD_selfTrap: usize = 168;
pub const MOD_surround: usize = 169;
pub const MOD_packetMine: usize = 170;
pub const MOD_autoTrap: usize = 171;
pub const MOD_autoAnchor: usize = 172;
pub const MOD_crystalAura: usize = 173;
pub const MOD_pistonCrystal: usize = 174;
pub const MOD_anchorAura3: usize = 175;
pub const MOD_anchorHelper: usize = 176;
pub const MOD_autoBed: usize = 177;
pub const MOD_autoCity: usize = 178;
pub const MOD_platform: usize = 179;
pub const MOD_antiCrystal: usize = 180;
pub const MOD_crystalChams: usize = 181;
pub const MOD_chatFakeName: usize = 182;
pub const MOD_charms: usize = 183;
pub const MOD_plus999Aura: usize = 184;
pub const MOD_autoHotbar: usize = 185;
pub const MOD_nametags: usize = 186;
pub const MOD_viewModel: usize = 187;
pub const MOD_swingSpeed: usize = 188;
pub const MOD_chatCustomBefore: usize = 189;
pub const MOD_chatCustomAfter: usize = 190;

/// Valor por defecto de cada modulo (de variables.h). Mismo orden que MODULES.
pub static DEFAULTS: [bool; MOD_COUNT] = [
    false, // alwaysSprinting
    false, // noSlowDown
    false, // offSlowdownTrigger
    false, // noJumpDelay
    false, // fastFall
    false, // step
    false, // ladderFly
    false, // noclip
    false, // creativeFly
    false, // forceCreativeFly
    false, // offWaterTrigger
    false, // strafe
    false, // offDrown
    false, // damageFly
    false, // gatoFly
    false, // bypassFly
    false, // flyLookControl
    false, // flyDynamic
    true, // flyAntiKick
    false, // fly2
    false, // killAura
    false, // gatoAuraX
    false, // gaxHurttime
    false, // gaxAttackMobs
    false, // gaxRandomizeHit
    false, // gaxTargetVisualize
    false, // gaxNoSwing
    true, // gaxMoveCamera
    false, // offhand
    false, // offhandSmart
    false, // offhandSurroundOnly
    false, // popCounter
    false, // popCountSelf
    false, // popCountFriends
    false, // popSendPop
    false, // popSendDeath
    true, // popRandomMessage
    false, // useGeyserCooldown
    false, // hitBox
    true, // swing
    true, // rotations
    false, // targetLock
    true, // hurtCheck
    false, // emulateNativeAttack
    false, // mobAura
    false, // killItems
    false, // antiFireball
    false, // autoClicker
    false, // antiKnockback
    false, // clickAutoMine
    false, // fastBridge
    false, // blockReach
    true, // antiBot
    false, // fakePlayer
    true, // fakePlayerGapples
    true, // fakePlayerMove
    false, // fakePlayerCombat
    false, // fakePlayerNoKnockback
    false, // fakePlayerInfinite
    false, // xrayDefault
    false, // xrayCaves
    false, // xrayCam
    false, // enableFov
    false, // customFov
    false, // fullBright
    false, // osmtBoost
    false, // look360
    false, // noHurtCam
    false, // noCamDist
    false, // noBoatRotation
    false, // noCamSleep
    false, // placeCam
    false, // antiInvis
    false, // derp
    false, // noBlur
    false, // antiBlind
    false, // showPaperdoll
    false, // noCaveVignette
    false, // deathPosition
    false, // esp
    false, // espBox
    false, // espLine
    false, // espDistance
    false, // espNametag
    false, // espHealth
    false, // espPlatform
    true, // espHealthBar
    false, // espHealthColor
    true, // espHealthGradient
    false, // espDistanceScale
    true, // espPaletteColor
    false, // tracerGradient
    true, // damageIndicators
    true, // espPops
    false, // pearlTracker
    true, // pearlPredict
    true, // pearlOwner
    false, // logSpot
    true, // logSpotNotify
    false, // waypoints
    true, // waypointDistance
    false, // chunkBorders
    false, // screenTint
    false, // holeEsp
    true, // holeEspFill
    true, // holeEspOutline
    false, // allEsp
    false, // allEspPlayers
    false, // allEspMobs
    false, // allEspItems
    false, // allEspXp
    false, // allEspCrystals
    false, // allEspTnt
    false, // allEspBoats
    false, // allEspMinecarts
    false, // noRender
    false, // noRenderEntities
    false, // noRenderBlockEntities
    true, // noRenderParticles
    true, // noRenderWeather
    true, // watermark
    true, // watermarkFps
    true, // watermarkTps
    true, // watermarkCoords
    true, // watermarkVersion
    false, // showPosition
    false, // hudCoordsDecimals
    false, // playerNear
    false, // hudFpsGraph
    false, // hudArrayList
    false, // targetHud
    true, // targetHudCompare
    true, // targetHudFollow
    true, // targetHudTotems
    false, // itemCounter
    false, // itemCounterVertical
    true, // itemCounterHideZero
    false, // hudInfo
    true, // hudInfoDirection
    true, // hudInfoBps
    false, // sessionHud
    false, // customText
    false, // hudImage
    true, // uiAnimations
    true, // uiTooltips
    true, // uiBgImage
    true, // notifEnabled
    false, // screenButtonsLocked
    false, // unlockMarket
    false, // safeGuard
    false, // fastDrop
    false, // noEmoteCooldown
    false, // chatModule
    false, // chatGreenText
    false, // chatFancy
    true, // chatClientSuffix
    false, // chatPrefixTag
    true, // chatPrefixUpper
    true, // chatPrefixLower
    false, // chatPrefixNums
    true, // chatSuffixTag
    true, // chatSuffixUpper
    true, // chatSuffixLower
    true, // chatSuffixNums
    false, // autoCrystal
    false, // autoCrystalX
    false, // crystalPlacer
    false, // crystalHelper
    false, // selfTrap
    false, // surround
    false, // packetMine
    false, // autoTrap
    false, // autoAnchor
    false, // crystalAura
    false, // pistonCrystal
    false, // anchorAura3
    false, // anchorHelper
    false, // autoBed
    false, // autoCity
    false, // platform
    false, // antiCrystal
    false, // crystalChams
    false, // chatFakeName
    false, // charms
    false, // plus999Aura
    false, // autoHotbar
    false, // nametags
    false, // viewModel
    false, // swingSpeed
    false, // chatCustomBefore
    false, // chatCustomAfter
];

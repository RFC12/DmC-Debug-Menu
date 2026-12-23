/* Todo lo que ofrece el menu. Cada orden es una funcion que el propio juego trae (DVExecFunctions, NTExecFunctions, CheatManager). */
enum { ACC, SINO, VAL, CONF }; enum { GUARDA = 1, SINPEON = 2 };
enum { E_NO, E_DIOS, E_GOLPE, E_CUAD, E_DT, E_OVER, E_QUIETOS, E_HUD, E_CAMC, E_IMPACTO, E_PAZ, E_MAX };
typedef struct { const wchar_t *n[2], *d[2]; const char *on, *off; int tipo, marca, est; const wchar_t *const *lista; int nl, val; } Op;
#define T2(a, b) { L##a, L##b }
static const wchar_t *VEL[] = { L"0.1x", L"0.25x", L"0.5x", L"0.75x", L"1x", L"1.5x", L"2x", L"3x" }, *FOVS[] = { L"Auto", L"60", L"70", L"80", L"90", L"100", L"110" };
static const wchar_t *ENE[] = { L"WarriorDroneWeak", L"WarriorDrone", L"WarriorDroneHeavy", L"StingerDrone", L"GrenadeDrone", L"ShieldDrone", L"RedShieldDrone", L"BlueShieldDrone", L"ChainsawDrone", L"TankDrone", L"BuzzsawTank", L"FlyingDrone", L"Summoner", L"BabyRage", L"rage", L"AngelRage", L"DemonRage", L"DreamRunner" };
/* Nombres que usa el propio juego */
static const wchar_t *ENV[2][18] = { { L"Lesser Stygian", L"Stygian", L"Elite Stygian", L"Pathos", L"Bathos", L"Death Knight", L"Hell Knight", L"Frost Knight", L"Ravager", L"Tyrant", L"Butcher", L"Harpy", L"Witch", L"Rage Spawn", L"Rage", L"Ghost Rage", L"Blood Rage", L"Dreamrunner" },
  { L"Estigio inferior", L"Estigio", L"Estigio de élite", L"Pathos", L"Bathos", L"Caballero de la muerte", L"Caballero del infierno", L"Caballero de hielo", L"Saqueador", L"Tirano", L"Descuartizador", L"Arpía", L"Bruja", L"Cría de furia", L"Furia", L"Furia fantasmal", L"Furia sangrienta", L"Cazasueños" } };
static const wchar_t *MIS[] = { L"Ch1_Main", L"Ch2_main", L"Ch4_Main", L"Ch5_Main", L"CH6_Main", L"CH7_Main", L"Ch8_Main", L"Ch9a_Main", L"Ch9b_Main", L"Ch10_Main", L"Ch11_Main", L"Ch12_Main", L"Ch13_Main", L"Ch14_Main", L"CH15_main", L"CH16_main", L"CH17_main", L"CH18_main", L"CH19_main", L"Ch20_Main" };
static const wchar_t *N20[] = { L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9", L"10", L"11", L"12", L"13", L"14", L"15", L"16", L"17", L"18", L"19", L"20" };
static const wchar_t *CANT[] = { L"100", L"1000", L"5000", L"20000" }, *IDI[] = { L"Auto", L"English", L"Español" }, *BOT[] = { L"Auto", L"Xbox", L"PlayStation" };
static Op DANTE[] = {
  { T2("Invulnerable", "Invulnerable"), T2("Dante takes no damage.", "Dante no recibe daño."), "God", "God", SINO, 0, E_DIOS },
  { T2("One-hit kills", "Muerte de un golpe"), T2("Every hit kills.", "Cada golpe mata."), "OneHitKills", "OneHitKills", SINO, 0, E_GOLPE },
  { T2("Quadruple damage", "Daño cuádruple"), T2("Your hits deal four times the damage.", "Tus golpes hacen cuatro veces más daño."), "QuadDamage", "QuadDamage", SINO, 0, E_CUAD },
  { T2("Infinite Devil Trigger", "Devil Trigger infinito"), T2("The Devil Trigger bar never runs out.", "La barra de Devil Trigger no se gasta."), "SetInfiniteTriggerPoints", "SetInfiniteTriggerPoints", SINO, 0, E_DT },
  { T2("Infinite Overdrive", "Overdrive infinito"), T2("Rebellion stays charged.", "Rebellion se mantiene cargada."), "InfiniteOverdrive", "InfiniteOverdrive", SINO, 0, E_OVER },
  { T2("Fill Devil Trigger", "Llenar Devil Trigger"), T2("Fills the bar once.", "Llena la barra una vez."), "SetMaxTriggerPoints", 0, ACC },
  { T2("Charge Overdrive", "Cargar Overdrive"), T2("Charges Rebellion once.", "Carga Rebellion una vez."), "OVERDRIVE", 0, ACC } };
static Op TIEMPO[] = {
  { T2("Game speed", "Velocidad del juego"), T2("From slow motion to triple speed.", "Desde cámara lenta hasta el triple."), "Slomo", 0, VAL, 0, 0, VEL, 8, 4 },
  { T2("Freeze everyone else", "Congelar a los demás"), T2("Only Dante moves.", "Solo se mueve Dante."), "PlayersOnly", "PlayersOnly", SINO, 0, E_QUIETOS },
  { T2("Hide the HUD", "Ocultar el HUD"), T2("Clean screen for captures.", "Pantalla limpia para capturas."), "DisableHUD", "EnableHUD", SINO, 0, E_HUD },
  { T2("Field of view", "Campo de visión"), T2("How much you see around Dante.", "Cuánto se ve alrededor de Dante."), "FOV", 0, VAL, 0, 0, FOVS, 7, 0 },
  { T2("No combat cameras", "Sin cámaras de combate"), T2("The camera stops cutting away on finishers.", "La cámara ya no salta en los remates."), "ToggleCombatCameras", "ToggleCombatCameras", SINO, 0, E_CAMC },
  { T2("No hit pause", "Sin pausa al golpear"), T2("Removes the short freeze on every hit.", "Quita el breve parón de cada golpe."), "ToggleHitStops", "ToggleHitStops", SINO, 0, E_IMPACTO } };
static Op ENEMIGOS[] = {
  { T2("Enemy", "Enemigo"), T2("Choose which one to bring in.", "Elige cuál quieres traer."), 0, 0, VAL, 0, 0, ENE, 18, 1 },
  { T2("Spawn it", "Hacerlo aparecer"), T2("Aim the camera at the floor. Needs a mission.", "Apunta la cámara al suelo. Hace falta una misión."), "@aparece", 0, ACC },
  { T2("Kill all enemies", "Matar a todos"), T2("Clears the fight.", "Limpia el combate."), "NTKillAll", 0, ACC },
  { T2("Enemies don't attack", "Los enemigos no atacan"), T2("They move but never strike.", "Se mueven, pero no golpean."), "Peace", "War", SINO, 0, E_PAZ } };
static Op ARMAS[] = {
  { T2("Unlock everything", "Desbloquear todo"), T2("All weapons, moves and upgrades.", "Todas las armas, movimientos y mejoras."), "UnlockAllUpgrades", 0, ACC, GUARDA },
  { T2("Arbiter", "Arbiter"), T2("Demon axe.", "Hacha demoniaca."), "UnlockAxe", 0, ACC, GUARDA }, { T2("Eryx", "Eryx"), T2("Demon gauntlets.", "Guantes demoniacos."), "UnlockGauntlets", 0, ACC, GUARDA },
  { T2("Osiris", "Osiris"), T2("Angel scythe.", "Guadaña angelical."), "UnlockScythe", 0, ACC, GUARDA }, { T2("Aquila", "Aquila"), T2("Angel glaives.", "Discos angelicales."), "UnlockYashichi", 0, ACC, GUARDA },
  { T2("Ebony & Ivory", "Ebony & Ivory"), T2("Pistols.", "Pistolas."), "UnlockEbonyIvory", 0, ACC, GUARDA }, { T2("Revenant", "Revenant"), T2("Shotgun.", "Escopeta."), "UnlockShotgun", 0, ACC, GUARDA },
  { T2("Kablooey", "Kablooey"), T2("Explosive darts.", "Dardos explosivos."), "UnlockDetonatorGun", 0, ACC, GUARDA }, { T2("Devil Trigger", "Devil Trigger"), T2("Unlocks the transformation.", "Desbloquea la transformación."), "UnlockDevilTrigger", 0, ACC, GUARDA } };
static Op ORBES[] = {
  { T2("Amount", "Cantidad"), T2("For red and white orbs.", "Para orbes rojos y blancos."), 0, 0, VAL, 0, 0, CANT, 4, 1 },
  { T2("Give red orbs", "Dar orbes rojos"), T2("Money for the shop.", "Dinero para la tienda."), "@GiveRedOrbs", 0, ACC, GUARDA }, { T2("Give white orbs", "Dar orbes blancos"), T2("Experience for upgrades.", "Experiencia para mejoras."), "@GiveWhiteOrbs", 0, ACC, GUARDA },
  { T2("Upgrade point", "Punto de mejora"), T2("One point to spend.", "Un punto para gastar."), "AwardUpgradePoint", 0, ACC, GUARDA }, { T2("Gold orb", "Orbe dorado"), T2("Revives Dante once.", "Revive a Dante una vez."), "GiveGoldOrbs 1", 0, ACC, GUARDA },
  { T2("More health", "Más vida máxima"), T2("Raises the health bar one step.", "Alarga la barra de vida un paso."), "GiveHealthUpgrade", 0, ACC, GUARDA }, { T2("More Devil Trigger", "Más Devil Trigger máximo"), T2("Raises the Devil Trigger bar one step.", "Alarga la barra de Devil Trigger un paso."), "GiveDevilTriggerUpgrade", 0, ACC, GUARDA } };
static Op VIAJAR[] = {
  { T2("Training room", "Sala de entrenamiento"), T2("Practice against the dummy.", "Practica contra el muñeco."), "LocalTravel Dojo_Standalone", 0, ACC, SINPEON },
  { T2("Mission", "Misión"), T2("Choose where to go.", "Elige a dónde ir."), 0, 0, VAL, 0, 0, N20, 20, 0 }, { T2("Go to the mission", "Ir a la misión"), T2("Starts it from the beginning.", "La empieza desde el principio."), "@mision", 0, ACC, GUARDA | SINPEON },
  { T2("Main menu", "Menú principal"), T2("Leaves the current mission.", "Sale de la misión actual."), "LocalTravel MainMenu_Startup", 0, ACC, SINPEON } };
static Op AJUSTES[] = {
  { T2("Language", "Idioma"), T2("Language of this menu.", "Idioma de este menú."), 0, 0, CONF, 0, 0, IDI, 3, 0 }, { T2("Buttons", "Botones"), T2("Auto follows the controller you connect.", "Auto sigue al mando que conectes."), 0, 0, CONF, 0, 0, BOT, 3, 0 } };
typedef struct { const wchar_t *n[2]; Op *o; int k; } Cat;
#define C_(a, b, x) { T2(a, b), x, sizeof x / sizeof *x }
static Cat CATS[] = { C_("Dante", "Dante", DANTE), C_("Time", "Tiempo", TIEMPO), C_("Enemies", "Enemigos", ENEMIGOS), C_("Arsenal", "Arsenal", ARMAS), C_("Orbs", "Orbes", ORBES), C_("Travel", "Viajar", VIAJAR), C_("Settings", "Ajustes", AJUSTES) };
#define NC ((int)(sizeof CATS / sizeof *CATS))

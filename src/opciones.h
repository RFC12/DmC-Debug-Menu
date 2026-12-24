/* Todo lo que ofrece el menu. Cada orden es una funcion que el propio juego trae (DVExecFunctions, NTExecFunctions, CheatManager). */
enum { ACC, SINO, VAL, CONF }; enum { GUARDA = 1, SINPEON = 2 };
enum { E_NO, E_DIOS, E_GOLPE, E_CUAD, E_DT, E_OVER, E_QUIETOS, E_HUD, E_CAMC, E_IMPACTO, E_PAZ, E_ESC, E_INTRO, E_LIOS, E_MAX };
typedef struct { const wchar_t *const *n, *const *d; const char *on, *off; int tipo, marca, est; const wchar_t *const *lista; int nl, val; } Op;
#include "textos.h"
#include "textos2.h"
static const wchar_t *VEL[] = { L"0.1x", L"0.25x", L"0.5x", L"0.75x", L"1x", L"1.5x", L"2x", L"3x" }, *FOVS[] = { L"Auto", L"60", L"70", L"80", L"90", L"100", L"110" };
static const wchar_t *MIS[] = { L"Ch1_Main", L"Ch2_main", L"Ch4_Main", L"Ch5_Main", L"CH6_Main", L"CH7_Main", L"Ch8_Main", L"Ch9a_Main", L"Ch9b_Main", L"Ch10_Main", L"Ch11_Main", L"Ch12_Main", L"Ch13_Main", L"Ch14_Main", L"CH15_main", L"CH16_main", L"CH17_main", L"CH18_main", L"CH19_main", L"Ch20_Main" };
static const wchar_t *N20[] = { L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9", L"10", L"11", L"12", L"13", L"14", L"15", L"16", L"17", L"18", L"19", L"20" };
static const wchar_t *CANT[] = { L"100", L"1000", L"5000", L"20000" }, *BOT[] = { L"Auto", L"Xbox", L"PlayStation" };
static Op DANTE[] = {
  { N_GOD, D_GOD, "God", "God", SINO, 0, E_DIOS },
  { N_ONE, D_ONE, "OneHitKills", "OneHitKills", SINO, 0, E_GOLPE },
  { N_QUAD, D_QUAD, "QuadDamage", "QuadDamage", SINO, 0, E_CUAD },
  { N_DT, D_DT, "SetInfiniteTriggerPoints", "SetInfiniteTriggerPoints", SINO, 0, E_DT },
  { N_OD, D_OD, "InfiniteOverdrive", "InfiniteOverdrive", SINO, 0, E_OVER },
  { N_FDT, D_FDT, "SetMaxTriggerPoints", 0, ACC },
  { N_COD, D_COD, "OVERDRIVE", 0, ACC } };
static Op GENTE[] = {
  { N_CHAR, D_CHAR, 0, 0, VAL, 0, 0, NULL, 33, 0 }, { N_BE, D_BE, "@soy", 0, ACC }, { N_DEF, D_DEF, "@normal", 0, ACC } };
static Op ALIADOS[] = {
  { N_ALLY, D_ALLY, 0, 0, VAL, 0, 0, NULL, 22, 0 }, { N_NUM, D_NUM, 0, 0, VAL, 0, 0, N20, 4, 0 },
  { N_CALL, D_CALL, "@ayuda", 0, ACC }, { N_BYE, D_BYE, "@adios", 0, ACC } };
static Op ESCENAS[] = {
  { N_SKIP, D_SKIP, "@salta", 0, ACC, SINPEON }, { N_AUTO, D_AUTO, 0, 0, SINO, SINPEON, E_ESC }, { N_INTRO, D_INTRO, 0, 0, SINO, SINPEON, E_INTRO } };
static Op TIEMPO[] = {
  { N_SPEED, D_SPEED, "Slomo", 0, VAL, 0, 0, VEL, 8, 4 },
  { N_FREEZE, D_FREEZE, "PlayersOnly", "PlayersOnly", SINO, 0, E_QUIETOS },
  { N_HUD, D_HUD, "DisableHUD", "EnableHUD", SINO, 0, E_HUD },
  { N_FOV, D_FOV, "FOV", 0, VAL, 0, 0, FOVS, 7, 0 },
  { N_CAM, D_CAM, "ToggleCombatCameras", "ToggleCombatCameras", SINO, 0, E_CAMC },
  { N_HIT, D_HIT, "ToggleHitStops", "ToggleHitStops", SINO, 0, E_IMPACTO } };
static Op ENEMIGOS[] = {
  { N_ENEMY, D_ENEMY, 0, 0, VAL, 0, 0, NULL, 20, 1 },
  { N_DIR, D_DIR, 0, 0, VAL, 0, 0, NULL, 5, 0 },
  { N_NUM, D_NUM, 0, 0, VAL, 0, 0, N20, 8, 0 },
  { N_SPAWN, D_SPAWN2, "@aparece", 0, ACC },
  { N_ROOM, D_ROOM, "@sala", 0, ACC },
  { N_KILL, D_KILL, "NTKillAll", 0, ACC },
  { N_PEACE, D_PEACE, "Peace", "War", SINO, 0, E_PAZ },
  { N_LIOS, D_LIOS, 0, 0, SINO, 0, E_LIOS } };
static Op ARMAS[] = {
  { N_ALL, D_ALL, "UnlockAllUpgrades", 0, ACC, GUARDA },
  { N_AXE, D_AXE, "UnlockAxe", 0, ACC, GUARDA }, { N_ERYX, D_ERYX, "UnlockGauntlets", 0, ACC, GUARDA },
  { N_OSIRIS, D_OSIRIS, "UnlockScythe", 0, ACC, GUARDA }, { N_AQUILA, D_AQUILA, "UnlockYashichi", 0, ACC, GUARDA },
  { N_EI, D_EI, "UnlockEbonyIvory", 0, ACC, GUARDA }, { N_REV, D_REV, "UnlockShotgun", 0, ACC, GUARDA },
  { N_KAB, D_KAB, "UnlockDetonatorGun", 0, ACC, GUARDA }, { N_UDT, D_UDT, "UnlockDevilTrigger", 0, ACC, GUARDA } };
static Op ORBES[] = {
  { N_AMOUNT, D_AMOUNT, 0, 0, VAL, 0, 0, CANT, 4, 1 },
  { N_RED, D_RED, "@GiveRedOrbs", 0, ACC, GUARDA }, { N_WHITE, D_WHITE, "@GiveWhiteOrbs", 0, ACC, GUARDA },
  { N_POINT, D_POINT, "AwardUpgradePoint", 0, ACC, GUARDA }, { N_GOLD, D_GOLD, "GiveGoldOrbs 1", 0, ACC, GUARDA },
  { N_HEALTH, D_HEALTH, "GiveHealthUpgrade", 0, ACC, GUARDA }, { N_MDT, D_MDT, "GiveDevilTriggerUpgrade", 0, ACC, GUARDA } };
static Op VIAJAR[] = {
  { N_DOJO, D_DOJO, "LocalTravel Dojo_Standalone", 0, ACC, SINPEON },
  { N_MISSION, D_MISSION, 0, 0, VAL, 0, 0, N20, 20, 0 }, { N_GO, D_GO, "@mision", 0, ACC, GUARDA | SINPEON },
  { N_MAIN, D_MAIN, "LocalTravel MainMenu_Startup", 0, ACC, SINPEON } };
static Op AJUSTES[] = {
  { N_LANG, D_LANG, 0, 0, CONF, 0, 0, NULL, NI + 1, 0 }, { N_BUT, D_BUT, 0, 0, CONF, 0, 0, BOT, 3, 0 } };
typedef struct { const wchar_t *const *n; Op *o; int k; } Cat;
#define C_(a, x) { a, x, sizeof x / sizeof *x }
static Cat CATS[] = { C_(C_DANTE, DANTE), C_(C_CHARS, GENTE), C_(C_ALLIES, ALIADOS), C_(C_TIME, TIEMPO), C_(C_ENEMIES, ENEMIGOS), C_(C_ARSENAL, ARMAS), C_(C_ORBS, ORBES), C_(C_TRAVEL, VIAJAR), C_(C_SCENES, ESCENAS), C_(C_SETTINGS, AJUSTES) };
#define NC ((int)(sizeof CATS / sizeof *CATS))

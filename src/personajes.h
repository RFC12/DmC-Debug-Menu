/* Being somebody else, and bringing enemies in.
   Three ways, all with what the player's own copy of the game has on disk:
   - characters made to be played (Dante, Vergil): the game's own SpawnPawn, the one it uses when a mission starts
   - looks: that same call with somebody else's body on, for whoever has no combat of their own
   - monsters: a real enemy, with its walk and its attacks, that listens to the player's stick and buttons instead of its own head */
enum { K_JUEGA, K_LOOK, K_MALLA, K_BICHO }; enum { F_NADA, F_TPL, F_MESH, F_TEX };
typedef struct { int k, base; const char *paq, *obj, *apaq, *arte; } Per;
static const Per PER[] = {
  { K_JUEGA, 0, "Dante_Archetypes_SF", "DanteCharacterTemplate", "ConceptArt_Dante_024_SF", "ConceptTex_Dante_024" },
  { K_MALLA, 0, "CH_dante_ingame_whiteHair_SF", "sk_dante_whiteHair_ingame", "ConceptArt_Dante_019_SF", "ConceptTex_Dante_019" },
  { K_MALLA, 0, "CH_dante_orginal_DLC_SF", "sk_dante_original_DLC", "DLC_Images_Pack1_SF", "Costume_Pack1_DanteOriginal" },
  { K_MALLA, 0, "CH_dante_dark_DLC_SF", "sk_DLC_darkDante_ingame", "DLC_Images_Pack1_SF", "Costume_Pack1_DanteDark" },
  { K_MALLA, 0, "CH_dante_ninja_DLC_SF", "sk_DLC_ninjaDante_ingame", "DLC_Images_Pack1_SF", "Costume_Pack1_DanteNinja" },
  { K_MALLA, 0, "DLC1_Ch3_Subway", "sk_danteHollow_ingame", "ConceptArt_Dante_021_SF", "ConceptTex_Dante_021" },
  { K_JUEGA, 6, "Vergil_Archetypes_SF", "VergilPlayerCharacterTemplate", "ConceptArt_CH20_004_SF", "ConceptTex_CH20_004" },
  { K_MALLA, 6, "CH_vergil_evil_ingame_SF", "sk_vergil_evil_ingame", "VergilExtraImages_SF", "vergilDLC_evil" },
  { K_MALLA, 6, "Vergil_Archetypes_SF", "sk_vergil_weak_ingame", "VergilExtraImages_SF", "vergilDLC_weak" },
  { K_LOOK, 6, "CH6_DomeWarehouse_DL", "KatCharacterTemplate", "ConceptArt_Kat_001_SF", "ConceptTex_Kat_001" },
  { K_LOOK, 6, "Ch12_Main", "Kat_hoodDown_CharacterTemplate", "ConceptArt_Kat_003_SF", "ConceptTex_Kat_003" },
  { K_LOOK, 6, "Ch9b_09_StatueB", "PhineasCharacterTemplate", "ConceptArt_CH9_002_SF", "ConceptTex_CH9_002" },
  { K_MALLA, 6, "Ch10_TowerCollapse_CS", "sk_mundus_human_ingame", "ConceptArt_CH19_009_SF", "ConceptTex_CH19_009" },
#define NJ 13
  { K_BICHO, 0, "SpawnLevel_WarriorWeak", "WD_Weak_CharacterTemplate", "ConceptArt_WeakDrone_001_SF", "ConceptTex_WeakDrone_001" },
  { K_BICHO, 0, "SpawnLevel_Warrior", "WD_Normal_CharacterTemplate", "ConceptArt_WarriorDrone_002_SF", "ConceptTex_WarriorDrone_002" },
  { K_BICHO, 0, "SpawnLevel_WarriorHeavy", "WD_Hard_CharacterTemplate", "ConceptArt_HeavyDrone_001_SF", "ConceptTex_HeavyDrone_001" },
  { K_BICHO, 0, "SpawnLevel_Stinger", "StingerDroneCharacterTemplate", "ConceptArt_StingerDrone_001_SF", "ConceptTex_StingerDrone_001" },
  { K_BICHO, 0, "SpawnLevel_Grenade", "StingerGrenadeCharacterTemplate", "ConceptArt_GStinger_001_SF", "ConceptTex_GStinger_001" },
  { K_BICHO, 0, "SpawnLevel_Armoured", "ArmouredDroneCharacterTemplate", "ConceptArt_WarriorDrone_009_SF", "ConceptTex_WarriorDrone_009" },
  { K_BICHO, 0, "SpawnLevel_ArmouredRed", "Red_ArmouredDroneCharacterTemplate", "ConceptArt_DShieldDrone_001_SF", "ConceptTex_DShieldDrone_001" },
  { K_BICHO, 0, "SpawnLevel_ArmouredBlue", "Blue_ArmouredDroneCharacterTemplate", "ConceptArt_WarriorDrone_016_SF", "ConceptTex_WarriorDrone_016" },
  { K_BICHO, 0, "SpawnLevel_Chainsaw", "ChainsawDroneCharacterTemplate", "ConceptArt_CDrone_001_SF", "ConceptTex_CDrone_001" },
  { K_BICHO, 0, "SpawnLevel_Tank", "TankDroneCharacterTemplate", "ConceptArt_TankDrone_001_SF", "ConceptTex_TankDrone_001" },
  { K_BICHO, 0, "SpawnLevel_Buzzsaw", "TankBuzzsawCharacterTemplate", "ConceptArt_Buzzsaw_001_SF", "ConceptTex_Buzzsaw_001" },
  { K_BICHO, 0, "SpawnLevel_Flying", "FlyingDroneCharacterTemplate", "ConceptArt_FDrone_001_SF", "ConceptTex_FDrone_001" },
  { K_BICHO, 0, "SpawnLevel_Summoner", "Summoner_CharacterTemplate", "ConceptArt_Summoner_001_SF", "ConceptTex_Summoner_001" },
  { K_BICHO, 0, "SpawnLevel_BabyRage", "BabyRageCharacterTemplate", "ConceptArt_Rage_003_SF", "ConceptTex_Rage_003" },
  { K_BICHO, 0, "SpawnLevel_Rage", "RageCharacterTemplate_Normal", "ConceptArt_Rage_001_SF", "ConceptTex_Rage_001" },
  { K_BICHO, 0, "SpawnLevel_AngelRage", "RageCharacterTemplate_Angel", "ConceptArt_Rage_002_SF", "ConceptTex_Rage_002" },
  { K_BICHO, 0, "SpawnLevel_DemonRage", "RageCharacterTemplate_Demon", "ConceptArt_Rage_007_SF", "ConceptTex_Rage_007" },
  { K_BICHO, 0, "SpawnLevel_Dreamrunner", "DreamRunner_CharacterTemplate", "ConceptArt_Dreamrunner_001_SF", "ConceptTex_Dreamrunner_001" },
  { K_BICHO, 0, "Ch1_HunterFight", "HunterNPCCharacterTemplate", "ConceptArt_CH1_009_SF", "ConceptTex_CH1_009" },
  { K_BICHO, 0, "Ch20_VergilFight", "VergilBoss_CharacterTemplate", "ConceptArt_CH20_002_SF", "ConceptTex_CH20_002" },
  { K_BICHO, 0, "SpawnLevel_Wisp", "WispCharacter", "ConceptArt_Unknown_SF", "ConceptTex_Unknown" } };
#define NPER ((int)(sizeof PER / sizeof *PER))
#define PI_ 3.14159265358979

/* ---- The game's own functions, called by name ---- */
#define SLOT_EVENT 0x110 /* UObject::ProcessEvent */
typedef struct { float x, y, z; } V3; typedef struct { int p, y, r; } Rot;
static int vivo(BYTE *o) { int k; if (!ok(o, 0x40)) return 0; k = *(int *)(o + OBJ_INDEX); return k >= 0 && k < Objs->n && Objs->d[k] == o; }
static BYTE *miembro(const char *cl, const char *n, const char *tipo) { int i; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i], *u; if (!o || !clase(o) || strcmp(nombre(o), n)) continue; u = *(BYTE **)(o + OBJ_OUTER); if (!u || strcmp(nombre(u), cl) || !strstr(nombre(clase(o)), tipo)) continue; return o; } return NULL; }
/* Native classes and their members never move, so each one is looked for only once */
static BYTE *funcion(const char *cl, const char *n) { static struct { const char *c, *n; BYTE *f; } C[40]; static int k; int i; for (i = 0; i < k; i++) if (C[i].c == cl && C[i].n == n) return C[i].f; { BYTE *f = miembro(cl, n, "Function"); if (!f) say("  missing function %s.%s", cl, n); if (k < 40 && f) { C[k].c = cl; C[k].n = n; C[k++].f = f; } return f; } }
static int desvio(const char *cl, const char *n) { static struct { const char *c, *n; int d; } C[90]; static int k; int i; for (i = 0; i < k; i++) if (C[i].c == cl && C[i].n == n) return C[i].d; { BYTE *p = miembro(cl, n, "Property"); int d = p ? *(int *)(p + 0x64) : -1; if (!p) say("  missing property %s.%s", cl, n); if (k < 90 && p) { C[k].c = cl; C[k].n = n; C[k++].d = d; } return d; } }
static int llama(BYTE *o, BYTE *f, void *a) { if (!o || !f) return 0; ((void (__attribute__((thiscall)) *)(BYTE *, BYTE *, void *, void *))(*(DWORD **)o)[SLOT_EVENT / 4])(o, f, a, NULL); return 1; }
static BYTE *campoP(BYTE *o, const char *cl, const char *n) { int d = desvio(cl, n); BYTE *r; if (!o || d < 0) return NULL; r = *(BYTE **)(o + d); return r && vivo(r) ? r : NULL; }
static BYTE *miPeon(void) { return campoP(control(), "NTPlayerController", "m_NTPawn"); }
static BYTE *juego(void) { return campoP(campoP(control(), "Actor", "WorldInfo"), "WorldInfo", "Game"); }
static V3 lugar(BYTE *p) { return *(V3 *)(p + desvio("Actor", "Location")); } static Rot giro(BYTE *p) { return *(Rot *)(p + desvio("Actor", "Rotation")); }
static float vida(BYTE *p) { return *(float *)(p + desvio("NTPawn", "m_Health")); }
static int enNivel(BYTE *o) { BYTE *u = *(BYTE **)(o + OBJ_OUTER); return u && !strcmp(nombre(u), "PersistentLevel"); }
static BYTE *inicio(void) { int i; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; if (o && clase(o) && strstr(nombre(clase(o)), "PlayerStart") && enNivel(o) && strncmp(nombre(o), "Default__", 9)) return o; } return NULL; }
static void ponEn(BYTE *p, V3 v, const Rot *r) { if (r) { struct { V3 v; Rot r; int ex; float tol; DWORD x[8]; } s; memset(&s, 0, sizeof s); s.v = v; s.r = *r; s.ex = 1; s.tol = 200; llama(p, funcion("NTPawn", "NTSetPosition"), &s); } else { struct { V3 v; int ex; float tol; DWORD x[8]; } s; memset(&s, 0, sizeof s); s.v = v; s.ex = 1; s.tol = 200; llama(p, funcion("NTPawn", "NTSetLocation"), &s); } }

/* ---- Bringing things in from disk while the game runs ---- */
static BYTE *cargaPaq(void) { static BYTE *f; static int hecho; IMAGE_NT_HEADERS *nt; BYTE *p, *e; static const BYTE A[] = { 0x50, 0x83, 0xec, 0x20, 0x53, 0x56, 0x57, 0xa1 }, B[] = { 0x33, 0xc4, 0x50, 0x8d, 0x44, 0x24, 0x30, 0x64, 0xa3, 0, 0, 0, 0, 0x8b, 0x74, 0x24, 0x40, 0x8b, 0x46, 4, 0x33, 0xdb, 0x89, 0x5c, 0x24, 0x18 }; if (hecho) return f; hecho = 1;
  nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew); p = base + 0x1000; e = base + nt->OptionalHeader.SizeOfCode; for (; p < e; p++) if (p[0] == 0x6a && p[1] == 0xff && p[2] == 0x68 && !memcmp(p + 13, A, sizeof A) && !memcmp(p + 25, B, sizeof B)) { f = p; break; } say("Package loader: %p", f); return f; }
typedef struct { const char *paq, *obj; int tipo, est; wchar_t w[64]; } Traido; static Traido TR[90]; static int nTR;
static BYTE *halla(const char *n, int tipo) { static const char *const T[] = { "", "NTCharacterTemplate", "SkeletalMesh", "Texture2D" }; int i; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; if (o && clase(o) && !strcmp(nombre(clase(o)), T[tipo]) && !strcmp(nombre(o), n)) return o; } return NULL; }
static void llego(BYTE *pk, void *u) { Traido *t = u; BYTE *o = halla(t->obj, t->tipo); t->est = o ? 2 : -1; if (o) *(DWORD *)(o + 12) |= 0x4000; /* not for the garbage collector */ say("Loaded %s: %s", t->paq, o ? t->obj : "not there"); (void)pk; }
/* The object, or NULL with *est = 1 (on its way) or -1 (not in this copy of the game) */
static BYTE *trae(const char *paq, const char *obj, int tipo, int *est) { int i; Traido *t = NULL; BYTE *o; FStr s; for (i = 0; i < nTR; i++) if (TR[i].obj == obj) t = &TR[i]; if (!t) { if (nTR == 90) { *est = -1; return NULL; } t = &TR[nTR++]; t->paq = paq; t->obj = obj; t->tipo = tipo; t->est = 0; }
  if (t->est == 1 || t->est == -1) { *est = t->est; if (t->est == -1) t->est = 0; return NULL; } o = halla(obj, tipo); if (o) { *est = t->est = 2; return o; } if (!cargaPaq()) { *est = -1; return NULL; }
  MultiByteToWideChar(CP_ACP, 0, paq, -1, t->w, 64); s.s = t->w; s.n = s.max = (int)wcslen(t->w) + 1; *est = t->est = 1; ((int (__cdecl *)(FStr *, void (__cdecl *)(BYTE *, void *), void *, void *, DWORD, DWORD))cargaPaq())(&s, llego, t, NULL, 0, 0); return NULL; }

/* ---- Another body ---- */
static const char *const VF[13] = { "Mesh", "PhysicsAsset", "DrawScale", "MorphTargets", "MaterialOverrides", "SpecialMaterials", "m_StaticMeshAttachments", "m_MeshAttachments", "PhysicsAttachments", "AnimatedAttachments", "AnimatedAttachmentActors", "MorphemeAnimatedAttachments", "BreakablePipes" };
static DWORD vG[13][3]; static BYTE *vA;
static int viste(BYTE *tb, BYTE *look, BYTE *malla) { BYTE *a = campoP(tb, "NTCharacterTemplate", "Appearance"), *b = look ? campoP(look, "NTCharacterTemplate", "Appearance") : NULL; int i, d[13]; vA = NULL; if (!a || (look && !b)) return 0; for (i = 0; i < 13; i++) if ((d[i] = desvio("NTCharacterVisualTemplate", VF[i])) < 0) return 0; for (i = 0; i < 13; i++) { int n = i < 3 ? 4 : 12; memcpy(vG[i], a + d[i], n); if (b) memcpy(a + d[i], b + d[i], n); } if (malla) { *(BYTE **)(a + d[0]) = malla; ((Arr *)(a + d[3]))->n = 0; ((Arr *)(a + d[4]))->n = 0; } vA = a; return 1; }
static void desviste(void) { int i; if (vA) for (i = 0; i < 13; i++) memcpy(vA + desvio("NTCharacterVisualTemplate", VF[i]), vG[i], i < 3 ? 4 : 12); vA = NULL; }
static int cuerpo(BYTE *tb, BYTE *look, BYTE *malla) { BYTE *p = miPeon(), *q; V3 v; Rot r; struct { BYTE *pc, *t, *s; DWORD x[8]; } z; if (!p || !juego() || !inicio() || !viste(tb, look, malla)) return 0; v = lugar(p); r = giro(p);
  memset(&z, 0, sizeof z); z.pc = control(); z.t = tb; z.s = inicio(); llama(juego(), funcion("DVGameInfo", "SpawnPawn"), &z); desviste(); q = miPeon(); if (!q || q == p) return 0; ponEn(q, v, &r); say("Now playing as %s", nombre(clase(q))); return 1; }

/* ---- Enemies: so many units away, so many degrees from where the camera looks (0 = in front) ---- */
static BYTE *enemigo(BYTE *t, float dist, float grados) { struct { BYTE *t; V3 v; Rot r; BYTE *sp; int ef; BYTE *res; DWORD x[8]; } a; BYTE *p = miPeon(), *m = campoP(juego(), "DVGameInfo", "m_EnemyManager"); double y; if (!t || !p || !m) return NULL; memset(&a, 0, sizeof a); a.t = t; a.v = lugar(p); a.r = giro(p); if (dist > 0) { struct { V3 l; Rot r; DWORD x[8]; } w; memset(&w, 0, sizeof w); llama(control(), funcion("PlayerController", "GetPlayerViewPoint"), &w); if (w.l.x || w.l.y) a.r.y = w.r.y; } y = a.r.y / 32768. * PI_ + grados * PI_ / 180;
  a.v.x += (float)(cos(y) * dist); a.v.y += (float)(sin(y) * dist); a.v.z += 20; a.r.p = a.r.r = 0; a.r.y = (int)(y / PI_ * 32768) + (dist > 0 ? 32768 : 0); a.ef = 1; llama(m, funcion("DVEnemyManager", "SpawnEnemy"), &a); return a.res; }

/* ---- The monster ---- */
static int nAL; static struct { BYTE *p, *c, *h, *bl; int n, ids[24]; float dx, dy; DWORD t0, tAt, tPulsa; int cad, pulsa, dado, sig, fuerte; } M; static volatile LONG esBicho, padI = -1;
static void oculta(BYTE *p, int si) { DWORD a[8] = { 0 }, b[8] = { 0 }; a[0] = si; llama(p, funcion("Actor", "SetHidden"), a); b[0] = 1; b[1] = !si; /* it still sets off the areas of the mission */ llama(p, funcion("Actor", "SetCollision"), b); }
static void ignora(BYTE *a, BYTE *b, int si) { struct { BYTE *o; int si; DWORD x[8]; } p; if (!a || !b) return; memset(&p, 0, sizeof p); p.o = b; p.si = si; llama(a, funcion("NTPawn", "SetIgnoreCollisionWithActor"), &p); memset(&p, 0, sizeof p); p.o = b; p.si = si; llama(a, funcion("NTPawn", "setPhysXIgnoreCollisionWithActor"), &p); }
static int sigueM(void) { return M.p && vivo(M.p) && enNivel(M.p) && M.c && vivo(M.c) && campoP(M.c, "NTAIController", "m_NTPawn") == M.p; }
static void sueltaM(void) { BYTE *yo_ = miPeon(); int bien; if (!esBicho) return; bien = sigueM(); if (yo_) { if (bien) { ignora(yo_, M.p, 0); ponEn(yo_, lugar(M.p), NULL); } oculta(yo_, 0); } if (bien) { DWORD a[8] = { 0 }; oculta(M.p, 1); llama(M.p, funcion("NTPawn", "SetDead"), a); } memset(&M, 0, sizeof M); esBicho = 0; say("Monster released"); }
static int poseeM(BYTE *p) { BYTE *cb, *yo_ = miPeon(); Arr *l; int i, d; double y; if (!p || !yo_) return 0; memset(&M, 0, sizeof M); M.p = p; M.c = campoP(p, "NTPawn", "m_Controller"); cb = campoP(M.c, "NTAIController", "m_CombatComponent"); M.h = campoP(cb, "NTAIActionComponent", "m_ActionHandle"); d = desvio("NTAIActionHandle", "m_ActionLinks"); if (!M.c) return 0;
  /* what it can do: attacks first, then its gestures */ if (M.h && d > 0) { int v; l = (Arr *)(M.h + d); for (v = 0; v < 2; v++) for (i = 0; i < l->n && M.n < 24; i++) { BYTE *df = campoP((BYTE *)l->d[i], "NTActionGraph_Link", "m_Definition"), *u = df ? *(BYTE **)(df + OBJ_OUTER) : NULL; int at = u && strstr(nombre(clase(u)), "AttackDefinition") != NULL; if (at == !v) M.ids[M.n++] = i; if (!v) M.sig = M.n; } }
  { DWORD a[8] = { 0 }; a[0] = 1; llama(M.c, funcion("NTAIController", "SetDisabled"), a); } oculta(yo_, 1); ignora(yo_, p, 1); ignora(p, yo_, 1); y = giro(p).y / 32768. * PI_; M.dx = (float)cos(y); M.dy = (float)sin(y); M.t0 = GetTickCount(); M.pulsa = -1; *(float *)(p + desvio("NTPawn", "m_Health")) *= 4; esBicho = 1; say("Now a monster: %s, %d attacks, %d gestures", nombre(clase(p)), M.sig, M.n - M.sig); return 1; }
static int esAliado(BYTE *o);
/* Whoever is closest, better if it's where the monster looks */
static BYTE *blanco(float lejos, int delante, BYTE **todos, int max, int *n) { int i; BYTE *r = NULL, *yo_ = miPeon(); float mejor = lejos; V3 a = lugar(M.p); if (n) *n = 0; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; V3 b; float dx, dy, d, c; if (!o || o == M.p || o == yo_ || !clase(o) || strncmp(nombre(clase(o)), "DVPawn", 6) || !enNivel(o) || vida(o) <= 0 || esAliado(o)) continue; b = lugar(o); dx = b.x - a.x; dy = b.y - a.y; d = sqrtf(dx * dx + dy * dy) + .01f; if (d > lejos || fabsf(b.z - a.z) > 450) continue; c = (dx * M.dx + dy * M.dy) / d; if (delante && d > 120 && c < .25f) continue; if (todos && *n < max) todos[(*n)++] = o; d *= 1.35f - .35f * c; if (d < mejor || !r) { mejor = d; r = o; } } return r; }
/* The game only lets monsters hurt the player. What their blows reach is hit with one of the player's own strikes: damage, reaction, orbs and style are the game's */
static BYTE *golpe(void) { int i; BYTE *r = NULL, *u; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; if (!o || !clase(o) || strcmp(nombre(clase(o)), "DVCombat_ContactDef")) continue; for (u = o; (u = *(BYTE **)(u + OBJ_OUTER));) if (!strncmp(nombre(u), "Action_Dante_Melee_Rebellion_ComboA", 35)) return o; if (!r && !strcmp(nombre(o), "TestRecoilContact")) r = o; } return r; }
static void pega(BYTE *t) { static BYTE *g; struct { BYTE *h; V3 d; BYTE *def; int id; BYTE *m, *c; int r; DWORD x[16]; } a; V3 p = lugar(M.p), q = lugar(t); float dx = q.x - p.x, dy = q.y - p.y, d = sqrtf(dx * dx + dy * dy) + .01f; if (!g || !vivo(g) || strcmp(nombre(clase(g)), "DVCombat_ContactDef")) g = golpe(); if (!g) return; memset(&a, 0, sizeof a); a.h = t; a.d.x = dx / d; a.d.y = dy / d; a.def = g; llama(miPeon(), funcion("NTPawn", "NTInflictDamage"), &a); }
static int grande(void) { const char *n = nombre(clase(M.p)); return strstr(n, "Tank") || strstr(n, "Rage") || strstr(n, "Hunter") || strstr(n, "Poison") || strstr(n, "Mundus"); }
static void ataca(int b) { struct { int id, r; DWORD x[8]; } a; int k, na = M.sig ? M.sig : M.n; DWORD t = GetTickCount(); if (!M.h || !na) return; if (t - M.tAt < 520) { M.pulsa = b; M.tPulsa = t; return; } M.pulsa = -1;
  /* the main button chains all its attacks; the others go straight to one */ if (b == 0) { M.cad = t - M.tAt < 1700 ? M.cad + 1 : 0; k = M.cad % (na > 6 ? 6 : na); } else k = b % M.n;
  M.bl = blanco(1300, 0, NULL, 0, NULL); if (M.bl) { V3 p = lugar(M.p), q = lugar(M.bl); float dx = q.x - p.x, dy = q.y - p.y, d = sqrtf(dx * dx + dy * dy); if (d > 1) { M.dx = dx / d; M.dy = dy / d; } ignora(miPeon(), M.bl, 1); ignora(M.bl, miPeon(), 1); { int e = desvio("NTAIController", "m_CombatTarget"); if (e > 0) *(BYTE **)(M.c + e) = M.bl; } }
  memset(&a, 0, sizeof a); a.id = M.ids[k]; llama(M.h, funcion("DVAICombatHandle", "ForceAction"), &a); say("Attack %d of %d (button %d): %d", k + 1, M.n, b + 1, a.r); M.tAt = t; M.fuerte = b > 0; M.dado = k < M.sig ? 0 : 9; }
static int pulsado(int k) { static BYTE a[256]; int v = (GetAsyncKeyState(k) & 0x8000) != 0, r = v && !a[k]; a[k] = (BYTE)v; return r; }
static void pasoM(void) { static WORD ant; static int gat; float x = 0, y = 0, m; int b = -1, i, foco = GetForegroundWindow() == hw && !abierto; BYTE *yo_ = miPeon(); V3 q; DWORD t = GetTickCount(); if (!esBicho) return; if (!yo_ || !sigueM() || vida(M.p) <= 0) { sueltaM(); return; }
  if (foco) { static const BYTE T[] = { VK_LBUTTON, VK_RBUTTON, 'F', VK_SPACE, 'E', 'Q', 'R', 'C' }; if (GetAsyncKeyState('W') & 0x8000 || GetAsyncKeyState(VK_UP) & 0x8000) y += 1; if (GetAsyncKeyState('S') & 0x8000 || GetAsyncKeyState(VK_DOWN) & 0x8000) y -= 1; if (GetAsyncKeyState('D') & 0x8000 || GetAsyncKeyState(VK_RIGHT) & 0x8000) x += 1; if (GetAsyncKeyState('A') & 0x8000 || GetAsyncKeyState(VK_LEFT) & 0x8000) x -= 1; for (i = 0; i < 8; i++) if (pulsado(T[i])) b = i; }
  if (oGS && padI >= 0 && !abierto) { XINPUT_STATE s; ZeroMemory(&s, sizeof s); if (!oGS(padI, &s)) { static const WORD B[] = { XINPUT_GAMEPAD_Y, XINPUT_GAMEPAD_B, XINPUT_GAMEPAD_X, XINPUT_GAMEPAD_A, XINPUT_GAMEPAD_RIGHT_SHOULDER, XINPUT_GAMEPAD_LEFT_SHOULDER }; WORD n = s.Gamepad.wButtons & ~ant; int g = (s.Gamepad.bRightTrigger > 90) | (s.Gamepad.bLeftTrigger > 90) << 1, h = g & ~gat; float px = s.Gamepad.sThumbLX / 32767.f, py = s.Gamepad.sThumbLY / 32767.f; if (px * px + py * py > .06f) { x = px; y = py; } for (i = 0; i < 6; i++) if (n & B[i]) b = i; if (h & 1) b = 6; if (h & 2) b = 7; ant = s.Gamepad.wButtons; gat = g; } }
  if (t - M.t0 < 400) b = -1; { struct { V3 l; Rot r; DWORD x[8]; } v; struct { int si; V3 v; float m; DWORD x[8]; } a; double w; memset(&v, 0, sizeof v); llama(control(), funcion("PlayerController", "GetPlayerViewPoint"), &v); w = v.r.y / 32768. * PI_; m = sqrtf(x * x + y * y); memset(&a, 0, sizeof a); a.si = 1; if (m > .2f && t - M.tAt > 450) { float c = (float)cos(w), s = (float)sin(w); a.v.x = (c * y - s * x) / m; a.v.y = (s * y + c * x) / m; a.m = m > 1 ? 1 : m; M.dx = a.v.x; M.dy = a.v.y; } llama(M.c, funcion("DVAIController", "OverrideLeftStick"), &a); }
  if (b >= 0) ataca(b); else if (M.pulsa >= 0 && t - M.tAt >= 520) { if (t - M.tPulsa < 700) ataca(M.pulsa); else M.pulsa = -1; }
  if (M.dado < 2 && t - M.tAt > (DWORD)(M.dado ? 800 : 380)) { BYTE *z[6]; int n, f = M.dado; M.dado++; blanco(grande() ? 520 : 340, 1, z, 6, &n); if (!f || M.cad % 3 == 2 || M.fuerte) for (i = 0; i < n; i++) pega(z[i]); }
  q = lugar(M.p); if (t - M.tAt < 900) { if (M.bl && vivo(M.bl) && enNivel(M.bl)) q = lugar(M.bl); else { q.x += M.dx * 260; q.y += M.dy * 260; } } else { q.x += M.dx * 30; q.y += M.dy * 30; } ponEn(yo_, q, NULL); }

/* ---- What the menu asks for: it waits here until everything is loaded ---- */
static volatile LONG pideP = -1, pideE = -1, pideN; static int eDir, eNum, soyP = -1; static BYTE *soyEl; static DWORD tPide;
static int personaje(int i) { const Per *p = &PER[i]; int e = 0, e2 = 2, r = 0; BYTE *o, *b = NULL; if (p->k == K_BICHO) { o = trae(p->paq, p->obj, F_TPL, &e); if (!o) return e; sueltaM(); return poseeM(enemigo(o, 0, 0)) ? 2 : -2; }
  if (p->k != K_JUEGA) { b = trae(PER[p->base].paq, PER[p->base].obj, F_TPL, &e2); if (e2 == -1) return -1; } o = trae(p->paq, p->obj, p->k == K_MALLA ? F_MESH : F_TPL, &e); if (e == -1) return -1; if (!o || (p->k != K_JUEGA && !b)) return 1; sueltaM(); r = cuerpo(p->k == K_JUEGA ? o : b, p->k == K_LOOK ? o : NULL, p->k == K_MALLA ? o : NULL); return r ? 2 : -2; }
static int salen(void) { static const float D[] = { 0, 180, -90, 90 }; int e, i, n = 0; const Per *p = &PER[NJ + pideE]; BYTE *o = trae(p->paq, p->obj, F_TPL, &e); if (!o) return e; for (i = 0; i < eNum; i++) { float g = eDir == 4 ? 360.f * i / eNum : D[eDir] + (i - (eNum - 1) / 2.f) * 28; if (enemigo(o, 420, g)) n++; } say("%s: %d of %d", p->obj, n, eNum); return n ? 2 : -2; }

#include "aliados.h"
/* ---- The picture: the game's own art, from the player's disk ---- */
static volatile LONG quiereArte = -1; static struct { volatile LONG i; IDirect3DTexture9 *t; int w, h; DWORD tick; } DA = { -1 }; /* what the game's thread hands over */
static IDirect3DTexture9 *delJuego(BYTE *o) { int d = desvio("Texture", "Resource"); BYTE *r, *h, *t, *v; HMODULE m = NULL; if (d < 0) return NULL; r = *(BYTE **)(o + d); if (!r || !ok(r, 0x20)) return NULL; h = *(BYTE **)(r + 0x14); if (!h || !ok(h - 4, 8)) return NULL; t = *(BYTE **)(h - 4); if (!t || !ok(t, 4)) return NULL; v = *(BYTE **)t; if (!ok(v, 80) || !GetModuleHandleExA(6, (char *)v, &m) || m == (HMODULE)base) return NULL; return IDirect3DTexture9_GetType((IDirect3DTexture9 *)t) == D3DRTYPE_TEXTURE ? (IDirect3DTexture9 *)t : NULL; }
static void buscaArte(void) { int i = quiereArte, e; const Per *p; BYTE *o; IDirect3DTexture9 *t; if (i < 0 || i >= NPER || (DA.i == i && GetTickCount() - DA.tick < 100)) return; p = &PER[i]; if (!p->arte) return; o = trae(p->apaq, p->arte, F_TEX, &e); if (!o) return; t = delJuego(o); if (!t) return; DA.i = -1; DA.w = *(int *)(o + desvio("Texture2D", "SizeX")); DA.h = *(int *)(o + desvio("Texture2D", "SizeY")); DA.t = t; DA.tick = GetTickCount(); InterlockedExchange(&DA.i, i); }

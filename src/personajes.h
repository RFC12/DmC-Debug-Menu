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
  { K_BICHO, 0, "Ch20_VergilFight", "VergilBoss_CharacterTemplate", "ConceptArt_CH20_002_SF", "ConceptTex_CH20_002" } }; /* The Wisp isn't here: out of its mission, just bringing it closes the game now and then */
#define NPER ((int)(sizeof PER / sizeof *PER))
#define PI_ 3.14159265358979

/* ---- The game's own functions, called by name ---- */
#define SLOT_EVENT 0x110 /* UObject::ProcessEvent */
typedef struct { float x, y, z; } V3; typedef struct { int p, y, r; } Rot;
static int vivo(BYTE *o) { int k; if (!ok(o, 0x40)) return 0; k = *(int *)(o + OBJ_INDEX); return k >= 0 && k < Objs->n && Objs->d[k] == o; }
static BYTE *miembro(const char *cl, const char *n, const char *tipo) { int i; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i], *u; if (!o || !clase(o) || strcmp(nombre(o), n)) continue; u = *(BYTE **)(o + OBJ_OUTER); if (!u || strcmp(nombre(u), cl) || !strstr(nombre(clase(o)), tipo)) continue; return o; } return NULL; }
/* Native classes and their members never move, so each one is looked for only once */
static BYTE *funcion(const char *cl, const char *n) { static struct { const char *c, *n; BYTE *f; } C[40]; static int k; int i; for (i = 0; i < k; i++) if (C[i].c == cl && C[i].n == n) return C[i].f; { BYTE *f = miembro(cl, n, "Function"); if (!f) say("  missing function %s.%s", cl, n); if (k < 40 && f) { C[k].c = cl; C[k].n = n; C[k++].f = f; } return f; } }
static DWORD mascara(const char *cl, const char *n) { BYTE *p = miembro(cl, n, "Property"); return p ? *(DWORD *)(p + 0x68) : 0; }
static int desvio(const char *cl, const char *n) { static struct { const char *c, *n; int d; } C[160]; static int k; int i; for (i = 0; i < k; i++) if (C[i].c == cl && C[i].n == n) return C[i].d; { BYTE *p = miembro(cl, n, "Property"); int d = p ? *(int *)(p + 0x64) : -1; if (!p) say("  missing property %s.%s", cl, n); if (k < 160 && p) { C[k].c = cl; C[k].n = n; C[k++].d = d; } return d; } }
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
/* Which packages this copy of the game has: without a DLC some aren't there, and asking the game for them only makes it wait for nothing */
enum { Q_NADA, Q_VD, Q_TRAJES, Q_LENTO, Q_SITIO, Q_FALTA }; static int porque; static DWORD *EDP; static int nEDP; static int sinDLC;
static DWORD cifra(const char *s) { DWORD v = 2166136261u; for (; *s; s++) v = (v ^ (BYTE)tolower((unsigned char)*s)) * 16777619u; return v; }
static void apuntaDir(const wchar_t *d, int hondo, int dlc) { wchar_t b[MAX_PATH]; char n[128]; WIN32_FIND_DATAW f; HANDLE h; _snwprintf(b, MAX_PATH - 1, L"%ls\\*", d); b[MAX_PATH - 1] = 0; h = FindFirstFileW(b, &f); if (h == INVALID_HANDLE_VALUE) return;
  do { wchar_t *x; if (f.cFileName[0] == '.') continue; if (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { if (hondo > 0) { _snwprintf(b, MAX_PATH - 1, L"%ls\\%ls", d, f.cFileName); b[MAX_PATH - 1] = 0; apuntaDir(b, hondo - 1, wcsstr(f.cFileName, L"Downfall") ? 1 : wcsstr(f.cFileName, L"DanteOriginal") ? 2 : dlc); } continue; } x = wcsrchr(f.cFileName, L'.'); if (!x || _wcsicmp(x, L".upk") || nEDP >= 12000) continue; *x = 0; WideCharToMultiByte(CP_ACP, 0, f.cFileName, -1, n, 128, NULL, NULL); if (dlc & sinDLC) continue; EDP[nEDP++] = cifra(n); } while (FindNextFileW(h, &f)); FindClose(h); }
static int enDisco(const char *paq) { static int hecho; DWORD v; int i; if (!hecho) { wchar_t d[MAX_PATH], b[MAX_PATH], *x; hecho = 1; EDP = malloc(12000 * 4); if (!EDP) return 1; GetModuleFileNameW(NULL, d, MAX_PATH); for (i = 0; i < 3; i++) if ((x = wcsrchr(d, L'\\'))) *x = 0; _snwprintf(b, MAX_PATH - 1, L"%ls\\DevilGame\\CookedPCConsole", d); apuntaDir(b, 0, 0); i = nEDP; _snwprintf(b, MAX_PATH - 1, L"%ls\\DevilGame\\Published", d); apuntaDir(b, 4, 0); say("Packages on disk: %d, and %d from DLC", i, nEDP - i); if (i < 300) nEDP = 0; } if (!nEDP) return 1; /* not where they usually are: let the game look for them */
  v = cifra(paq); for (i = 0; i < nEDP; i++) if (EDP[i] == v) return 1; return 0; }
static int conVD(void) { static int r = -1; if (r < 0) { r = enDisco("Vergil_Archetypes_SF"); if (!r) say("Vergil's Downfall isn't installed: Vergil and the ones who fight like him will do it another way"); } return r; }
typedef struct { const char *paq, *obj; int tipo, est; wchar_t w[64]; DWORD t0; } Traido; static Traido TR[90]; static int nTR;
static BYTE *halla(const char *n, int tipo) { static const char *const T[] = { "", "NTCharacterTemplate", "SkeletalMesh", "Texture2D" }; int i; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; if (o && clase(o) && !strcmp(nombre(clase(o)), T[tipo]) && !strcmp(nombre(o), n) && !(*(DWORD *)(o + 12) & 0x01000E00) /* still being read */) return o; } return NULL; }
static void llego(BYTE *pk, void *u) { Traido *t = u; BYTE *o = halla(t->obj, t->tipo);
#ifdef LAB
  if (o) say("  told: %s flags %08x %08x", t->obj, *(DWORD *)(o + 8), *(DWORD *)(o + 12));
#endif
  t->est = o ? 2 : -1; if (o && t->tipo == 3) *(DWORD *)(o + 12) |= 0x4000; /* a picture that is being drawn isn't for the garbage collector. The rest is: a mission that needs a package still held here never finishes loading */ say("Loaded %s: %s, %.1f s", t->paq, o ? t->obj : "not there", (GetTickCount() - t->t0) / 1000.); (void)pk; }
/* The object, or NULL with *est = 1 (on its way) or -1 (not in this copy of the game) */
static int dlcDe(const char *paq) { return strstr(paq, "Vergil") || strstr(paq, "vergil") || strstr(paq, "DLC1_") || strstr(paq, "Wisp") ? Q_VD : strstr(paq, "_DLC_SF") || strstr(paq, "Pack1") ? Q_TRAJES : Q_FALTA; }
static BYTE *trae(const char *paq, const char *obj, int tipo, int *est) { int i; Traido *t = NULL; BYTE *o; FStr s; for (i = 0; i < nTR; i++) if (TR[i].obj == obj) t = &TR[i]; if (!t) { if (nTR == 90) { *est = -1; return NULL; } t = &TR[nTR++]; t->paq = paq; t->obj = obj; t->tipo = tipo; t->est = 0; }
  if (t->est == 1) { /* on its way; the game doesn't always say when it's there, or that it couldn't */ o = halla(obj, tipo);
#ifdef LAB
    { static DWORD u; static BYTE *w; if (o && (o != w || *(DWORD *)(o + 12) != u)) { w = o; u = *(DWORD *)(o + 12); say("  %s in memory at %d ms, flags %08x %08x", obj, (int)(GetTickCount() - t->t0), *(DWORD *)(o + 8), u); } }
#endif
    /* seeing it in memory isn't enough: what it needs may still be on its way, and using it like that closes the game */
    if (GetTickCount() - t->t0 < 12000) { *est = 1; return NULL; } if (o) { *est = t->est = 2; say("Loaded %s: %s (without a word)", paq, obj); return o; } if (GetTickCount() - t->t0 > 40000) { say("%s: 40 seconds and nothing", paq); porque = Q_LENTO; *est = -1; t->est = 0; return NULL; } *est = 1; return NULL; }
  if (t->est == -1) { porque = Q_FALTA; *est = -1; t->est = 0; return NULL; } if (t->est == 2 && (o = halla(obj, tipo))) { *est = 2; return o; } o = halla(obj, tipo); if (o) { *est = t->est = 2; return o; }
  if (!enDisco(paq)) { static const char *ya; porque = dlcDe(paq); if (ya != paq) { ya = paq; say("%s.upk isn't in this copy of the game%s", paq, porque == Q_VD ? " (Vergil's Downfall)" : porque == Q_TRAJES ? " (Costume Pack)" : ""); } *est = -1; return NULL; } if (!cargaPaq()) { porque = Q_FALTA; *est = -1; return NULL; }
  MultiByteToWideChar(CP_ACP, 0, paq, -1, t->w, 64); s.s = t->w; s.n = s.max = (int)wcslen(t->w) + 1; *est = t->est = 1; t->t0 = GetTickCount(); ((int (__cdecl *)(FStr *, void (__cdecl *)(BYTE *, void *), void *, void *, DWORD, DWORD))cargaPaq())(&s, llego, t, NULL, 0, 0); return NULL; }

/* The name table, for the few functions that ask for a name */
static int nomI(const char *n) { static struct { const char *n; int i; } C[24]; static int k; int i; for (i = 0; i < k; i++) if (C[i].n == n) return C[i].i; for (i = 0; i < Names->n; i++) if (Names->d[i] && !strcmp(nom(i), n)) { if (k < 24) { C[k].n = n; C[k++].i = i; } return i; } return 0; }
/* ---- Another body ---- */
static const char *const VF[13] = { "Mesh", "PhysicsAsset", "DrawScale", "MorphTargets", "MaterialOverrides", "SpecialMaterials", "m_StaticMeshAttachments", "m_MeshAttachments", "PhysicsAttachments", "AnimatedAttachments", "AnimatedAttachmentActors", "MorphemeAnimatedAttachments", "BreakablePipes" };
static DWORD vG[13][3]; static BYTE *vA;
/* Memory from the game's own store, for what the game will free itself one day: a string it makes for us */
static void *delJuegoMem(int bytes) { struct { FStr s, r; DWORD x[8]; } a; int n = bytes / 2 + 2, i; BYTE *f = funcion("Object", "GetRightMost"), *o = control(); wchar_t *w; if (!f || !o || !(w = malloc((n + 1) * 2))) return NULL; for (i = 0; i < n; i++) w[i] = L'A'; w[n] = 0; memset(&a, 0, sizeof a); a.s.s = w; a.s.n = a.s.max = n + 1; llama(o, f, &a); free(w); if (!a.r.s || a.r.s == w || a.r.n < n + 1 || !ok(a.r.s, bytes)) return NULL; memset(a.r.s, 0, bytes); return a.r.s; }
/* The points of the body where the weapons hang from. A borrowed body doesn't have the ones of whoever lends the moves, and the sword didn't show: it's given the missing ones. The list comes from the game's own memory, because it frees it when it drops that body */
static void enganches(BYTE *de, BYTE *a) { int d = desvio("SkeletalMesh", "Sockets"), e = desvio("SkeletalMeshSocket", "SocketName"), i, k, n; Arr *x, *y; void **l; if (!de || !a || de == a || d < 0 || e < 0) return; x = (Arr *)(de + d); y = (Arr *)(a + d); if (x->n <= 0 || x->n > 200 || y->n < 0 || y->n > 200) return; for (n = i = 0; i < x->n; i++) { if (!x->d[i]) continue; for (k = 0; k < y->n; k++) if (y->d[k] && *(int *)((BYTE *)y->d[k] + e) == *(int *)((BYTE *)x->d[i] + e)) break; n += k == y->n; } if (!n) return; l = delJuegoMem((x->n + y->n + 2) * 4); if (!l) { say("  no memory from the game: the weapon won't show"); return; } for (n = 0; n < y->n; n++) l[n] = y->d[n];
  for (i = 0; i < x->n; i++) { if (!x->d[i]) continue; for (k = 0; k < y->n; k++) if (y->d[k] && *(int *)((BYTE *)y->d[k] + e) == *(int *)((BYTE *)x->d[i] + e) && *(int *)((BYTE *)y->d[k] + e + 4) == *(int *)((BYTE *)x->d[i] + e + 4)) break; if (k == y->n) l[n++] = x->d[i]; }  say("  weapon points for %s: %d, now %d", nombre(a), y->n, n); y->d = l; y->n = n; y->max = n; }
/* The sword hangs from a bone of the hand that isn't called the same in every body: Kat's is spelt another way, and Mundus only has a wrist */
static int hueso(BYTE *c, const char *n) { struct { int n, k, r; DWORD x[8]; } a; memset(&a, 0, sizeof a); a.n = nomI(n); a.r = -1; if (!a.n) return -1; llama(c, funcion("SkeletalMeshComponent", "MatchRefBone"), &a); return a.r; }
static int soyP = -1; static void empunha(BYTE *p) { if (soyP < 9 || soyP > 12 || strncmp(nombre(clase(p)), "DVPawn_Vergil", 13)) return; { static const char *const Q[3] = { "l_hand_CONNECTER", "r_hand_CONNECTER", "l_swordHolster_CONNECTER" }, *const R[3][3] = { { "l_hand_CONNECTOR", "l_hand", "l_wrist" }, { "r_hand_CONNECTOR", "r_hand", "r_wrist" }, { "l_hand_CONNECTOR", "l_hand", "l_wrist" } }; static BYTE *de, *c; static int a[3]; int d = desvio("SkeletalMeshComponent", "Attachments"), k, i; Arr *l; if (d < 0) return;
  if (de != p || !c || !vivo(c)) { de = p; c = NULL; for (i = 0; i < Objs->n && !c; i++) { BYTE *o = Objs->d[i]; if (o && clase(o) && *(BYTE **)(o + OBJ_OUTER) == p && !strcmp(nombre(clase(o)), "NTSkeletalMeshComponent") && ((Arr *)(o + d))->n > 0) c = o; } if (!c) return; for (i = 0; i < 3; i++) { a[i] = 0; if (hueso(c, Q[i]) >= 0) continue; for (k = 0; k < 3 && !a[i]; k++) if (hueso(c, R[i][k]) >= 0) { a[i] = nomI(R[i][k]); say("  %s hangs from %s", Q[i], R[i][k]); } } }
  l = (Arr *)(c + d); if (l->n < 1 || l->n > 200 || !ok(l->d, l->n * 48)) return; for (k = 0; k < l->n; k++) { int *b = (int *)((BYTE *)l->d + k * 48 + 4); for (i = 0; i < 3; i++) if (a[i] && *b == nomI(Q[i])) *b = a[i]; } } }
static int viste(BYTE *tb, BYTE *look, BYTE *malla) { static void *jun[2][64]; BYTE *a = campoP(tb, "NTCharacterTemplate", "Appearance"), *b = look ? campoP(look, "NTCharacterTemplate", "Appearance") : NULL; int i, d[13]; vA = NULL; if (!a || (look && !b)) return 0; for (i = 0; i < 13; i++) if ((d[i] = desvio("NTCharacterVisualTemplate", VF[i])) < 0) return 0; for (i = 0; i < 13; i++) { int n = i < 3 ? 4 : 12; Arr *x = (Arr *)(a + d[i]), *y = b ? (Arr *)(b + d[i]) : NULL; memcpy(vG[i], a + d[i], n); if (!b) continue; if (i > 5 && y->n == 0) continue; /* nothing of its own there: it keeps the weapons */ if ((i == 6 || i == 7) && x->n > 0 && x->n + y->n < 64) { int k, z = 0; for (k = 0; k < y->n; k++) jun[i - 6][z++] = y->d[k]; for (k = 0; k < x->n; k++) jun[i - 6][z++] = x->d[k]; x->d = jun[i - 6]; x->n = x->max = z; continue; } memcpy(a + d[i], b + d[i], n); }
  enganches(*(BYTE **)vG[0], malla ? malla : b ? *(BYTE **)(b + d[0]) : NULL); if (malla) { *(BYTE **)(a + d[0]) = malla; ((Arr *)(a + d[3]))->n = 0; ((Arr *)(a + d[4]))->n = 0; } vA = a; return 1; }
static void desviste(void) { int i; if (vA) for (i = 0; i < 13; i++) memcpy(vA + desvio("NTCharacterVisualTemplate", VF[i]), vG[i], i < 3 ? 4 : 12); vA = NULL; }
/* The game takes the old one away first and then makes the new one where a start point says, and if anything is standing there it leaves you with nobody. So the point is lent the player's own place, just emptied, and it gets its own back afterwards */
static int cuerpo(BYTE *tb, BYTE *look, BYTE *malla) { BYTE *p = miPeon(), *q = NULL, *ini = inicio(); V3 v, iv; Rot r, ir; int k, dl = desvio("Actor", "Location"), dr = desvio("Actor", "Rotation"); struct { BYTE *pc, *t, *s; DWORD x[8]; } z;
  if (!p || !juego()) { say("No player or no game (%p, %p)", p, juego()); porque = Q_SITIO; return 0; } if (!ini) { ini = control(); say("No start point in this level: the controller lends its own"); } if (!viste(tb, look, malla)) { say("The template has no looks (%s)", nombre(tb)); porque = Q_FALTA; return 0; }
  v = lugar(p); r = giro(p); iv = *(V3 *)(ini + dl); ir = *(Rot *)(ini + dr);
  for (k = 0; k < 5; k++) { static const float Z[] = { 4, 40, 110, 0, 220 }; V3 w = v; if (k == 3) w = iv; else w.z += Z[k]; *(V3 *)(ini + dl) = w; *(Rot *)(ini + dr) = r; memset(&z, 0, sizeof z); z.pc = control(); z.t = tb; z.s = ini; llama(juego(), funcion("DVGameInfo", "SpawnPawn"), &z); q = miPeon(); if (q && q != p) break; say("  try %d: the game didn't make the new body (%s)", k + 1, q ? "same one" : "nobody"); q = NULL; }
  *(V3 *)(ini + dl) = iv; *(Rot *)(ini + dr) = ir; desviste(); if (!q) { porque = Q_SITIO; return 0; } ponEn(q, v, &r); say("Now playing as %s%s", nombre(clase(q)), k ? " (not at the first try)" : ""); return 1; }

/* ---- Enemies: so many units away, so many degrees from where the camera looks (0 = in front) ---- */
static BYTE *enemigo(BYTE *t, float dist, float grados) { struct { BYTE *t; V3 v; Rot r; BYTE *sp; int ef; BYTE *res; DWORD x[8]; } a; BYTE *p = miPeon(), *m = campoP(juego(), "DVGameInfo", "m_EnemyManager"); double y; if (!m) { int i; for (i = 0; i < Objs->n && !m; i++) { BYTE *o = Objs->d[i]; if (o && clase(o) && !strcmp(nombre(clase(o)), "DVEnemyManager") && strncmp(nombre(o), "Default__", 9)) m = o; } } if (!t || !p || !m) { say("Nobody can come: template %p, player %p, manager %p", t, p, m); porque = Q_SITIO; return NULL; } memset(&a, 0, sizeof a); a.t = t; a.v = lugar(p); a.r = giro(p); if (dist > 0) { struct { V3 l; Rot r; DWORD x[8]; } w; memset(&w, 0, sizeof w); llama(control(), funcion("PlayerController", "GetPlayerViewPoint"), &w); if (w.l.x || w.l.y) a.r.y = w.r.y; } y = a.r.y / 32768. * PI_ + grados * PI_ / 180;
  a.v.x += (float)(cos(y) * dist); a.v.y += (float)(sin(y) * dist); a.v.z += 20; a.r.p = a.r.r = 0; a.r.y = (int)(y / PI_ * 32768) + (dist > 0 ? 32768 : 0); a.ef = 1; llama(m, funcion("DVEnemyManager", "SpawnEnemy"), &a); return a.res; }

/* ---- The monster ---- */
static int nAL; static struct { BYTE *p, *c, *h, *bl; int n, ids[64]; float dx, dy; DWORD t0, tAt, tPulsa; int lista, cad, pulsa, sig, fuerte, grupo, nDado; BYTE *dado[12]; DWORD tDado[12]; } M; static volatile LONG esBicho, padI = -1;
/* The game's own switch for a monster's head: the one its scenes use. (SetDisabled, that sounds like it, does nothing: the monster went on deciding by itself and its moves got mixed with the player's) */
static void cabeza(BYTE *p, BYTE *c, int enc) { struct { int n, k; DWORD x[10]; } a; struct { int t, tk, o, ok; DWORD x[10]; } b; BYTE *tk; if (!p || !c) return; memset(&a, 0, sizeof a); a.n = nomI("KismetToggleAI"); if (a.n) llama(c, funcion("NTAIController", enc ? "StopDisabledBehaviour" : "StartDisabledBehaviour"), &a);
  tk = campoP(p, "NTPawn", "m_TokenManager"); memset(&b, 0, sizeof b); b.t = nomI("AttackDeniedKismet"); b.o = nomI("Kismet"); if (tk && b.t && b.o) llama(tk, funcion("NTTokenManager", enc ? "DeleteToken" : "CreateToken"), &b); }
/* How much wider than a person: the blows reach the edge of a big one, not only its middle */
static float ancho_(BYTE *o) { BYTE *c = campoP(o, "Actor", "CollisionComponent"); int d; float v; if (!c || !strstr(nombre(clase(c)), "Cylinder") || (d = desvio("CylinderComponent", "CollisionRadius")) < 0) return 0; v = *(float *)(c + d) - 45; return v > 0 ? v > 700 ? 700 : v : 0; }
/* The camera: as far back as the size of whoever is on screen asks for */
static struct { BYTE *o; float x, z; } CAM[80]; static int nCAM; static float camLejos, camAlto, camVoy, camVoyZ;
static float alto_(BYTE *o) { BYTE *c = campoP(o, "Actor", "CollisionComponent"); int d; if (!c || !strstr(nombre(clase(c)), "Cylinder") || (d = desvio("CylinderComponent", "CollisionHeight")) < 0) return 90; return *(float *)(c + d); }
static void camaraPon(void) { int i, d = desvio("NTCam_ChaseContextParameters_Curve", "CurveOffset"), z = desvio("NTCam_ChaseContextParameters_Curve", "PointOfInterestOffsetZ"); static DWORD tB; DWORD t = GetTickCount(); if (d < 0) return;
  if (camLejos == 0 && camVoy == 0 && camVoyZ == 0) return; if (t - tB > 1500) { tB = t; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; int k; if (!o || !clase(o) || !strstr(nombre(clase(o)), "ChaseContextParameters_Curve") || !strncmp(nombre(o), "Default__", 9)) continue; for (k = 0; k < nCAM && CAM[k].o != o; k++); if (k == nCAM && nCAM < 80) { CAM[k].o = o; CAM[k].x = *(float *)(o + d); CAM[k].z = z > 0 ? *(float *)(o + z) : 0; nCAM++; } } }
  camVoy += (camLejos - camVoy) * .06f; camVoyZ += (camAlto - camVoyZ) * .06f; if (fabsf(camLejos - camVoy) < .5f) { camVoy = camLejos; camVoyZ = camAlto; } for (i = 0; i < nCAM; i++) { if (!vivo(CAM[i].o)) { CAM[i--] = CAM[--nCAM]; continue; } *(float *)(CAM[i].o + d) = CAM[i].x - camVoy; if (z > 0) *(float *)(CAM[i].o + z) = CAM[i].z + camVoyZ; } }
static void oculta(BYTE *p, int si) { DWORD a[8] = { 0 }, b[8] = { 0 }; a[0] = si; llama(p, funcion("Actor", "SetHidden"), a); b[0] = 1; b[1] = !si; /* it still sets off the areas of the mission */ llama(p, funcion("Actor", "SetCollision"), b); }
#ifdef LAB
static int labQ; /* bits: things not to do */
#else
#define labQ 0
#endif
static void ignora(BYTE *a, BYTE *b, int si) { struct { BYTE *o; int si; DWORD x[8]; } p; if (!a || !b) return; memset(&p, 0, sizeof p); p.o = b; p.si = si; if (!(labQ & 1)) llama(a, funcion("NTPawn", "SetIgnoreCollisionWithActor"), &p); /* not setPhysXIgnoreCollisionWithActor: with a body that has just died it closes the game */ }
static int sigueM(void) { return M.p && vivo(M.p) && enNivel(M.p) && M.c && vivo(M.c) && campoP(M.c, "NTAIController", "m_NTPawn") == M.p; }
/* The last place where the monster stood on something */
static V3 firme; static int hayF;
static void sueltaM(void) { BYTE *yo_ = miPeon(); int bien; if (!esBicho) return; bien = sigueM(); if (yo_) { if (bien) ignora(yo_, M.p, 0); if (hayF) { V3 v = firme; int d = desvio("Actor", "Velocity"); v.z += 5; if (d > 0) memset(yo_ + d, 0, 12); ponEn(yo_, v, NULL); } else if (bien) ponEn(yo_, lugar(M.p), NULL); hayF = 0; oculta(yo_, 0); } if (bien) { DWORD a[8] = { 0 }; oculta(M.p, 1); llama(M.p, funcion("NTPawn", "SetDead"), a); } memset(&M, 0, sizeof M); esBicho = 0; camLejos = camAlto = 0; say("Monster released"); }
/* Once it has finished arriving: before that it needs its own head to come in, and it hasn't got its size yet */
static void asientaM(void) { float h = alto_(M.p), w = ancho_(M.p); if (!(labQ & 8)) cabeza(M.p, M.c, 0); camAlto = h > 100 ? (h - 100) * .7f : 0; camLejos = 30 + (h > 100 ? (h - 100) * 2.4f : 0) + w * 1.1f; if (labQ & 4) camLejos = 0; if (camLejos > 1500) camLejos = 1500; say("  settled: %.0f high, %.0f wide; camera %.0f back, %.0f up", h, w, camLejos, camAlto); }
static int poseeM(BYTE *p) { BYTE *cb, *yo_ = miPeon(); Arr *l; int i, d; double y; if (!p || !yo_) return 0; memset(&M, 0, sizeof M); M.p = p; M.c = campoP(p, "NTPawn", "m_Controller"); cb = campoP(M.c, "NTAIController", "m_CombatComponent"); M.h = campoP(cb, "NTAIActionComponent", "m_ActionHandle"); d = desvio("NTAIActionHandle", "m_ActionLinks"); if (!M.c) return 0;
  /* what it can do: attacks first, then its gestures */ if (M.h && d > 0) { int v; l = (Arr *)(M.h + d); for (v = 0; v < 2; v++) for (i = 0; i < l->n && M.n < 64; i++) { BYTE *df = campoP((BYTE *)l->d[i], "NTActionGraph_Link", "m_Definition"), *u = df ? *(BYTE **)(df + OBJ_OUTER) : NULL; int at = u && strstr(nombre(clase(u)), "AttackDefinition") != NULL; if (at == !v) M.ids[M.n++] = i; if (!v) M.sig = M.n; } } if (M.sig == 13 && !strcmp(nombre(clase(p)), "DVPawn_TankBuzzsaw")) { memmove(M.ids + 12, M.ids + 13, (M.n - 13) * sizeof *M.ids); M.n--; M.sig--; } /* its last one is blowing itself up */
  oculta(yo_, 1); ignora(yo_, p, 1); ignora(p, yo_, 1); y = giro(p).y / 32768. * PI_; M.dx = (float)cos(y); M.dy = (float)sin(y); M.t0 = GetTickCount(); M.pulsa = -1; *(float *)(p + desvio("NTPawn", "m_Health")) *= 4; esBicho = 1; say("Now a monster: %s, %d attacks, %d gestures", nombre(clase(p)), M.sig, M.n - M.sig); return 1; }
static int esAliado(BYTE *o);
/* Whoever is closest, better if it's where the monster looks */
static BYTE *blanco(float lejos, int delante, BYTE **todos, int max, int *n) { int i; BYTE *r = NULL, *yo_ = miPeon(); float mejor = lejos; V3 a = lugar(M.p); if (n) *n = 0; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; V3 b; float dx, dy, d, c; if (!o || o == M.p || o == yo_ || !clase(o) || strncmp(nombre(clase(o)), "DVPawn", 6) || !enNivel(o) || vida(o) <= 0 || esAliado(o)) continue; b = lugar(o); dx = b.x - a.x; dy = b.y - a.y; d = sqrtf(dx * dx + dy * dy) + .01f; c = (dx * M.dx + dy * M.dy) / d; { float g = ancho_(o); d -= g; if (d < 1) d = 1; if (d > lejos || fabsf(b.z - a.z) > 450 + g * 2) continue; } if (delante && d > 120 && c < .25f) continue; if (todos && *n < max) todos[(*n)++] = o; d *= 1.35f - .35f * c; if (d < mejor || !r) { mejor = d; r = o; } } return r; }
/* The game only lets monsters hurt the player. What their blows reach is hit with one of the player's own strikes: damage, reaction, orbs and style are the game's */
static BYTE *golpeDe(const char *de) { int i; BYTE *u; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; if (!o || !clase(o) || strcmp(nombre(clase(o)), "DVCombat_ContactDef")) continue; for (u = o; (u = *(BYTE **)(u + OBJ_OUTER));) if (!strncmp(nombre(u), de, strlen(de))) return o; } return NULL; }
static BYTE *golpe(void) { int i; BYTE *r = golpeDe("Action_Dante_Melee_Rebellion_ComboA"); if (r) return r; for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; if (o && clase(o) && !strcmp(nombre(clase(o)), "DVCombat_ContactDef") && !strcmp(nombre(o), "TestRecoilContact")) return o; } return NULL; }
/* One blow. Some enemies only feel angel weapons, or only demon ones: if the sword does nothing to them, the scythe and the axe are tried */
static int hiere(BYTE *de, BYTE *t) { static const char *const G[3] = { "Action_Dante_Melee_Rebellion_ComboA", "Action_Dante_Melee_Scythe_ComboA", "Action_Dante_Melee_Axe_ComboA" }; static BYTE *g[3]; static DWORD tg; int k; struct { BYTE *h; V3 d; BYTE *def; int id; BYTE *m, *c; int r; DWORD x[16]; } a; V3 p = lugar(de), q = lugar(t); float dx = q.x - p.x, dy = q.y - p.y, d = sqrtf(dx * dx + dy * dy) + .01f, v = vida(t);
  for (k = 0; k < 3; k++) { if ((!g[k] || !vivo(g[k]) || strcmp(nombre(clase(g[k])), "DVCombat_ContactDef")) && (g[k] || GetTickCount() - tg > 3000 || !tg)) { g[k] = k ? golpeDe(G[k]) : golpe(); if (k == 2) tg = GetTickCount(); } if (!g[k]) continue; memset(&a, 0, sizeof a); a.h = t; a.d.x = dx / d; a.d.y = dy / d; a.def = g[k]; llama(de, funcion("NTPawn", "NTInflictDamage"), &a); if (!vivo(t) || vida(t) < v) return k + 1; } return 0; }
static void pega(BYTE *t) { float v = vida(t); int k = hiere(miPeon(), t); say("  hit %s: %.0f -> %.0f (%d)", nombre(clase(t)), v, vivo(t) ? vida(t) : 0, k); }
static int grande(void) { const char *n = nombre(clase(M.p)); return strstr(n, "Tank") || strstr(n, "Rage") || strstr(n, "Hunter") || strstr(n, "Poison") || strstr(n, "Mundus"); }
static void ataca(int b) { struct { int id, r; DWORD x[8]; } a; int k, na = M.sig ? M.sig : M.n; DWORD t = GetTickCount(); if (!M.h || !na) return; if (t - M.tAt < 520) { M.pulsa = b; M.tPulsa = t; return; } M.pulsa = -1;
  /* the main button chains its attacks one after another; the others go straight to one, and every group brings the next seven */ if (b == 0) { M.cad = t - M.tAt < 1700 ? M.cad + 1 : 0; k = M.cad % na; } else { k = M.grupo * 7 + b; if (k >= M.n) k %= M.n; }
  M.bl = blanco(1300, 0, NULL, 0, NULL); if (M.bl) { V3 p = lugar(M.p), q = lugar(M.bl); float dx = q.x - p.x, dy = q.y - p.y, d = sqrtf(dx * dx + dy * dy); if (d > 1) { M.dx = dx / d; M.dy = dy / d; } ignora(miPeon(), M.bl, 1); ignora(M.bl, miPeon(), 1); }
  { static const char *const F[] = { "m_OverrideCombatTarget", "m_CombatTarget", "m_CombatTargetPawn" }; int i, e; for (i = 0; i < 3; i++) if ((e = desvio("NTAIController", F[i])) > 0) *(BYTE **)(M.c + e) = M.bl ? M.bl : miPeon(); }
  { /* it faces what it hits before moving a finger */ Rot g = giro(M.p); g.p = g.r = 0; g.y = (int)(atan2(M.dy, M.dx) / PI_ * 32768); ponEn(M.p, lugar(M.p), &g); }
  memset(&a, 0, sizeof a); a.id = M.ids[k]; llama(M.h, funcion("DVAICombatHandle", "ForceAction"), &a); say("Attack %d of %d (button %d): %d", k + 1, M.n, b + 1, a.r); M.tAt = t; M.fuerte = b > 0; M.nDado = k < M.sig ? 0 : 99; }
/* The other moves: seven more on the same buttons */
static int nMov, nMovDe; static void grupoM(int d) { int n = (M.n + 5) / 7; if (n < 1) n = 1; M.grupo = (M.grupo + d + n) % n; nMov = M.grupo + 1; nMovDe = n; say("Moves %d of %d", nMov, n); }
static int pulsado(int k) { static BYTE a[256]; int v = (GetAsyncKeyState(k) & 0x8000) != 0, r = v && !a[k]; a[k] = (BYTE)v; return r; }
#ifdef LAB
static int labB_(float *x, float *y); static int labMudo;
#define LAB_MUDO labMudo
#else
#define LAB_MUDO 0
#endif
static void pasoM(void) { static WORD ant; static int gat; float x = 0, y = 0, m; int b = -1, i, foco = GetForegroundWindow() == hw && !abierto && !LAB_MUDO; BYTE *yo_ = miPeon(); V3 q; DWORD t = GetTickCount(); if (!esBicho) return; if (!yo_ || !sigueM() || vida(M.p) <= 0) { sueltaM(); return; }
  { static DWORD tE; if (t - tE > 50) { tE = t; empunha(M.p); } }
  /* some of its moves go through walls: if that leaves it falling into nothing, back to the last place where it stood */ { static BYTE *de; static float zA; static DWORD tZ, tF; q = lugar(M.p); if (de != M.p) { de = M.p; firme = lugar(yo_); hayF = 1; zA = q.z; tZ = tF = t; } if (t - tZ >= 150) { if (fabsf(q.z - zA) < 3) { if (t - tF > 450) firme = q; } else tF = t; zA = q.z; tZ = t; } if (q.z < firme.z - 1300) { int d = desvio("Actor", "Velocity"); if (d > 0) memset(M.p + d, 0, 12); q = firme; q.z += 15; ponEn(M.p, q, NULL); zA = q.z; say("Fallen out of the place: back to where it stood"); } }
  if (!M.lista && t - M.t0 > 1500) { M.lista = 1; asientaM(); }
  if (foco) { static const BYTE T[] = { VK_LBUTTON, VK_RBUTTON, 'F', VK_SPACE, 'E', 'Q', 'R', 'C' }; if (GetAsyncKeyState('W') & 0x8000 || GetAsyncKeyState(VK_UP) & 0x8000) y += 1; if (GetAsyncKeyState('S') & 0x8000 || GetAsyncKeyState(VK_DOWN) & 0x8000) y -= 1; if (GetAsyncKeyState('D') & 0x8000 || GetAsyncKeyState(VK_RIGHT) & 0x8000) x += 1; if (GetAsyncKeyState('A') & 0x8000 || GetAsyncKeyState(VK_LEFT) & 0x8000) x -= 1; for (i = 0; i < 8; i++) if (pulsado(T[i])) b = i; if (pulsado('X') || pulsado(VK_NEXT)) grupoM(1); if (pulsado('Z') || pulsado(VK_PRIOR)) grupoM(-1); }
  if (oGS && padI >= 0 && !abierto) { XINPUT_STATE s; ZeroMemory(&s, sizeof s); if (!oGS(padI, &s)) { static const WORD B[] = { XINPUT_GAMEPAD_Y, XINPUT_GAMEPAD_B, XINPUT_GAMEPAD_X, XINPUT_GAMEPAD_A, XINPUT_GAMEPAD_RIGHT_SHOULDER, XINPUT_GAMEPAD_LEFT_SHOULDER }; WORD n = s.Gamepad.wButtons & ~ant; int g = (s.Gamepad.bRightTrigger > 90) | (s.Gamepad.bLeftTrigger > 90) << 1, h = g & ~gat; float px = s.Gamepad.sThumbLX / 32767.f, py = s.Gamepad.sThumbLY / 32767.f; if (px * px + py * py > .06f) { x = px; y = py; } for (i = 0; i < 6; i++) if (n & B[i]) b = i; if (h & 1) b = 6; if (h & 2) b = 7; if (n & XINPUT_GAMEPAD_DPAD_RIGHT) grupoM(1); if (n & XINPUT_GAMEPAD_DPAD_LEFT) grupoM(-1); ant = s.Gamepad.wButtons; gat = g; } }
#ifdef LAB
  { int k = labB_(&x, &y); if (k >= 0) b = k; }
#endif
  if (t - M.t0 < 400) b = -1; { struct { V3 l; Rot r; DWORD x[8]; } v; struct { int si; V3 v; float m; DWORD x[8]; } a; double w; memset(&v, 0, sizeof v); llama(control(), funcion("PlayerController", "GetPlayerViewPoint"), &v); w = v.r.y / 32768. * PI_; m = sqrtf(x * x + y * y); memset(&a, 0, sizeof a); a.si = 1; if (m > .2f && t - M.tAt > 450) { float c = (float)cos(w), s = (float)sin(w); a.v.x = (c * y - s * x) / m; a.v.y = (s * y + c * x) / m; a.m = m > 1 ? 1 : m; M.dx = a.v.x; M.dy = a.v.y; } llama(M.c, funcion("DVAIController", "OverrideLeftStick"), &a); }
  if (b >= 0) ataca(b); else if (M.pulsa >= 0 && t - M.tAt >= 520) { if (t - M.tPulsa < 700) ataca(M.pulsa); else M.pulsa = -1; }
  /* it closes in on whoever it's going for, the way Dante does, so the blow gets there */
  if (M.bl && vivo(M.bl) && enNivel(M.bl) && vida(M.bl) > 0 && t - M.tAt > 60 && t - M.tAt < 460 && M.nDado < 99) { static DWORD tU; V3 a = lugar(M.p), e = lugar(M.bl); float dx = e.x - a.x, dy = e.y - a.y, d = sqrtf(dx * dx + dy * dy) + .01f, quiero = 150 + ancho_(M.p) * .7f + ancho_(M.bl), paso = (float)(t - tU > 60 ? 16 : t - tU) * 1.5f; tU = t; if (d > quiero && d < 750 + ancho_(M.bl) && fabsf(e.z - a.z) < 260) { if (paso > d - quiero) paso = d - quiero; a.x += dx / d * paso; a.y += dy / d * paso; ponEn(M.p, a, NULL); } }
  /* its blows: whoever comes within reach at any point of the move, once each, twice if it's a long one */
  if (M.nDado < 99 && t - M.tAt > 220 && t - M.tAt < 1500) { BYTE *z[6]; int n, k; blanco((grande() ? 400 : 300) + ancho_(M.p), 1, z, 6, &n); for (i = 0; i < n; i++) { for (k = 0; k < M.nDado && M.dado[k] != z[i]; k++); if (k < M.nDado && (t - M.tDado[k] < 520 || M.tDado[k] - M.tAt > 700)) continue; if (k == M.nDado) { if (M.nDado == 12) continue; M.dado[M.nDado++] = z[i]; } M.tDado[k] = t; pega(z[i]); } }
  /* the player's own body, hidden, goes right in front: the camera looks at the monster, never at what it hits */ q = lugar(M.p); q.x += M.dx * 40; q.y += M.dy * 40; ponEn(yo_, q, NULL); }

/* ---- What the menu asks for: it waits here until everything is loaded ---- */
static volatile LONG pideP = -1, pideE = -1, pideN; static int eDir, eNum; static BYTE *soyEl; static DWORD tPide;
static int falta(int i) { const Per *p = &PER[i]; if (i == 6) return 0; return enDisco(p->paq) ? 0 : dlcDe(p->paq); }
/* A borrowed body: Kat, Phineas and Mundus only fit Vergil's skeleton. Without the DLC there's still the Vergil of the last fight, that everybody has: they use his, the way the monsters do */
static int presta(int i) { return PER[i].k != K_BICHO && PER[i].base == 6 && (i == 6 || i > 8) && !conVD(); }
static int personaje(int i) { const Per *p = &PER[i]; int e = 0, e2 = 2, r = 0, k = p->k, pr = presta(i); BYTE *o, *b = NULL; if (pr && i == 6) { /* Vergil himself: with his Yamato and his moves */ p = &PER[NPER - 1]; k = K_BICHO; pr = 0; }
  if (k == K_BICHO || pr) { static BYTE *nuevo; static DWORD tN; o = trae(p->paq, p->obj, k == K_MALLA ? F_MESH : F_TPL, &e); if (pr) b = trae(PER[NPER - 1].paq, PER[NPER - 1].obj, F_TPL, &e2); if (e == -1 || e2 == -1) return -1; if (!o || (pr && !b)) return 1;
    if (!nuevo || !vivo(nuevo) || !enNivel(nuevo) || GetTickCount() - tN > 3000) { sueltaM(); if (pr) { if (!viste(b, k == K_LOOK ? o : NULL, k == K_MALLA ? o : NULL)) return -2; nuevo = enemigo(b, 0, 0); desviste(); } else nuevo = enemigo(o, 0, 0); tN = GetTickCount(); if (!nuevo) return -2; }
    /* its head can take a moment to arrive */ if (poseeM(nuevo)) { nuevo = NULL; return 2; } if (GetTickCount() - tN < 2500) return 1; { DWORD a[8] = { 0 }; oculta(nuevo, 1); llama(nuevo, funcion("NTPawn", "SetDead"), a); } nuevo = NULL; porque = Q_SITIO; return -2; }
  if (k != K_JUEGA) { b = trae(PER[p->base].paq, PER[p->base].obj, F_TPL, &e2); if (e2 == -1) return -1; } o = trae(p->paq, p->obj, k == K_MALLA ? F_MESH : F_TPL, &e); if (e == -1) return -1; if (!o || (k != K_JUEGA && !b)) return 1; sueltaM(); r = cuerpo(k == K_JUEGA ? o : b, k == K_LOOK ? o : NULL, k == K_MALLA ? o : NULL); return r ? 2 : -2; }
/* With a wall or a window right there, some come out on the other side and fall for ever: they're brought next to the player */
static struct { BYTE *p; DWORD t; } CAE[8]; static int nCAE;
static void caidos(void) { static DWORD tU; DWORD t = GetTickCount(); BYTE *yo_ = miPeon(); int i, d; V3 v; if (!nCAE || t - tU < 200 || !yo_) return; tU = t; v = lugar(esBicho && M.p ? M.p : yo_); for (i = 0; i < nCAE; i++) { BYTE *o = CAE[i].p; float z; if (t - CAE[i].t > 20000 || !vivo(o) || !enNivel(o) || vida(o) <= 0) { CAE[i--] = CAE[--nCAE]; continue; } z = v.z - lugar(o).z; if (z > (t - CAE[i].t < 4000 ? 350 : 900)) { V3 q = v; q.z += 15; if ((d = desvio("Actor", "Velocity")) > 0) memset(o + d, 0, 12); ponEn(o, q, NULL); say("It had fallen: back next to the player"); } } }
static int salen(void) { static const float D[] = { 0, 180, -90, 90 }; int e, i, n = 0; const Per *p = &PER[NJ + pideE]; BYTE *o = trae(p->paq, p->obj, F_TPL, &e); if (!o) return e; for (i = 0; i < eNum; i++) { float g = eDir == 4 ? 360.f * i / eNum : D[eDir] + (i - (eNum - 1) / 2.f) * 28; { BYTE *q = enemigo(o, 420, g); if (q) { n++; if (nCAE == 8) { memmove(CAE, CAE + 1, 7 * sizeof *CAE); nCAE--; } CAE[nCAE].p = q; CAE[nCAE++].t = GetTickCount(); } } }  say("%s: %d of %d", p->obj, n, eNum); return n ? 2 : -2; }

#include "aliados.h"
/* ---- The picture: the game's own art, from the player's disk ---- */
static volatile LONG quiereArte = -1; static struct { volatile LONG i; IDirect3DTexture9 *t; int w, h; DWORD tick; } DA = { -1 }; /* what the game's thread hands over */
static IDirect3DTexture9 *delJuego(BYTE *o) { int d = desvio("Texture", "Resource"); BYTE *r, *h, *t, *v; HMODULE m = NULL; if (d < 0) return NULL; r = *(BYTE **)(o + d); if (!r || !ok(r, 0x20)) return NULL; h = *(BYTE **)(r + 0x14); if (!h || !ok(h - 4, 8)) return NULL; t = *(BYTE **)(h - 4); if (!t || !ok(t, 4)) return NULL; v = *(BYTE **)t; if (!ok(v, 80) || !GetModuleHandleExA(6, (char *)v, &m) || m == (HMODULE)base) return NULL; return IDirect3DTexture9_GetType((IDirect3DTexture9 *)t) == D3DRTYPE_TEXTURE ? (IDirect3DTexture9 *)t : NULL; }
static void buscaArte(void) { int i = quiereArte, e; const Per *p; BYTE *o; IDirect3DTexture9 *t; if (i < 0 || i >= NPER || (DA.i == i && GetTickCount() - DA.tick < 100)) return; p = &PER[i]; if (!p->arte) return; o = trae(p->apaq, p->arte, F_TEX, &e); if (!o) return; t = delJuego(o); if (!t) return; DA.i = -1; DA.w = *(int *)(o + desvio("Texture2D", "SizeX")); DA.h = *(int *)(o + desvio("Texture2D", "SizeY")); DA.t = t; DA.tick = GetTickCount(); InterlockedExchange(&DA.i, i); }

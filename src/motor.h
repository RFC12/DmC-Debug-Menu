/* Acceso al motor de DmC (Unreal Engine 3, 32 bits). Todo se localiza al arrancar y se comprueba antes de usarlo. */
typedef struct { void **d; int n, max; } Arr; typedef struct { wchar_t *s; int n, max; } FStr;
static BYTE *base; static Arr *Objs, *Names; static int nameOff;
#define RVA(x) (base + (x) - 0x400000)
#define OBJ_INDEX 0x20
#define OBJ_OUTER 0x24
#define OBJ_NAME 0x28
#define OBJ_CLASS 0x30
#define SLOT_CONSOLE 0x138
#define SLOT_EXEC 0x12c
static BYTE *find(const char *what, const char *pat) {
  BYTE *hit = NULL; short b[64]; int n = 0, c = 0, i;
  IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
  IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt);
  for (; *pat; ) { if (*pat == ' ') { pat++; continue; } if (*pat == '?') { b[n++] = -1; pat += 2; } else { b[n++] = (short)strtol(pat, (char **)&pat, 16); } }
  for (i = 0; i < nt->FileHeader.NumberOfSections; i++, s++) {
    BYTE *p = base + s->VirtualAddress, *e = p + s->Misc.VirtualSize - n;
    if (!(s->Characteristics & IMAGE_SCN_MEM_EXECUTE)) continue;
    for (; p < e; p++) { int k = 0; if (*p != b[0]) continue; while (k < n && (b[k] < 0 || p[k] == b[k])) k++; if (k == n) { hit = p; c++; } }
  }
  if (c != 1) { say("%s found %d times", what, c); return NULL; }
  return hit;
}
static BYTE *fnCons, *rd0, *rd1;
static int ok(const void *p, SIZE_T n) { MEMORY_BASIC_INFORMATION m; if ((DWORD)p < 0x10000 || !VirtualQuery(p, &m, sizeof m) || m.State != MEM_COMMIT || (m.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return 0; return (BYTE *)p + n <= (BYTE *)m.BaseAddress + m.RegionSize; }
static int tabla(Arr *a) { return a->n > 1000 && a->max >= a->n && a->max < 4000000 && ((DWORD)a->d & 3) == 0 && ok(a->d, a->n * 4); }
/* PlayerController::ConsoleCommand, buscada por su codigo: el juego tiene mas de un ejecutable en Steam */
static int consola(void) { IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew); IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt); int i;
  for (i = 0; i < nt->FileHeader.NumberOfSections; i++, s++) if (!memcmp(s->Name, ".rdata", 7)) { rd0 = base + s->VirtualAddress; rd1 = rd0 + s->Misc.VirtualSize; }
  fnCons = find("console", "6A FF 68 ?? ?? ?? ?? 64 A1 00 00 00 00 50 83 EC 3C 53 55 56 57 A1 ?? ?? ?? ?? 33 C4 50 8D 44 24 50 64 A3 00 00 00 00 89 4C 24 20 33 DB"); return fnCons && rd0; }
static int motor(void) {
  IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew); IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt); int i, k, j;
  for (i = 0; i < nt->FileHeader.NumberOfSections; i++, s++) { BYTE *p = base + s->VirtualAddress, *e = p + s->Misc.VirtualSize - 12; if (memcmp(s->Name, ".data", 6)) continue;
    for (; p < e; p += 4) { Arr *a = (Arr *)p; if (!tabla(a)) continue;
      if (!Names && ok(a->d[0], 40) && ok(a->d[1], 40)) for (k = 4; k <= 24; k += 4) if (!strcmp((char *)a->d[0] + k, "None") && !strcmp((char *)a->d[1] + k, "ByteProperty")) { Names = a; nameOff = k; }
      if (!Objs) { int bien = 0, mal = 0; for (j = 0; j < 400 && !mal; j++) { k = j * (a->n / 400); if (!a->d[k]) continue; if (!ok(a->d[k], 0x40) || *(int *)((BYTE *)a->d[k] + OBJ_INDEX) != k) mal++; else bien++; } if (!mal && bien > 100) Objs = a; } } }
  return Objs && Names;
}
static const char *nom(int i) { return i >= 0 && i < Names->n && Names->d[i] ? (char *)Names->d[i] + nameOff : "?"; }
static const char *nombre(BYTE *o) { return o ? nom(*(int *)(o + OBJ_NAME)) : "-"; }
static BYTE *clase(BYTE *o) { return *(BYTE **)(o + OBJ_CLASS); }
/* El controlador del jugador local: el unico con un jugador (Player) puesto */
static BYTE *control(void) { static BYTE *u; static int ui; int i; void *f = fnCons; if (!Objs || !f) return NULL;
  if (u && ui < Objs->n && Objs->d[ui] == u && *(BYTE **)(u + 0x3c8)) return u; u = NULL;
  for (i = 0; i < Objs->n; i++) { BYTE *o = Objs->d[i]; DWORD *v; if (!o) continue; v = *(DWORD **)o; if ((BYTE *)v < rd0 || (BYTE *)v > rd1 - SLOT_CONSOLE - 4 || (void *)v[SLOT_CONSOLE / 4] != f) continue; if (*(BYTE **)(o + 0x3c8)) { u = o; ui = i; return o; } } return NULL; }
typedef FStr *(__attribute__((thiscall)) *Consola)(BYTE *, FStr *, const FStr *, int);
static int orden(const wchar_t *c, wchar_t *res, int max) { BYTE *pc = control(); FStr r = { 0, 0, 0 }, s; if (!pc) return 0; s.s = (wchar_t *)c; s.n = s.max = (int)wcslen(c) + 1; ((Consola)(*(DWORD **)pc)[SLOT_CONSOLE / 4])(pc, &r, &s, 1); if (res) { res[0] = 0; if (r.s && r.n > 1) lstrcpynW(res, r.s, max); } return 1; }

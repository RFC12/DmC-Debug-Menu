/* Automatic language, from the surest source to the last resort:
   1. The text file the game itself has just opened, recognized by what it says and not by its name. It's right on both Steam versions,
      with language mods and with text files replaced by hand.
   2. The folder of that file, if somebody rewrote its texts.
   3. -language= in the command line.  4. The language of the game in Steam.  5. The language of Steam.  6. Windows.  7. English. */
static const char *const NOMS_LOG[NI] = { "English", "Spanish", "German", "French", "Italian", "Russian", "Portuguese (Brazil)", "Polish", "Dutch", "Japanese" };
static volatile LONG idJuego = -1, idiVa; static int idRango; static const char *idDe = "default";
static const struct { const char *t; int i; } NOMS[] = { { "english", 0 }, { "spanish", 1 }, { "latam", 1 }, { "german", 2 }, { "french", 3 }, { "italian", 4 }, { "russian", 5 }, { "ukrainian", 5 }, { "brazilian", 6 }, { "portuguese", 6 }, { "polish", 7 }, { "dutch", 8 }, { "japanese", 9 },
  { "INT", 0 }, { "ESN", 1 }, { "DEU", 2 }, { "FRA", 3 }, { "ITA", 4 }, { "RUS", 5 }, { "PTB", 6 }, { "POL", 7 }, { "DUT", 8 }, { "JPN", 9 } };
static int porNombre(const char *s, int n) { int i; for (i = 0; i < (int)(sizeof NOMS / sizeof *NOMS); i++) if ((int)strlen(NOMS[i].t) == n && !_strnicmp(s, NOMS[i].t, n)) return NOMS[i].i; return -1; }
/* Value of [section] key in a text file of the game */
static int valor(const wchar_t *t, const char *sec, const char *key, wchar_t *out, int max) { wchar_t s[64], k[64]; const wchar_t *p = t; int n; _snwprintf(s, 64, L"[%hs]", sec); _snwprintf(k, 64, L"%hs=", key); n = (int)wcslen(k);
  while ((p = wcsstr(p, s))) { p += wcslen(s); for (;;) { p = wcschr(p, L'\n'); if (!p) return 0; p++; if (*p == L'[') break; if (!_wcsnicmp(p, k, n)) { int i = 0; p += n; if (*p == L'"') p++; while (*p && *p != L'\r' && *p != L'\n' && *p != L'"' && i < max - 1) out[i++] = *p++; while (i && out[i - 1] == L' ') i--; out[i] = 0; return 1; } } } return 0; }
static int huella(const wchar_t *t) { int i, k, v[NI] = { 0 }, m = 0, hay = 0; wchar_t w[64]; for (k = 0; k < 6; k++) if (valor(t, HUELLA_S[k], HUELLA_K[k], w, 64)) { hay++; for (i = 0; i < NI; i++) v[i] += !wcscmp(w, HUELLA[i][k]); } if (hay < 4) return -2; for (i = 1; i < NI; i++) if (v[i] > v[m]) m = i; return v[m] >= 4 ? m : -1; }
static void ponIdioma(void);
static void texto(HANDLE h, const wchar_t *p) { const wchar_t *n = wcsrchr(p, L'\\'), *m = wcsrchr(p, L'/'), *q, *l = NULL; DWORD z, g = 0; wchar_t *b; int i, r; char c[4]; if (m > n) n = m; if (!n || _wcsnicmp(n + 1, L"GFxUI.", 6)) return;
  for (q = p; *q; q++) if (!_wcsnicmp(q, L"Localization", 12)) l = q + 13; if (!l || n - l != 3) return; for (i = 0; i < 3; i++) c[i] = (char)l[i]; c[3] = 0;
  z = GetFileSize(h, NULL); if (z < 1024 || z > 1 << 23 || !(b = malloc(z + 2))) return; SetFilePointer(h, 0, NULL, FILE_BEGIN); if (!ReadFile(h, b, z, &g, NULL)) g = 0; SetFilePointer(h, 0, NULL, FILE_BEGIN); b[g / 2] = 0; i = g > 2 && b[0] == 0xfeff ? huella(b) : -2; free(b); if (i == -2) return;
  /* the game also opens the English file, as a spare: it only counts if there's no other */
  r = _stricmp(c, "INT") ? 2 : 1; if (r < idRango) return; if (i < 0) { i = porNombre(c, 3); if (i < 0) return; } if (r == idRango && idJuego == i) return; idRango = r; idJuego = i; say("Texts of the game: %s (folder %s)", NOMS_LOG[i], c); ponIdioma(); }
static const wchar_t *video(const wchar_t *p, wchar_t *b);
static HANDLE (WINAPI *oCF)(LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
static HANDLE WINAPI hCF(LPCWSTR p, DWORD a, DWORD s, LPSECURITY_ATTRIBUTES q, DWORD c, DWORD f, HANDLE t) { wchar_t v_[MAX_PATH * 2]; HANDLE h; if (p && !(a & GENERIC_WRITE)) p = video(p, v_); h = oCF(p, a, s, q, c, f, t); if (h != INVALID_HANDLE_VALUE && p && !(a & GENERIC_WRITE) && !(f & FILE_FLAG_OVERLAPPED)) { DWORD e = GetLastError(); texto(h, p); SetLastError(e); } return h; }
/* <library>\steamapps\common\<game>\Binaries\Win32 -> <library>\steamapps\appmanifest_220440.acf */
static int deSteam(void) { wchar_t p[MAX_PATH], *s; char *b, *q, *e; FILE *f; long n; int i, r = -1; GetModuleFileNameW(NULL, p, MAX_PATH); for (i = 0; i < 5; i++) { if (!(s = wcsrchr(p, L'\\'))) return -1; *s = 0; } if (wcslen(p) + 32 > MAX_PATH) return -1; wcscat(p, L"\\appmanifest_220440.acf"); if (!(f = _wfopen(p, L"rb"))) return -1;
  fseek(f, 0, SEEK_END); n = ftell(f); rewind(f); if (n > 0 && n < 1 << 20 && (b = malloc(n + 1))) { n = (long)fread(b, 1, n, f); b[n] = 0; if ((q = strstr(b, "\"UserConfig\"")) && (q = strstr(q, "\"language\"")) && (q = strchr(q + 10, '"')) && (e = strchr(q + 1, '"'))) r = porNombre(q + 1, (int)(e - q - 1)); free(b); } fclose(f); return r; }
static int detecta(void) { int i; const char *c = GetCommandLineA(), *p; HKEY k; char v[64] = ""; DWORD n = sizeof v - 1; if (idJuego >= 0) { idDe = "the game"; return idJuego; }
  for (p = c; *p; p++) if (!_strnicmp(p, "language=", 9)) { const char *q = p + 9; while (isalpha((BYTE)*q)) q++; if ((i = porNombre(p + 9, (int)(q - p - 9))) >= 0) { idDe = "command line"; return i; } }
  if ((i = deSteam()) >= 0) { idDe = "Steam, this game"; return i; }
  if (!RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Valve\\Steam", 0, KEY_READ, &k)) { RegQueryValueExA(k, "Language", 0, 0, (BYTE *)v, &n); RegCloseKey(k); if ((i = porNombre(v, (int)strlen(v))) >= 0) { idDe = "Steam"; return i; } }
  { static const BYTE W[] = { LANG_ENGLISH, 0, LANG_SPANISH, 1, LANG_GERMAN, 2, LANG_FRENCH, 3, LANG_ITALIAN, 4, LANG_RUSSIAN, 5, LANG_PORTUGUESE, 6, LANG_POLISH, 7, LANG_DUTCH, 8, LANG_JAPANESE, 9 }; int w = PRIMARYLANGID(GetUserDefaultUILanguage()); for (i = 0; i < (int)sizeof W; i += 2) if (W[i] == w) { idDe = "Windows"; return W[i + 1]; } } idDe = "default"; return 0; }
static void ponIdioma(void) { static int ult = -1; int i = AJUSTES[0].val ? AJUSTES[0].val - 1 : detecta(); if (AJUSTES[0].val) idDe = "chosen in the menu"; if (i != ult) say("Language of the menu: %s (%s)", NOMS_LOG[i], idDe); ult = i; idiVa = i; }

/* DmC Debug Menu installer. Finds the game through Steam, copies three files and can remove them again. MIT License. */
#define _WIN32_IE 0x0600
#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <wchar.h>
static HINSTANCE yo; static int es; static wchar_t juego[MAX_PATH];
#define T(a, b) (es ? L##b : L##a)
static int hay(const wchar_t *f) { return GetFileAttributesW(f) != INVALID_FILE_ATTRIBUTES; }
static wchar_t *une(const wchar_t *f) { static wchar_t b[4][MAX_PATH]; static int i; i = (i + 1) & 3; _snwprintf(b[i], MAX_PATH, L"%ls\\Binaries\\Win32\\%ls", juego, f); return b[i]; }
static int vale(void) { return juego[0] && hay(une(L"DMC-DevilMayCry.exe")); }
static char *lee(const wchar_t *f, DWORD *n) { HANDLE h = CreateFileW(f, GENERIC_READ, 7, 0, OPEN_EXISTING, 0, 0); char *b; DWORD l; if (h == INVALID_HANDLE_VALUE) return NULL; l = GetFileSize(h, 0); b = malloc(l + 1); if (!b || !ReadFile(h, b, l, n, 0)) { CloseHandle(h); free(b); return NULL; } b[*n] = 0; CloseHandle(h); return b; }
static void busca(void) { wchar_t s[MAX_PATH] = L"", f[MAX_PATH], w[MAX_PATH]; DWORD n = sizeof s; HKEY k; char *t, *p, *e; if (!RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", 0, KEY_READ, &k)) { RegQueryValueExW(k, L"SteamPath", 0, 0, (BYTE *)s, &n); RegCloseKey(k); } if (!*s) return;
  _snwprintf(juego, MAX_PATH, L"%ls\\steamapps\\common\\DmC Devil May Cry", s); if (vale()) return; _snwprintf(f, MAX_PATH, L"%ls\\steamapps\\libraryfolders.vdf", s); t = lee(f, &n); if (!t) { *juego = 0; return; }
  for (p = t; (p = strstr(p, "\"path\"")); ) { char r[MAX_PATH]; int i = 0; p = strchr(p + 6, '"'); if (!p) break; for (e = p + 1; *e && *e != '"' && i < MAX_PATH - 1; e++) { if (*e == '\\' && e[1] == '\\') e++; r[i++] = *e; } r[i] = 0; p = e; MultiByteToWideChar(CP_UTF8, 0, r, -1, w, MAX_PATH); _snwprintf(juego, MAX_PATH, L"%ls\\steamapps\\common\\DmC Devil May Cry", w); if (vale()) { free(t); return; } }
  free(t); *juego = 0; }
static int abierto(void) { HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); PROCESSENTRY32W e; int r = 0; e.dwSize = sizeof e; if (Process32FirstW(s, &e)) do if (!_wcsicmp(e.szExeFile, L"DMC-DevilMayCry.exe")) r = 1; while (Process32NextW(s, &e)); CloseHandle(s); return r; }
static HRESULT CALLBACK enlace(HWND h, UINT m, WPARAM w, LPARAM l, LONG_PTR d) { (void)w; (void)d; if (m == TDN_HYPERLINK_CLICKED) ShellExecuteW(h, L"open", (wchar_t *)l, 0, 0, SW_SHOWNORMAL); return S_OK; }
static int habla(const wchar_t *tit, const wchar_t *txt, const TASKDIALOG_BUTTON *b, int nb, const wchar_t *icono) { TASKDIALOGCONFIG c; int r = 0; ZeroMemory(&c, sizeof c); c.cbSize = sizeof c; c.hInstance = yo; c.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_ENABLE_HYPERLINKS | TDF_SIZE_TO_CONTENT | (nb ? TDF_USE_COMMAND_LINKS : 0); c.pszWindowTitle = L"DmC Debug Menu 1.0"; c.pszMainIcon = icono; c.pszMainInstruction = tit; c.pszContent = txt; c.pButtons = b; c.cButtons = nb; c.dwCommonButtons = nb ? TDCBF_CLOSE_BUTTON : TDCBF_OK_BUTTON; c.pfCallback = enlace; if (FAILED(TaskDialogIndirect(&c, &r, 0, 0))) return 0; return r; }
static void elige(void) { IFileOpenDialog *d; IShellItem *i; wchar_t *p, v[MAX_PATH]; lstrcpyW(v, juego); if (FAILED(CoCreateInstance(&CLSID_FileOpenDialog, 0, CLSCTX_ALL, &IID_IFileOpenDialog, (void **)&d))) return; d->lpVtbl->SetOptions(d, FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM); d->lpVtbl->SetTitle(d, T("Choose the DmC Devil May Cry folder", "Elige la carpeta DmC Devil May Cry"));
  if (SUCCEEDED(d->lpVtbl->Show(d, 0)) && SUCCEEDED(d->lpVtbl->GetResult(d, &i))) { if (SUCCEEDED(i->lpVtbl->GetDisplayName(i, SIGDN_FILESYSPATH, &p))) { int k; lstrcpynW(juego, p, MAX_PATH); CoTaskMemFree(p); for (k = 0; k < 3 && !vale(); k++) { wchar_t *s = wcsrchr(juego, L'\\'); if (!s) break; *s = 0; } if (!vale()) { lstrcpyW(juego, v); habla(T("DmC isn't in that folder", "DmC no está en esa carpeta"), T("Choose the folder that contains Binaries and DevilGame.", "Elige la carpeta que contiene Binaries y DevilGame."), 0, 0, TD_WARNING_ICON); } } i->lpVtbl->Release(i); } d->lpVtbl->Release(d); }
static const void *dato(int id, DWORD *n) { HRSRC h = FindResourceW(yo, MAKEINTRESOURCEW(id), (LPCWSTR)MAKEINTRESOURCEW(10)); *n = SizeofResource(yo, h); return LockResource(LoadResource(yo, h)); }
static int pon(int id, const wchar_t *f) { DWORD n, w = 0; const void *d = dato(id, &n); HANDLE h = CreateFileW(une(f), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0); int r; if (h == INVALID_HANDLE_VALUE) return 0; r = WriteFile(h, d, n, &w, 0) && w == n; CloseHandle(h); return r; }
static int nuestro(void) { DWORD a, b; const void *d = dato(1, &a); char *t = lee(une(L"dinput8.dll"), &b); int r = t && a == b && !memcmp(t, d, a); free(t); return r; }
/* Otro cargador de .asi ya instalado sirve igual: se reconoce por su descripcion y no se toca */
static int cargador(const wchar_t *f) { DWORD x, n = GetFileVersionInfoSizeW(f, &x), k; int r = 0; BYTE *b; if (!n || !(b = malloc(n))) return 0; if (GetFileVersionInfoW(f, 0, n, b)) for (k = 0; k + 22 < n; k += 2) if (!memcmp(b + k, L"ASI Loader", 20)) { r = 1; break; } free(b); return r; }
static int elevado(void) { SID_IDENTIFIER_AUTHORITY a = SECURITY_NT_AUTHORITY; PSID s; BOOL r = 0; if (AllocateAndInitializeSid(&a, 2, 32, 544, 0, 0, 0, 0, 0, 0, &s)) { CheckTokenMembership(0, s, &r); FreeSid(s); } return r; }
static int permiso(const wchar_t *que) { wchar_t me[MAX_PATH], a[MAX_PATH + 16]; if (elevado()) return 0; GetModuleFileNameW(0, me, MAX_PATH); _snwprintf(a, MAX_PATH + 16, L"%ls \"%ls\"", que, juego); return (INT_PTR)ShellExecuteW(0, L"runas", me, a, 0, SW_SHOWNORMAL) > 32; }
static int instala(void) { int otro = hay(une(L"dinput8.dll")) && !nuestro(); 
  if (otro && !cargador(une(L"dinput8.dll"))) { habla(T("Another mod already uses dinput8.dll", "Otro mod ya usa dinput8.dll"), T("I haven't changed anything. Remove that mod or install its version of Ultimate ASI Loader, and try again.", "No cambié nada. Quita ese mod o instala Ultimate ASI Loader en su lugar, y vuelve a intentarlo."), 0, 0, TD_WARNING_ICON); return 0; }
  if (!pon(2, L"DmC-Debug-Menu.asi")) { if (GetLastError() == ERROR_ACCESS_DENIED && permiso(L"/i")) return 0; habla(T("Couldn't write to the game folder", "No pude escribir en la carpeta del juego"), T("Close the game and your antivirus notices, and try again.", "Cierra el juego y revisa los avisos de tu antivirus, y vuelve a intentarlo."), 0, 0, TD_ERROR_ICON); return 0; }
  if ((!hay(une(L"DmC-Debug-Menu.ini")) && !pon(3, L"DmC-Debug-Menu.ini")) || (!otro && !pon(1, L"dinput8.dll"))) { habla(T("Couldn't copy every file", "No pude copiar todos los archivos"), T("Check your antivirus notices and try again.", "Revisa los avisos de tu antivirus y vuelve a intentarlo."), 0, 0, TD_ERROR_ICON); return 0; }
  { TASKDIALOG_BUTTON b[] = { { 10, T("Play now", "Jugar ahora") } }; if (habla(T("Installed", "Instalado"), T("Open the menu in the game with Back + Start (Share + Options, Select + Start) or F1.", "Abre el menú dentro del juego con Select + Start (Share + Options, Back + Start) o F1."), b, 1, TD_INFORMATION_ICON) == 10) ShellExecuteW(0, L"open", L"steam://rungameid/220440", 0, 0, SW_SHOWNORMAL); } return 1; }
static int quita(void) { WIN32_FIND_DATAW f; HANDLE h; int otros = 0; if (!DeleteFileW(une(L"DmC-Debug-Menu.asi")) && GetLastError() == ERROR_ACCESS_DENIED && permiso(L"/u")) return 0; DeleteFileW(une(L"DmC-Debug-Menu.ini")); DeleteFileW(une(L"DmC-Debug-Menu.log"));
  h = FindFirstFileW(une(L"*.asi"), &f); if (h != INVALID_HANDLE_VALUE) { otros = 1; FindClose(h); } if (!otros && nuestro()) DeleteFileW(une(L"dinput8.dll"));
  if (hay(une(L"DmC-Debug-Menu.asi"))) { habla(T("Couldn't remove it", "No pude quitarlo"), T("Close the game and try again.", "Cierra el juego y vuelve a intentarlo."), 0, 0, TD_ERROR_ICON); return 0; }
  habla(T("Removed", "Desinstalado"), hay(une(L"DmC-Debug-Menu backups")) ? T("Your save backups are still in Binaries\\Win32\\DmC-Debug-Menu backups.", "Las copias de tu partida siguen en Binaries\\Win32\\DmC-Debug-Menu backups.") : L"", 0, 0, TD_INFORMATION_ICON); return 1; }
int WINAPI wWinMain(HINSTANCE h, HINSTANCE p, wchar_t *c, int s) { int n, r; wchar_t **a = CommandLineToArgvW(GetCommandLineW(), &n), txt[MAX_PATH + 200]; (void)p; (void)c; (void)s; yo = h; es = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH; CoInitializeEx(0, COINIT_APARTMENTTHREADED);
  if (n > 2) lstrcpynW(juego, a[2], MAX_PATH); if (!vale()) busca();
  for (;;) { int ya = vale() && hay(une(L"DmC-Debug-Menu.asi"));
    if (n > 1 && vale() && !abierto()) { r = a[1][1] == L'u' ? 2 : 1; n = 1; } else { TASKDIALOG_BUTTON b[3]; int k = 0; n = 1;
      if (vale()) { b[k].nButtonID = 11; b[k++].pszButtonText = ya ? T("Install again\nReplaces the files with this version.", "Instalar de nuevo\nReemplaza los archivos por los de esta versión.") : T("Install\nCopies three files. No game file is replaced.", "Instalar\nCopia tres archivos. No reemplaza ninguno del juego."); if (ya) { b[k].nButtonID = 12; b[k++].pszButtonText = T("Uninstall", "Desinstalar"); } }
      b[k].nButtonID = 13; b[k++].pszButtonText = vale() ? T("Choose another folder", "Elegir otra carpeta") : T("Choose the game folder", "Elegir la carpeta del juego");
      _snwprintf(txt, MAX_PATH + 200, vale() ? L"%ls\n\n<a href=\"https://github.com/RFC12/DmC-Debug-Menu\">github.com/RFC12/DmC-Debug-Menu</a>" : T("I couldn't find DmC Devil May Cry through Steam.%ls", "No encontré DmC Devil May Cry a través de Steam.%ls"), vale() ? juego : L"");
      r = habla(ya ? T("DmC Debug Menu is installed", "DmC Debug Menu está instalado") : T("Install DmC Debug Menu", "Instalar DmC Debug Menu"), txt, b, k, MAKEINTRESOURCEW(1)) - 10; }
    if (r == 3) { elige(); continue; } if (r != 1 && r != 2) return 0;
    if (abierto()) { habla(T("Close the game first", "Cierra el juego primero"), T("DmC is running.", "DmC está abierto."), 0, 0, TD_WARNING_ICON); continue; }
    if (r == 1) instala(); else quita(); return 0; } }

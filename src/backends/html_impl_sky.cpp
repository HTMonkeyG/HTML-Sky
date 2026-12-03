// ----------------------------------------------------------------------------
// Game-specified implementation for Sky:CotL of HTML.
// By HTMonkeyG.
// ----------------------------------------------------------------------------

#include <windows.h>
#include <MinHook.h>

#include "htinternal.hpp"
#include "backend.hpp"
#include "utils/hookUtils.hpp"
#include "htmodloader/backends/html_impl_sky.h"
#include "htmodloader/htconfig.h"

#ifdef HTML_USE_IMPL_SKY

#define HTTexts_WndClassW L"TgcMainWindow"
#define HTTexts_WndNameInW L"Sky"
#define HTTexts_WndNameChW L"光·遇"

typedef HWND (WINAPI *PFN_CreateWindowExA)(
  DWORD, LPCSTR, LPCSTR, DWORD, i32, i32, i32, i32, HWND, HMENU, HINSTANCE, LPVOID);
typedef HWND (WINAPI *PFN_CreateWindowExW)(
  DWORD, LPCWSTR, LPCWSTR, DWORD, i32, i32, i32, i32, HWND, HMENU, HINSTANCE, LPVOID);

static PFN_CreateWindowExA fn_CreateWindowExA;
static PFN_CreateWindowExW fn_CreateWindowExW;

i32 HTi_ImplSky_CheckEdition(
  HTGameEdition edition
) {
  HTGameEdition local = HTiGetGameStatus().edition;
  if (
    edition == HT_ImplSky_EditionAll
    && (local == HT_ImplSky_EditionChinese || local == HT_ImplSky_EditionInternation)
  )
    return 1;

  if (edition == local)
    return 1;

  return 0;
}

static i32 checkWindowAndSetupAW(
  HWND hWnd
) {
  wchar_t buffer[32];
  HTGameStatus status;
  HTGameEdition edition = HT_ImplNull_EditionUnknown;

  if (HTiGetGameStatus().window)
    return 0;

  LOG("[ImplSky][INFO] checkWindowAndSetupAW() called for hWnd: 0x%p.\n", hWnd);

  // Get the game edition from window name.
  GetWindowTextW(hWnd, buffer, 32);
  buffer[31] = 0;
  if (!wcscmp(buffer, HTTexts_WndNameChW))
    edition = HT_ImplSky_EditionChinese;
  else if (!wcscmp(buffer, HTTexts_WndNameInW))
    edition = HT_ImplSky_EditionInternation;
  else
    return 0;

  // Check the window's class name.
  GetClassNameW(hWnd, buffer, 32);
  buffer[31] = 0;
  if (wcscmp(buffer, HTTexts_WndClassW))
    return 0;

  // Set game edition and hWnd.
  status.baseAddr = (void *)GetModuleHandleA("Sky.exe");
  status.edition = edition;
  status.pid = GetCurrentProcessId();
  status.window = hWnd;
  HTiSetGameStatus(&status);

  LOG("[ImplSky][INFO] Game status set for hWnd: 0x%p.\n", hWnd);

  // Set edition check function.
  HTiBackendSetEditionCheckFunc((PFN_HTVoidFunction)HTi_ImplSky_CheckEdition);

  // Load mods.
  HTiSetupAll();

  return 1;
}

static HWND WINAPI hook_CreateWindowExA(
  DWORD dwExStyle,
  LPCSTR lpClassName,
  LPCSTR lpWindowName,
  DWORD dwStyle,
  int X,
  int Y,
  int nWidth,
  int nHeight,
  HWND hWndParent,
  HMENU hMenu,
  HINSTANCE hInstance,
  LPVOID lpParam
) {
  HWND result = fn_CreateWindowExA(
    dwExStyle,
    lpClassName,
    lpWindowName,
    dwStyle,
    X,
    Y,
    nWidth,
    nHeight,
    hWndParent,
    hMenu,
    hInstance,
    lpParam);
  DWORD lastError = GetLastError();

  if (!result)
    return result;

  checkWindowAndSetupAW(result);

  SetLastError(lastError);
  return result;
}

static HWND WINAPI hook_CreateWindowExW(
  DWORD dwExStyle,
  LPCWSTR lpClassName,
  LPCWSTR lpWindowName,
  DWORD dwStyle,
  int X,
  int Y,
  int nWidth,
  int nHeight,
  HWND hWndParent,
  HMENU hMenu,
  HINSTANCE hInstance,
  LPVOID lpParam
) {
  HWND result = fn_CreateWindowExW(
    dwExStyle,
    lpClassName,
    lpWindowName,
    dwStyle,
    X,
    Y,
    nWidth,
    nHeight,
    hWndParent,
    hMenu,
    hInstance,
    lpParam);
  DWORD lastError = GetLastError();

  if (!result)
    return result;

  checkWindowAndSetupAW(result);

  SetLastError(lastError);
  return result;
}

// ----------------------------------------------------------------------------
// [SECTION] Backend Implementation
// ----------------------------------------------------------------------------

class HTiSkyGameBackend: public HTiGameBackend {
public:
  // Install hooks on WinAPI functions that we need. Setup procedure is in the
  // detour functions on CreateWindowEx().
  virtual bool Initialize() override {
    MH_STATUS s;
    void *function;

    if (!ExpectProcess())
      return false;

    LOG("[ImplSky][INFO] HTi_ImplSky_Init() called.\n");

    HTiSetGameBackendName(HT_ImplSky_Name);
    HTiSetGameProcessName(HT_ImplSky_ExecutableName);

    s = HTiHookUtils::CreateAndEnable(
      L"user32.dll",
      "CreateWindowExA",
      (void *)hook_CreateWindowExA,
      (void **)&fn_CreateWindowExA,
      &function
    );
    if (s != MH_OK) return false;

    LOG("[ImplSky][INFO] Hooked CreateWindowExA(): 0x%p.\n", function);

    s = HTiHookUtils::CreateAndEnable(
      L"user32.dll",
      "CreateWindowExA",
      (void *)hook_CreateWindowExA,
      (void **)&fn_CreateWindowExA,
      &function
    );
    if (s != MH_OK) return false;

    LOG("[ImplSky][INFO] Hooked CreateWindowExW(): 0x%p.\n", function);

    return true;
  }

  virtual LPCSTR GetTag() const override { return HT_ImplSky_Name; }

  virtual bool ExpectProcess() const override {
    return GetModuleHandleA(HT_ImplSky_ExecutableName);
  }

  virtual bool CheckEdition(HTGameEdition edition) const override {
    return HTi_ImplSky_CheckEdition(edition) != 0;
  }
};

// Self-registers into the static backend list when constructed.
static HTiSkyGameBackend s_skyGameBackend;

#endif

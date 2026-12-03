// ----------------------------------------------------------------------------
// DLL entry point and initializer of HT's Mod Loader.
// ----------------------------------------------------------------------------
#include <windows.h>
#include <ntstatus.h>
#include <stdio.h>
#include "MinHook.h"

#include "proxy/winhttp-proxy.h"
#include "utils/texts.h"
#include "htinternal.hpp"
#include "backend.hpp"
#include "loaderbase.hpp"

static HMODULE hWinHttp;

static DWORD WINAPI onAttach(
  LPVOID lpParam
) {
  (void)lpParam;

  // Enable mods after the menu is created.
  if (WaitForSingleObject(
    HTiGetLoaderBase()->GetEventGuiInit(), 30000) == WAIT_TIMEOUT
  ) {
    // The most annoying error message of hSC Plugin LOL :P
    // This error is considered "NEVER TRIGGERED".
    LOGEF("Gui init timed out after 30 seconds.\n");
    return 0;
  }

  return 0;
}

BOOL APIENTRY DllMain(
  HMODULE hModule,
  DWORD dwReason,
  LPVOID lpReserved
) {
  if (dwReason == DLL_PROCESS_ATTACH) {
    // Build proxy dispatch table.
    hWinHttp = LoadLibraryA("C:\\Windows\\System32\\winhttp.dll");
    // Trigger a crash when failed to load original winhttp.
    if (!hWinHttp) __debugbreak();
    proxy_importFunctions(hWinHttp);

    if (!HTiBackendExpectProcess())
      // Not the correct game process, act as winhttp.dll.
      return TRUE;

    // Initialize the loader base. This creates the paths, the independent
    // heap, the gui init event and the handle/backend barns.
    auto loaderBase = new HTiLoaderBase();
    loaderBase->Initialize(hModule);

    // No log file and console by default.
#ifdef HTML_ENABLE_LOGGER
    HTiInitLogger(L"html-log.log", 0);
#endif
    LOGI("HTML attatched.\n");

    MH_Initialize();

    HTiBackendSetupAll();

    HTiInitLDB();

    CreateThread(
      nullptr, 0, onAttach, (LPVOID)hModule, 0, nullptr);
  } else if (dwReason == DLL_PROCESS_DETACH) {
    // Forcely update all options.
    HTiOptionsUpdate(114514.1919810f);
    HTiDeinitLDB();
    MH_DisableHook(MH_ALL_HOOKS);
    MH_Uninitialize();
    FreeLibrary(hWinHttp);
  }

  return TRUE;
}

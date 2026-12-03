#ifndef __UTILS_HOOKUTILS_HPP__
#define __UTILS_HOOKUTILS_HPP__

#include <MinHook.h>

namespace HTiHookUtils {

inline MH_STATUS Create(
  LPVOID pTarget,
  LPVOID pDetour,
  LPVOID *ppOriginal
) {
  return MH_CreateHook(
    pTarget,
    pDetour,
    ppOriginal
  );
}

inline MH_STATUS Create(
  LPCWSTR pszModule,
  LPCSTR pszProcName,
  LPVOID pDetour,
  LPVOID *ppOriginal,
  LPVOID *ppTarget
) {
  return MH_CreateHookApiEx(
    pszModule,
    pszProcName,
    pDetour,
    ppOriginal,
    ppTarget
  );
}

inline MH_STATUS Remove(
  LPVOID pTarget
) {
  return MH_RemoveHook(pTarget);
}

inline MH_STATUS Enable(
  LPVOID pTarget
) {
  return MH_EnableHook(pTarget);
}

inline MH_STATUS Disable(
  LPVOID pTarget
) {
  return MH_DisableHook(pTarget);
}

inline MH_STATUS CreateAndEnable(
  LPVOID pTarget,
  LPVOID pDetour,
  LPVOID *ppOriginal
) {
  MH_STATUS s;

  s = MH_CreateHook(pTarget, pDetour, ppOriginal);
  if (s != MH_OK) return s;

  return Enable(pTarget);
}

inline MH_STATUS CreateAndEnable(
  LPCWSTR pszModule,
  LPCSTR pszProcName,
  LPVOID pDetour,
  LPVOID *ppOriginal,
  LPVOID *ppTarget
) {
  MH_STATUS s;

  s = Create(pszModule, pszProcName, pDetour, ppOriginal, ppTarget);
  if (s != MH_OK) return s;

  HMODULE hModule = GetModuleHandleW(pszModule);
  if (!hModule)
    return MH_ERROR_MODULE_NOT_FOUND;

  LPVOID pTarget = (LPVOID)GetProcAddress(hModule, pszProcName);
  if (!pTarget)
    return MH_ERROR_FUNCTION_NOT_FOUND;

  return Enable(pTarget);
}

}

#endif

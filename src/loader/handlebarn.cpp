#include <windows.h>
#include "handlebarn.hpp"

// ----------------------------------------------------------------------------
// [SECTION] HTiHandleBarn
// ----------------------------------------------------------------------------

ModManifest *HTiHandleBarn::FindManifest(
  const std::string &packageName
) {
  auto it = m_manifests.find(packageName);
  if (it == m_manifests.end())
    return nullptr;
  return &it->second;
}

const ModManifest *HTiHandleBarn::FindManifest(
  const std::string &packageName
) const {
  auto it = m_manifests.find(packageName);
  if (it == m_manifests.end())
    return nullptr;
  return &it->second;
}

ModRuntime *HTiHandleBarn::FindRuntime(
  HMODULE hModule
) {
  auto it = m_runtimes.find(hModule);
  if (it == m_runtimes.end())
    return nullptr;
  return &it->second;
}

ModManifest &HTiHandleBarn::ManifestFor(
  const std::string &packageName
) {
  return m_manifests[packageName];
}

ModRuntime &HTiHandleBarn::RuntimeFor(
  HMODULE hModule
) {
  return m_runtimes[hModule];
}

bool HTiHandleBarn::RegisterHandle(
  HTHandle handle,
  HTHandleType type
) {
  if (!handle)
    return false;
  if (m_handles.find(handle) != m_handles.end())
    return false;
  m_handles[handle] = type;
  return true;
}

bool HTiHandleBarn::CheckHandleType(
  HTHandle handle,
  HTHandleType type
) const {
  auto it = m_handles.find(handle);
  if (it == m_handles.end())
    return false;
  if (type == HTHandleType_Invalid)
    return true;
  return it->second == type;
}

// ----------------------------------------------------------------------------
// [SECTION] Mod data helpers
// ----------------------------------------------------------------------------

ModRuntime *HTiGetModRuntime(
  HMODULE hModule
) {
  return HTiGetHandleBarn()->FindRuntime(hModule);
}

bool HTiRegisterHandle(
  HTHandle handle,
  HTHandleType type
) {
  return HTiGetHandleBarn()->RegisterHandle(handle, type);
}

bool HTiCheckHandleType(
  HTHandle handle,
  HTHandleType type
) {
  return HTiGetHandleBarn()->CheckHandleType(handle, type);
}

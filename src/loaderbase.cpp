#include <windows.h>
#include "utils/stringutils.hpp"
#include "backend.hpp"
#include "loaderbase.hpp"

// ----------------------------------------------------------------------------
// [SECTION] Helper Functions
// ----------------------------------------------------------------------------

namespace {

std::wstring getModulePathW(HMODULE hModule) {
  std::wstring buf(MAX_PATH, L'\0');
  for (;;) {
    const DWORD n = GetModuleFileNameW(
      hModule, buf.data(), static_cast<DWORD>(buf.size()));
    if (n == 0)
      return {};
    if (n < buf.size()) {
      buf.resize(n);
      return buf;
    }
    buf.resize(buf.size() * 2);
  }
}

bool stripFilenameW(std::wstring &p) {
  const auto pos = p.find_last_of(L"\\/");
  if (pos == std::wstring::npos)
    return false;
  p.resize(pos);
  return true;
};

} // namespace <annoymous>

// ----------------------------------------------------------------------------
// [SECTION] HTiLoaderBase
// ----------------------------------------------------------------------------

static HTiLoaderBase *s_LoaderBase = nullptr;

void HTiLoaderBase::Initialize(
  HMODULE hModuleDll
) {
  // Trigger a crash when LoaderBase is initialized twice.
  if (s_LoaderBase) __debugbreak();
  s_LoaderBase = this;

  m_Alloc();
  m_InitializePaths(hModuleDll);
}

void HTiLoaderBase::m_InitializePaths(
  HMODULE hModuleDll
) {
  m_loaderHandle = hModuleDll;

  std::wstring dllPathW = getModulePathW(hModuleDll);
  std::wstring exePathW = getModulePathW(nullptr);
  if (dllPathW.empty() || exePathW.empty())
    return;

  auto stripFilenameW = [](std::wstring &p) -> bool {
    const auto pos = p.find_last_of(L"\\/");
    if (pos == std::wstring::npos)
      return false;
    p.resize(pos);
    return true;
  };

  if (!stripFilenameW(dllPathW) || !stripFilenameW(exePathW))
    return;

  std::wstring dataPathW   = exePathW  + L"\\htmodloader";
  std::wstring modsPathW   = dataPathW + L"\\mods";
  std::wstring guiIniPathW = dataPathW + L"\\htmlgui.ini";

  m_pathDll      = wcstoansi(dllPathW);
  m_pathGameExe  = wcstoansi(exePathW);
  m_pathData     = wcstoansi(dataPathW);
  m_pathMods     = wcstoansi(modsPathW);

  m_pathDataWide = dataPathW;
  m_pathModsWide = modsPathW;

  m_pathGuiIni   = wcstoutf8(guiIniPathW);

  if (!HTiFsUtils::FolderExists(m_pathDataWide.c_str()))
    CreateDirectoryW(m_pathDataWide.c_str(), nullptr);
  if (!HTiFsUtils::FolderExists(m_pathModsWide.c_str()))
    CreateDirectoryW(m_pathModsWide.c_str(), nullptr);
}

void HTiLoaderBase::m_Alloc() {
  //m_backendBarn = new HTiBackendBarn();
  //m_backendBarn->Initialize();
}

// ----------------------------------------------------------------------------
// [SECTION] HTiLoaderBase Getter
// ----------------------------------------------------------------------------

HTiLoaderBase *HTiGetLoaderBase() {
  return s_LoaderBase;
}

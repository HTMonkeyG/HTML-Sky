#include <windows.h>
#include "utils/stringutils.hpp"
#include "utils/fsutils.hpp"
#include "backend.hpp"
#include "handlebarn.hpp"
#include "loaderbase.hpp"

// ----------------------------------------------------------------------------
// [SECTION] HTiLoaderBase
// ----------------------------------------------------------------------------

static HTiLoaderBase *s_LoaderBase = nullptr;

HTiLoaderBase::~HTiLoaderBase() {
  delete m_backendBarn;
  delete m_handleBarn;

  if (m_eventGuiInit)
    CloseHandle(m_eventGuiInit);
  if (m_heap)
    HeapDestroy(m_heap);

  if (s_LoaderBase == this)
    s_LoaderBase = nullptr;
}

void HTiLoaderBase::Initialize(
  HMODULE hModuleDll
) {
  // Trigger a crash when LoaderBase is initialized twice.
  if (s_LoaderBase) __debugbreak();
  s_LoaderBase = this;

  m_loaderHandle = hModuleDll;
  m_InitializePaths(hModuleDll);
  m_Alloc();
}

void HTiLoaderBase::m_InitializePaths(
  HMODULE hModuleDll
) {
  std::wstring dllPathW = HTiFsUtils::GetModulePathW(hModuleDll);
  std::wstring exePathW = HTiFsUtils::GetModulePathW(nullptr);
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

  if (!HTiFsUtils::FolderExists(m_pathDataWide))
    CreateDirectoryW(m_pathDataWide.c_str(), nullptr);
  if (!HTiFsUtils::FolderExists(m_pathModsWide))
    CreateDirectoryW(m_pathModsWide.c_str(), nullptr);
}

void HTiLoaderBase::m_Alloc() {
  // Create the independent heap used by HTMemAlloc().
  m_heap = HeapCreate(0, 0, 0);
  // The gui init event is set by HTiBackendGLInitComplete().
  m_eventGuiInit = CreateEventA(nullptr, FALSE, FALSE, nullptr);

  // Mod data is owned by the handle barn, backends by the backend barn.
  m_handleBarn = new HTiHandleBarn();
  m_backendBarn = new HTiBackendBarn();
  m_backendBarn->Initialize();
}

// ----------------------------------------------------------------------------
// [SECTION] HTiLoaderBase Getter
// ----------------------------------------------------------------------------

HTiLoaderBase *HTiGetLoaderBase() {
  return s_LoaderBase;
}

#ifndef __LOADERBASE_HPP__
#define __LOADERBASE_HPP__

#include <string>
#include <windows.h>
#include "htinternal.hpp"
#include "backend.hpp"

class HTiLoaderBase {
public:
  ~HTiLoaderBase() = default;
  HTiLoaderBase() = default;
  HTiLoaderBase(HTiLoaderBase &&) = default;
  HTiLoaderBase(const HTiLoaderBase &) = delete;
  HTiLoaderBase &operator=(const HTiLoaderBase &) = delete;

  inline std::string GetPathDll() const { return m_pathDll; }
  inline std::string GetPathGameExe() const { return m_pathGameExe; }
  inline std::wstring GetPathData() const { return m_pathDataWide; }
  inline std::wstring GetPathMods() const { return m_pathModsWide; }

  inline HTGameStatus &GameStatus() { return m_gameStatus; }

  void Initialize(HMODULE hModuleDll);

private:
  void m_InitializePaths(HMODULE hModuleDll);
  void m_Alloc();

private:
  // - Basic Info

  // Game basic informations.
  HTGameStatus m_gameStatus = {0};
  // Mod loader dll handle.
  HMODULE m_loaderHandle = nullptr;
  // Independent heap.
  HANDLE m_heap = nullptr;
  // This event is set when the gui is completely inited and begins rendering.
  HANDLE m_eventGuiInit = nullptr;

  // - ANSI Paths

  // The folder path where the DLL is located.
  std::string m_pathDll = "";
  // The folder path where the game executable is located. In most cases the
  // same as gPathDll.
  std::string m_pathGameExe = "";
  // Path to the HTML data folder.
  std::string m_pathData = "";
  // Path to the mods folder.
  std::string m_pathMods = "";

  // - UTF-16LE Paths

  // Path to the data folder, in wide char.
  std::wstring m_pathDataWide = L"";
  // Path to the mods folder, in wide char.
  std::wstring m_pathModsWide = L"";

  // - UTF-8 Paths

  // Path to ImGui .ini file. This string is formatted in UTF-8.
  std::string m_pathGuiIni = "";

  // - Loader Objects

  HTiBackendBarn *m_backendBarn = nullptr;
};

HTiLoaderBase *HTiGetLoaderBase();

#endif

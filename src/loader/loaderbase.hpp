#ifndef __LOADERBASE_HPP__
#define __LOADERBASE_HPP__

#include <string>
#include <windows.h>
#include "htmodloader/htmodloader.h"

class HTiBackendBarn;
class HTiHandleBarn;

struct LoaderPaths {
  // - ANSI Paths

  // The folder path where the DLL is located.
  std::string folderLoader = "";
  // The folder path where the game executable is located. In most cases the
  // same as gPathDll.
  std::string folderGame = "";
  // Path to the HTML data folder.
  std::string folderData = "";
  // Path to the mods folder.
  std::string folderMods = "";

  // - UTF-16LE Paths

  // Path to the data folder, in wide char.
  std::wstring folderDataWide = L"";
  // Path to the mods folder, in wide char.
  std::wstring folderModsWide = L"";

  // - UTF-8 Paths

  // Path to ImGui .ini file. This string is formatted in UTF-8.
  std::string pathGuiIni = "";
};

class HTiLoaderBase {
public:
  HTiLoaderBase() = default;
  ~HTiLoaderBase();
  HTiLoaderBase(HTiLoaderBase &&) = default;
  HTiLoaderBase(const HTiLoaderBase &) = delete;
  HTiLoaderBase &operator=(const HTiLoaderBase &) = delete;

  inline std::string GetPathDll() const { return m_pathDll; }
  inline std::string GetPathGameExe() const { return m_pathGameExe; }
  inline std::string GetPathDataAnsi() const { return m_pathData; }
  inline std::string GetPathModsAnsi() const { return m_pathMods; }
  inline std::wstring GetPathData() const { return m_pathDataWide; }
  inline std::wstring GetPathMods() const { return m_pathModsWide; }
  // Returns a reference because ImGui keeps the pointer to the .ini file.
  inline const std::string &GetPathGuiIni() const { return m_pathGuiIni; }

  inline const LoaderPaths &GetPaths() const { return m_paths; }

  inline HMODULE GetLoaderHandle() const { return m_loaderHandle; }
  inline HANDLE GetHeap() const { return m_heap; }
  inline HANDLE GetEventGuiInit() const { return m_eventGuiInit; }

  inline HTGameStatus &GameStatus() { return m_gameStatus; }

  inline HTiBackendBarn *GetBackendBarn() const { return m_backendBarn; }
  inline HTiHandleBarn *GetHandleBarn() const { return m_handleBarn; }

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

  LoaderPaths m_paths = {};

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
  HTiHandleBarn *m_handleBarn = nullptr;
};

HTiLoaderBase *HTiGetLoaderBase();

#endif

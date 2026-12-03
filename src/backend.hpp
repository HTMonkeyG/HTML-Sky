#ifndef __BACKEND_HPP__
#define __BACKEND_HPP__

#include <string>
#include <unordered_map>
#include <vector>
#include <windows.h>
#include "htmodloader/htmodloader.h"
#include "htinternal.hpp"
#include "loaderbase.hpp"
#include "utils/stringutils.hpp"

class HTiGLBackend;
class HTiGameBackend;

class HTiBackend {
public:
  // Returns the head of the static backend list.
  static HTiBackend *&m_List() {
    static HTiBackend *head = nullptr;
    return head;
  }

  // Every backend is prepended to a static linked list when it is
  // constructed, so backends register themselves without an explicit
  // registration call.
  HTiBackend();

  HTiBackend(const HTiBackend &) = delete;
  HTiBackend &operator=(const HTiBackend &) = delete;

  inline HTiBackend *GetPrev() const { return m_prev; }

  virtual ~HTiBackend() = default;

  virtual bool Initialize() = 0;

  // Get the type of the backend.
  virtual HTiGLBackend *AsGL() = 0;
  virtual HTiGameBackend *AsGame() = 0;

  // Returns the name of the backend.
  virtual LPCSTR GetTag() const = 0;

private:
  HTiBackend *m_prev = nullptr;
};

class HTiGLBackend: public HTiBackend {
public:
  HTiGLBackend() = default;
  virtual ~HTiGLBackend() = default;
  virtual bool Initialize() = 0;

  inline virtual HTiGLBackend *AsGL() override { return this; }
  inline virtual HTiGameBackend *AsGame() override { return nullptr; }

  virtual void TrySetupImGui() = 0;
};

class HTiGameBackend: public HTiBackend {
public:
  HTiGameBackend() = default;
  virtual ~HTiGameBackend() = default;
  virtual bool Initialize() = 0;

  inline virtual HTiGLBackend *AsGL() override { return nullptr; }
  inline virtual HTiGameBackend *AsGame() override { return this; }

  // Returns true when the executable (.exe) is avaliable.
  virtual bool ExpectProcess() const = 0;

  // Returns true when the mod's edition is compatible.
  virtual bool CheckEdition(HTGameEdition edition) const = 0;
};

class HTiBackendBarn {
public:
  // Signature of the edition check callback registered by a game backend.
  using EditionCheckFunc = int (*)(HTGameEdition);

  HTiBackendBarn();
  ~HTiBackendBarn();

  HTiBackendBarn(HTiBackendBarn &&) = delete;
  HTiBackendBarn(const HTiBackendBarn &) = delete;
  HTiBackendBarn &operator=(const HTiBackendBarn &) = delete;

  // Register all built-in backends compiled into the loader.
  void Initialize();

  // Initialize every registered backend. Returns true when at least one
  // backend was initialized successfully.
  bool SetupAll();

  // Returns true when any game backend expects the current process.
  bool ExpectProcess();

  inline HTiBackend *GetActiveGLBackend() const { return m_activeGL; }
  inline HTiBackend *GetActiveGameBackend() const { return m_activeGame; }

  void SetActiveGLBackend(HTiBackend *bk);
  void SetActiveGameBackend(HTiBackend *bk);

  inline const std::string &GetGLBackendName() const { return m_glBackendName; }
  inline const std::string &GetGameBackendName() const { return m_gameBackendName; }
  inline const std::wstring &GetGameProcessName() const { return m_gameProcessName; }

  // Set the name of the currently active backend. The matching registered
  // backend is marked as active.
  void SetGLBackendName(const char *name);
  void SetGameBackendName(const char *name);
  void SetGameProcessName(const std::wstring &name);

  // Check if a mod with the given edition flag is compatible with the game.
  bool CheckEdition(HTGameEdition edition) const;
  void SetEditionCheckFunc(EditionCheckFunc func);

  // Enter the critical section that protects the ImGui backend initialization.
  // Returns true when ImGui still requires a backend to be set up.
  bool GLBackendEnterCritical();
  void GLBackendLeaveCritical();

private:
  HTiBackend *m_FindBackend(const char *tag) const;
  void m_Register(HTiBackend *bk);

private:
  std::unordered_map<std::string, HTiBackend *> m_backends = {};
  std::vector<HTiBackend *> m_order = {};
  HTiBackend *m_activeGL = nullptr;
  HTiBackend *m_activeGame = nullptr;

  std::string m_glBackendName = "";
  std::string m_gameBackendName = "";
  std::wstring m_gameProcessName = L"";

  EditionCheckFunc m_editionCheck = nullptr;

  CRITICAL_SECTION m_graphicInitMutex;
};

// ----------------------------------------------------------------------------
// [SECTION] Backend Interface Functions
// ----------------------------------------------------------------------------

// TODO(HTMonkeyG): These functions are reserved only as a temporary measure
// during refactoring and must be removed after refactoring.

inline int HTiBackendGLEnterCritical() {
  return HTiGetLoaderBase()->GetBackendBarn()->GLBackendEnterCritical();
}

inline int HTiBackendGLLeaveCritical() {
  HTiGetLoaderBase()->GetBackendBarn()->GLBackendLeaveCritical();
  return 1;
}

inline int HTiBackendGLInitComplete() {
  SetEvent(HTiGetLoaderBase()->GetEventGuiInit());
  // Enable all mods after the gui begins rendering.
  HTiEnableMods();
  return 1;
}

inline int HTiBackendCheckEdition(
  HTGameEdition edition
) {
  if ((u32)edition == (u32)HT_ImplNull_EditionAll)
    return 1;

  return HTiGetLoaderBase()->GetBackendBarn()->CheckEdition(edition);
}

inline int HTiBackendSetEditionCheckFunc(
  PFN_HTVoidFunction func
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetEditionCheckFunc(
    (HTiBackendBarn::EditionCheckFunc)func);
  return 1;
}

inline int HTiSetGLBackendName(
  LPCSTR gl
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetGLBackendName(gl);
  return 1;
}

inline int HTiSetGameBackendName(
  LPCSTR game
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetGameBackendName(game);
  return 1;
}

inline int HTiSetGameProcessName(
  LPCSTR name
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetGameProcessName(utf8towcs(name));
  return 1;
}

inline int HTiSetGameProcessName(
  LPCWSTR name
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetGameProcessName(
    name ? name : L"");
  return 1;
}

inline int HTiBackendExpectProcess() {
  int success = 0;

  // This function is called before the loader base is created, so it must not
  // depend on the backend barn. The static backend list is ready after the
  // static initializers have run.
  for (HTiBackend *bk = HTiBackend::m_List(); bk; bk = bk->GetPrev()) {
    HTiGameBackend *game = bk->AsGame();
    if (game && game->ExpectProcess())
      success = 1;
  }

  return success;
}

inline int HTiBackendSetupAll() {
  return HTiGetLoaderBase()->GetBackendBarn()->SetupAll() ? 1 : 0;
}

#endif

#ifndef __BACKEND_HPP__
#define __BACKEND_HPP__

#include <string>
#include <unordered_map>
#include <vector>
#include <windows.h>
#include "htmodloader/htmodloader.h"

class HTiGLBackend;
class HTiGameBackend;

class HTiBackend {
public:
  // Every backend is prepended to a static linked list when it is
  // constructed, so backends register themselves without an explicit
  // registration call.
  HTiBackend();
  virtual ~HTiBackend();

  HTiBackend(const HTiBackend &) = delete;
  HTiBackend &operator=(const HTiBackend &) = delete;

  // Returns the head of the static backend list.
  static HTiBackend *&m_List() {
    static HTiBackend *head = nullptr;
    return head;
  }

  inline HTiBackend *GetPrev() const { return m_prev; }

  virtual void Initialize() = 0;
  virtual void Terminate() = 0;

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
  virtual void Initialize() = 0;
  virtual void Terminate() = 0;

  inline virtual HTiGLBackend *AsGL() override { return this; }
  inline virtual HTiGameBackend *AsGame() override { return nullptr; }

  virtual void TrySetupImGui() = 0;
};

class HTiGameBackend: public HTiBackend {
public:
  HTiGameBackend() = default;
  virtual ~HTiGameBackend() = default;
  virtual void Initialize() = 0;
  virtual void Terminate() = 0;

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
  // Terminate and unregister all backends.
  void Terminate();

  void Register(HTiBackend *bk);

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

#endif

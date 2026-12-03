#ifndef __BACKEND_HPP__
#define __BACKEND_HPP__

#include <string>
#include <unordered_map>
#include <windows.h>
#include "htmodloader/htmodloader.h"

class HTiGLBackend;
class HTiGameBackend;

class HTiBackend {
public:
  HTiBackend() = default;
  virtual ~HTiBackend() = default;
  virtual void Initialize() = 0;
  virtual void Terminate() = 0;

  // Get the type of the backend.
  virtual HTiGLBackend *AsGL() = 0;
  virtual HTiGameBackend *AsGame() = 0;

  // Returns the name of the backend.
  virtual LPCSTR GetTag() const = 0;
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
  HTiBackendBarn();
  ~HTiBackendBarn();

  void Register(HTiBackend *bk);

  void Initialize();
  void Terminate();

  inline HTiBackend *GetActiveGLBackend() const { return m_activeGL; }
  inline HTiBackend *GetActiveGameBackend() const;

  void SetActiveGLBackend(HTiBackend *bk);
  void SetActiveGameBackend(HTiBackend *bk);

  bool GLBackendEnterCritical();
  void GLBackendLeaveCritical();

private:
  std::unordered_map<std::string, HTiBackend *> m_backends = {};
  HTiBackend *m_activeGL = nullptr;
  HTiBackend *m_activeGame = nullptr;

  CRITICAL_SECTION m_graphicInitMutex;
};

#endif

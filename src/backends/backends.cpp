// ----------------------------------------------------------------------------
// Backend dispatcher.
//
// Every backend enabled at compile time is wrapped into a HTiBackend subclass.
// A subclass object prepends itself to HTiBackend's static list when it is
// constructed; HTiBackendBarn collects the list when it initializes.
// ----------------------------------------------------------------------------
#include <windows.h>
#include "imgui.h"

#include "htinternal.hpp"
#include "backend.hpp"
#include "loaderbase.hpp"
#include "htmodloader/htconfig.h"
#include "htmodloader/backends/html_impl_sky.h"
#include "htmodloader/backends/html_impl_mcbe.h"
#include "htmodloader/backends/html_impl_vklayer.h"
#include "htmodloader/backends/html_impl_opengl3.h"

// ----------------------------------------------------------------------------
// [SECTION] Backend entry points.
// ----------------------------------------------------------------------------

#ifdef HTML_USE_IMPL_SKY
extern int HTi_ImplSky_Init();
extern int HTi_ImplSky_ExpectProcess();
extern int HTi_ImplSky_CheckEdition(HTGameEdition edition);
#endif

#ifdef HTML_USE_IMPL_MCBE
extern int HTi_ImplMCBE_Init();
extern int HTi_ImplMCBE_ExpectProcess();
extern int HTi_ImplMCBE_CheckEdition(HTGameEdition edition);
#endif

#ifdef HTML_USE_IMPL_VKLAYER
extern int HTi_ImplVkLayer_Init();
#endif

#ifdef HTML_USE_IMPL_OPENGL3
extern int HTi_ImplOpenGL3_Init();
extern int HTi_ImplOpenGL3_Shutdown();
#endif

// ----------------------------------------------------------------------------
// [SECTION] Backend implementations.
// ----------------------------------------------------------------------------

namespace {

#ifdef HTML_USE_IMPL_SKY

class HTiSkyGameBackend: public HTiGameBackend {
public:
  void Initialize() override { (void)HTi_ImplSky_Init(); }
  void Terminate() override {}

  LPCSTR GetTag() const override { return HT_ImplSky_Name; }

  bool ExpectProcess() const override {
    return HTi_ImplSky_ExpectProcess() != 0;
  }

  bool CheckEdition(HTGameEdition edition) const override {
    return HTi_ImplSky_CheckEdition(edition) != 0;
  }
};

// Self-registers into the static backend list when constructed.
static HTiSkyGameBackend s_skyGameBackend;

#endif // HTML_USE_IMPL_SKY

#ifdef HTML_USE_IMPL_MCBE

class HTiMCBEGameBackend: public HTiGameBackend {
public:
  void Initialize() override { (void)HTi_ImplMCBE_Init(); }
  void Terminate() override {}

  LPCSTR GetTag() const override { return HT_ImplMCBE_Name; }

  bool ExpectProcess() const override {
    return HTi_ImplMCBE_ExpectProcess() != 0;
  }

  bool CheckEdition(HTGameEdition edition) const override {
    return HTi_ImplMCBE_CheckEdition(edition) != 0;
  }
};

// Self-registers into the static backend list when constructed.
static HTiMCBEGameBackend s_mcbeGameBackend;

#endif // HTML_USE_IMPL_MCBE

#ifdef HTML_USE_IMPL_VKLAYER

class HTiVkLayerBackend: public HTiGLBackend {
public:
  void Initialize() override { (void)HTi_ImplVkLayer_Init(); }
  void Terminate() override {}

  LPCSTR GetTag() const override { return HT_ImplVkLayer_Name; }

  // The Vulkan layer initializes ImGui from its present hook.
  void TrySetupImGui() override {}
};

// Self-registers into the static backend list when constructed.
static HTiVkLayerBackend s_vkLayerBackend;

#endif // HTML_USE_IMPL_VKLAYER

#ifdef HTML_USE_IMPL_OPENGL3

class HTiOpenGL3Backend: public HTiGLBackend {
public:
  void Initialize() override { (void)HTi_ImplOpenGL3_Init(); }
  void Terminate() override { (void)HTi_ImplOpenGL3_Shutdown(); }

  LPCSTR GetTag() const override { return HT_ImplOpenGL3_Name; }

  // The OpenGL3 backend initializes ImGui from its present hook.
  void TrySetupImGui() override {}
};

// Self-registers into the static backend list when constructed.
static HTiOpenGL3Backend s_openGL3Backend;

#endif // HTML_USE_IMPL_OPENGL3

} // namespace <anonymous>

// ----------------------------------------------------------------------------
// [SECTION] Backend interface.
// ----------------------------------------------------------------------------

int HTiBackendGLEnterCritical() {
  return HTiGetLoaderBase()->GetBackendBarn()->GLBackendEnterCritical();
}

int HTiBackendGLLeaveCritical() {
  HTiGetLoaderBase()->GetBackendBarn()->GLBackendLeaveCritical();
  return 1;
}

int HTiBackendGLInitComplete() {
  SetEvent(HTiGetLoaderBase()->GetEventGuiInit());
  // Enable all mods after the gui begins rendering.
  HTiEnableMods();
  return 1;
}

int HTiBackendCheckEdition(
  HTGameEdition edition
) {
  if ((u32)edition == (u32)HT_ImplNull_EditionAll)
    return 1;

  return HTiGetLoaderBase()->GetBackendBarn()->CheckEdition(edition);
}

int HTiBackendSetEditionCheckFunc(
  PFN_HTVoidFunction func
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetEditionCheckFunc(
    (HTiBackendBarn::EditionCheckFunc)func);
  return 1;
}

int HTiSetGLBackendName(
  const char *gl
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetGLBackendName(gl);
  return 1;
}

int HTiSetGameBackendName(
  const char *game
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetGameBackendName(game);
  return 1;
}

int HTiSetGameProcessName(
  const char *name
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetGameProcessName(
    HTiUtf8ToWstring(name));
  return 1;
}

int HTiSetGameProcessName(
  const wchar_t *name
) {
  HTiGetLoaderBase()->GetBackendBarn()->SetGameProcessName(
    name ? name : L"");
  return 1;
}

int HTiBackendExpectProcess() {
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

int HTiBackendSetupAll() {
  return HTiGetLoaderBase()->GetBackendBarn()->SetupAll() ? 1 : 0;
}

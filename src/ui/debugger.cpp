// ----------------------------------------------------------------------------
// Debugging data display of HTModLoader.
// ----------------------------------------------------------------------------

#include "htmodloader/htconfig.h"
#include "htinternal.hpp"
#include "handlebarn.hpp"

#ifdef HTML_ENABLE_DEBUGGER

// Show active backend and basic information.
static void renderBackendData() {
  HTGameStatus &status = HTiGetGameStatus();

  ImGui::BulletText("GL Backend: %s", HTiGetGLBackendName().c_str());
  ImGui::BulletText("Game Backend: %s", HTiGetGameBackendName().c_str());
  ImGui::BulletText("Game id: %d", status.edition);
  ImGui::BulletText("HWND: 0x%p", status.window);
  ImGui::BulletText("Executable file: <%ls>.%p", HTiGetGameProcessName().c_str(), status.baseAddr);
}

// Show scanned mods.
static void renderMods() {
  static const char *statusName[] = {
    "Ok",
    "Disabled",
    "MissingDep",
    "MismatchDep",
    "CycleDep",
    "RemoveByDep",
    "DllErr"
  };

  HTiHandleBarn::ManifestMap &manifests = HTiGetHandleBarn()->Manifests();
  for (auto &it: manifests) {
    auto &mod = it.second;

    ImGui::Separator();
    ImGui::Text(it.first.c_str());
    ImGui::BulletText("Dll folder: %ls", mod.paths.folder.c_str());
    ImGui::BulletText("Dll path: %ls", mod.paths.dll.c_str());
    ImGui::BulletText("Version: %s", mod.meta.version.write().c_str());

    if (mod.gameEditionFlags == (i32)HT_ImplNull_EditionAll)
      ImGui::BulletText("Compatible game id: <Any>");
    else
      ImGui::BulletText("Compatible game id: %d", mod.gameEditionFlags);

    ImGui::BulletText("Status: %s", statusName[mod.status]);

    if (mod.runtime)
      ImGui::BulletText("HMODULE: 0x%p", mod.runtime->handle);
    else
      ImGui::BulletText("HMODULE: <NULL>");
  }
}

// Show all created hooks.
static void renderHooks() {
  HTiHandleBarn::RuntimeMap &runtimes = HTiGetHandleBarn()->Runtimes();
  for (auto &it: runtimes) {
    if (!ImGui::TreeNode(
      it.second.manifest->meta.packageName.c_str()
    ))
      continue;

    std::vector<ModHook *> hooks = HTiAsmHookFindFor(
      it.first);

    for (auto &hook: hooks) {
      ImGui::Separator();
      ImGui::Text(hook->name.c_str());
      ImGui::BulletText("Addr: 0x%p", hook->intent);
      ImGui::BulletText("Detour: 0x%p", hook->detour);
      ImGui::BulletText("Status: %s", hook->isEnabled ? "<ENABLED>" : "<DISABLED>");
    }

    ImGui::TreePop();
  }
}

void HTiRenderDebugger() {
  if (ImGui::CollapsingHeader("Backend"))
    renderBackendData();
  if (ImGui::CollapsingHeader("Mods"))
    renderMods();
  if (ImGui::CollapsingHeader("Hooks"))
    renderHooks();
}

#endif

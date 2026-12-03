#include <windows.h>
#include <imgui.h>
#include "utils/assert.hpp"
#include "backend.hpp"

HTiBackendBarn::HTiBackendBarn() {
  InitializeCriticalSection(&m_graphicInitMutex);
}

HTiBackendBarn::~HTiBackendBarn() {
  DeleteCriticalSection(&m_graphicInitMutex);
}

void HTiBackendBarn::Register(
  HTiBackend *bk
) {
  HTiAssert(bk);
  m_backends.emplace(bk->GetTag(), bk);
}

bool HTiBackendBarn::GLBackendEnterCritical() {
  EnterCriticalSection(&m_graphicInitMutex);
  return !ImGui::GetIO().BackendRendererUserData;
}

void HTiBackendBarn::GLBackendLeaveCritical() {
  LeaveCriticalSection(&m_graphicInitMutex);
}

static HTiBackendBarn *g_backendBarn = nullptr;

HTiBackendBarn *GetBackendBarn() {
  return g_backendBarn;
}

#include <windows.h>
#include <imgui.h>
#include "utils/assert.hpp"
#include "backend.hpp"

// ----------------------------------------------------------------------------
// [SECTION] HTiBackend
// ----------------------------------------------------------------------------

HTiBackend::HTiBackend() {
  // Prepend this backend to the static list.
  m_prev = m_List();
  m_List() = this;
}

HTiBackend::~HTiBackend() {
  // Unlink this backend so the list never points to a destroyed object.
  for (HTiBackend **p = &m_List(); *p; p = &(*p)->m_prev) {
    if (*p == this) {
      *p = m_prev;
      break;
    }
  }
}

// ----------------------------------------------------------------------------
// [SECTION] HTiBackendBarn
// ----------------------------------------------------------------------------

HTiBackendBarn::HTiBackendBarn() {
  InitializeCriticalSection(&m_graphicInitMutex);
}

HTiBackendBarn::~HTiBackendBarn() {
  DeleteCriticalSection(&m_graphicInitMutex);
}

void HTiBackendBarn::Initialize() {
  // Backends register themselves into the static list when they are
  // constructed, so we only need to walk the list here.
  for (HTiBackend *bk = HTiBackend::m_List(); bk; bk = bk->GetPrev())
    Register(bk);
}

void HTiBackendBarn::Terminate() {
  for (HTiBackend *bk: m_order) {
    if (bk)
      bk->Terminate();
  }

  m_backends.clear();
  m_order.clear();
  m_activeGL = nullptr;
  m_activeGame = nullptr;
  m_glBackendName.clear();
  m_gameBackendName.clear();
  m_gameProcessName.clear();
  m_editionCheck = nullptr;
}

void HTiBackendBarn::Register(
  HTiBackend *bk
) {
  HTiAssert(bk);
  if (!bk || !bk->GetTag())
    return;
  m_backends.emplace(bk->GetTag(), bk);
  m_order.push_back(bk);
}

bool HTiBackendBarn::SetupAll() {
  bool success = false;

  for (HTiBackend *bk: m_order) {
    if (!bk)
      continue;
    bk->Initialize();
    success = true;
  }

  return success;
}

bool HTiBackendBarn::ExpectProcess() {
  bool success = false;

  for (HTiBackend *bk: m_order) {
    HTiGameBackend *game = bk ? bk->AsGame() : nullptr;
    if (game && game->ExpectProcess())
      success = true;
  }

  return success;
}

void HTiBackendBarn::SetActiveGLBackend(
  HTiBackend *bk
) {
  m_activeGL = bk;
}

void HTiBackendBarn::SetActiveGameBackend(
  HTiBackend *bk
) {
  m_activeGame = bk;
}

void HTiBackendBarn::SetGLBackendName(
  const char *name
) {
  if (!name)
    return;
  m_glBackendName = name;
  SetActiveGLBackend(m_FindBackend(name));
}

void HTiBackendBarn::SetGameBackendName(
  const char *name
) {
  if (!name)
    return;
  m_gameBackendName = name;
  SetActiveGameBackend(m_FindBackend(name));
}

void HTiBackendBarn::SetGameProcessName(
  const std::wstring &name
) {
  m_gameProcessName = name;
}

bool HTiBackendBarn::CheckEdition(
  HTGameEdition edition
) const {
  if (m_editionCheck)
    return m_editionCheck(edition) != 0;
  if (m_activeGame && m_activeGame->AsGame())
    return m_activeGame->AsGame()->CheckEdition(edition);
  return false;
}

void HTiBackendBarn::SetEditionCheckFunc(
  EditionCheckFunc func
) {
  m_editionCheck = func;
}

bool HTiBackendBarn::GLBackendEnterCritical() {
  EnterCriticalSection(&m_graphicInitMutex);
  return !ImGui::GetIO().BackendRendererUserData;
}

void HTiBackendBarn::GLBackendLeaveCritical() {
  LeaveCriticalSection(&m_graphicInitMutex);
}

HTiBackend *HTiBackendBarn::m_FindBackend(
  const char *tag
) const {
  if (!tag)
    return nullptr;
  auto it = m_backends.find(tag);
  if (it == m_backends.end())
    return nullptr;
  return it->second;
}

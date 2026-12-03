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
    m_Register(bk);
}

void HTiBackendBarn::m_Register(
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
    if (bk->Initialize())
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

// ----------------------------------------------------------------------------
// [SECTION] Backend state accessors
// ----------------------------------------------------------------------------

const std::string &HTiGetGLBackendName() {
  return HTiGetLoaderBase()->GetBackendBarn()->GetGLBackendName();
}

const std::string &HTiGetGameBackendName() {
  return HTiGetLoaderBase()->GetBackendBarn()->GetGameBackendName();
}

const std::wstring &HTiGetGameProcessName() {
  return HTiGetLoaderBase()->GetBackendBarn()->GetGameProcessName();
}

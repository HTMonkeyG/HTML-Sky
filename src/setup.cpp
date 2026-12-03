#include <mutex>
#include "htinternal.hpp"
#include "loaderbase.hpp"

static std::mutex gGameStatusMutex;

void HTiSetGameStatus(
  HTGameStatus *status
) {
  std::lock_guard<std::mutex> lock(gGameStatusMutex);

  HTGameStatus &status_ = HTiGetGameStatus();
  if (status_.edition)
    // The game is initialized.
    return;

  status_ = *status;

  LOGI("Game info: \n");
  LOGI("  pid = %lu\n", status_.pid);
  LOGI("  baseAddr = 0x%p\n", status_.baseAddr);
}

void HTiSetupAll() {
  std::wstring optionsPath = HTiGetLoaderBase()->GetPathData();
  optionsPath += L"\\options.json";
  HTiOptionsLoadFromFile(optionsPath.c_str());

  HTiLoadMods();
}

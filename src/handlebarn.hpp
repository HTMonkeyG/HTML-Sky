#ifndef __HANDLEBARN_HPP__
#define __HANDLEBARN_HPP__

#include <windows.h>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>

#include "htinternal.hpp"

// ----------------------------------------------------------------------------
// [SECTION] HTiHandleBarn
//
// Owns the mod data of the loader: manifests, runtimes, registered handles
// and the options loaded from options.json.
// ----------------------------------------------------------------------------

class HTiHandleBarn {
public:
  using ManifestMap = std::map<std::string, ModManifest>;
  using RuntimeMap = std::map<HMODULE, ModRuntime>;
  using HandleMap = std::unordered_map<HTHandle, HTHandleType>;
  using OptionMap = std::map<std::string, ModRuntime>;

  HTiHandleBarn() = default;
  ~HTiHandleBarn() = default;
  HTiHandleBarn(HTiHandleBarn &&) = delete;
  HTiHandleBarn(const HTiHandleBarn &) = delete;
  HTiHandleBarn &operator=(const HTiHandleBarn &) = delete;

  inline ManifestMap &Manifests() { return m_manifests; }
  inline const ManifestMap &Manifests() const { return m_manifests; }
  inline RuntimeMap &Runtimes() { return m_runtimes; }
  inline const RuntimeMap &Runtimes() const { return m_runtimes; }
  inline HandleMap &Handles() { return m_handles; }
  inline OptionMap &Options() { return m_options; }

  // Protects every map above.
  inline std::mutex &Mutex() { return m_mutex; }

  // Finders. Return nullptr when the entry does not exist.
  ModManifest *FindManifest(const std::string &packageName);
  const ModManifest *FindManifest(const std::string &packageName) const;
  ModRuntime *FindRuntime(HMODULE hModule);

  // Accessors that create the entry when it does not exist.
  ModManifest &ManifestFor(const std::string &packageName);
  ModRuntime &RuntimeFor(HMODULE hModule);

  // Register a handle as the given type. Existing handles are not overridden.
  bool RegisterHandle(HTHandle handle, HTHandleType type);
  // Check whether the handle is registered as the given type. When `type` is
  // HTHandleType_Invalid, only the existence of the handle is checked.
  bool CheckHandleType(HTHandle handle, HTHandleType type) const;

private:
  ManifestMap m_manifests = {};
  RuntimeMap m_runtimes = {};
  HandleMap m_handles = {};
  OptionMap m_options = {};

  std::mutex m_mutex;
};

// Convenience getter for the handle barn owned by the loader base.
static inline HTiHandleBarn *HTiGetHandleBarn() {
  return HTiGetLoaderBase()->GetHandleBarn();
}

#endif

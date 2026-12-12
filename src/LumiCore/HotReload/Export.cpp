#include "Export.h"
#include "Utility/FileUtility.h"
#include "logger/Logger.h"

#include <dlfcn.h>
#include <filesystem>
#include <stdexcept>
#include <system_error>

namespace LumiCore::LoadExtern
{

  EcsSystemFns LoadFunctions(void* handel)
  {
    EcsSystemFns funcs;
    dlerror();
    funcs.PlayerIntent = reinterpret_cast<UpdatePlayerIntentFn>(dlsym(handel, "PlayerSystemUpdateIntent"));

    if (const char* err{dlerror()})
    {
      throw std::runtime_error(err);
    }
    return funcs;
  }

  EcsSystemLib LoadLibrary()
  {
    EcsSystemLib lib;

    std::error_code ec;
    fs::copy_file(dllPath, dllTempPath, fs::copy_options::overwrite_existing);
    if (ec)
    {
      LOG_ERROR("[HotReload] Failed to copy {}: {}", dllPath, ec.message());
      return lib;
    }

    // The RTLD_NOW will try and open the dll file and then automatically link the functions now
    lib.Handel = dlopen(dllTempPath, RTLD_NOW);

    // If we could not link the library we are sending in a runtime error and printing out the error code
    if (!lib.Handel)
    {
      const char* err{dlerror()};
      fs::remove(dllTempPath);
      throw std::runtime_error(err);
    }

    lib.Functions = LoadFunctions(lib.Handel);
    lib.OriginalPath = dllPath;
    lib.LastUpdatedTime = Utility::GetFileModifiedDateTime(dllPath);

    return lib;
  }

  bool ReloadLibrary(EcsSystemLib& library)
  {
    if (dlclose(library.Handel) == 0)
    {
      LOG_INFO("Library unloaded successfully");
    }
    else
    {
      LOG_ERROR("Library Failed to unload");
      return false;
    }

    library = LoadLibrary();
    return library.Functions.PlayerIntent != nullptr;
  }

} // namespace LumiCore::LoadExtern

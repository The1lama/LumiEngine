#include "EcsSystemLib.h"

#include "HotReload/HotReloadTypes.h"
#include "Utility/FileUtility.h"
#include "logger/Logger.h"

#include <dlfcn.h>
#include <filesystem>
#include <stdexcept>
#include <system_error>

namespace fs = std::filesystem;
namespace LumiCore::LoadExtern
{

  EcsSystemFns LoadFunctions(LUMI_LIB_HANDLER handle)
  {
    EcsSystemFns funcs;
    LUMI_LIB_ERROR;
    funcs.PlayerIntent = reinterpret_cast<UpdatePlayerIntentFn>(LUMI_LIB_FUNCTIONS(handle, "PlayerSystemUpdateIntent"));

    if (const char* err{LUMI_LIB_ERROR})
    {
      throw std::runtime_error(err);
    }
    return funcs;
  }

  EcsSystemLib LoadLibrary()
  {
    LOG_INFO("Trying to load {}", dllTempPath);
    EcsSystemLib lib;

    std::error_code err;

    if (!Utility::WaitForFileReady(dllPath))
    {
      LOG_ERROR("Timed out for waiting for {} to finish writing", dllPath);
      throw std::runtime_error("Waiting for dll file to write");
    }

#ifdef EDITOR_ENABLED
    fs::copy_file(dllPath, dllTempPath, fs::copy_options::overwrite_existing, err);
#endif

    if (err.message() != "Success")
    {
      LOG_ERROR("[HotReload] Failed to copy {}: {}", dllPath, err.message());
      return lib;
    }

    // The RTLD_NOW will try and open the dll file and then automatically link the functions now
    lib.Handel = LUMI_LOAD_LIB(dllTempPath);

    // If we could not link the library we are sending in a runtime error and printing out the error code
    if (!lib.Handel)
    {
      const char* err{LUMI_LIB_ERROR};
      fs::remove(dllTempPath);
      throw std::runtime_error(err);
    }

    lib.Functions = LoadFunctions(lib.Handel);
    auto path = fs::path(dllPath);
    lib.PathToResource = path.parent_path().string() + '/';
    lib.FileName = path.filename().string();
    lib.DirtyFlagg = false;

    lib.LastUpdated = Utility::GetFileModifiedDateTime(dllPath);

    LOG_INFO("{} has been loaded", dllTempPath);
    return lib;
  }

  bool ReleaseLibrary(EcsSystemLib& library)
  {
    if (LUMI_UNLOAD_LIB(library.Handel))
    {
      LOG_INFO("Library unloaded successfully");
      library.Handel = nullptr;
      library.Functions = {};

#ifdef EDITOR_ENABLED
      Utility::RemoveFile(dllTempPath);
#endif

      return true;
    }

    LOG_ERROR("Library Failed to unload");
    return false;
  }

  bool ReloadLibrary(EcsSystemLib& library)
  {
    ReleaseLibrary(library);
    library = std::move(LoadLibrary());

    return library.Functions.PlayerIntent != nullptr;
  }

} // namespace LumiCore::LoadExtern

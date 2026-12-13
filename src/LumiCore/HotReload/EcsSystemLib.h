#pragma once

#include "../LumiCore.fwd.h"
#include "HotReload/HotReloadTypes.h"

#include <ctime>
#include <filesystem>
#include <memory>
#include <vector>

using UpdatePlayerIntentFn = void (*)(LumiCore::ECS::ECSFacade* systems,
                                      std::vector<std::unique_ptr<PlayerStuff::Player>>& players);

namespace LumiCore::LoadExtern
{
  namespace fs = std::filesystem;

  struct EcsSystemFns
  {
    UpdatePlayerIntentFn PlayerIntent;
  };

  struct EcsSystemLib
  {
    EcsSystemFns Functions;
    LUMI_LIB_HANDLER Handel;
    fs::path OriginalPath{};
    std::time_t LastUpdatedTime;
  };

  EcsSystemFns LoadFunctions(LUMI_LIB_HANDLER handle);
  EcsSystemLib LoadLibrary();
  bool ReloadLibrary(EcsSystemLib& library);
  bool ReleaseLibrary(EcsSystemLib& library);


} // namespace LumiCore::LoadExtern

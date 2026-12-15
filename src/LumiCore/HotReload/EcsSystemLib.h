#pragma once

#include "../LumiCore.fwd.h"
#include "HotReload/HotReloadTypes.h"
#include "Utility/Classes/FileWatcher.h"

#include <memory>
#include <vector>

using UpdatePlayerIntentFn = void (*)(LumiCore::ECS::ECSFacade* systems,
                                      std::vector<std::unique_ptr<PlayerStuff::Player>>& players);

namespace LumiCore::LoadExtern
{

  struct EcsSystemFns
  {
    UpdatePlayerIntentFn PlayerIntent;
  };

  struct EcsSystemLib : public LumiCore::Utility::Class::FileWatcher
  {
    EcsSystemFns Functions;
    LUMI_LIB_HANDLER Handel;
  };

  EcsSystemFns LoadFunctions(LUMI_LIB_HANDLER handle);
  EcsSystemLib LoadLibrary();
  bool ReloadLibrary(EcsSystemLib& library);
  bool ReleaseLibrary(EcsSystemLib& library);


} // namespace LumiCore::LoadExtern


#pragma once

#include "ECS/EcsFacade.h"
#include "ECS/System.h"
#include "HotReload/HotReloadTypes.h"
#include "LumiCore.fwd.h"

#include <vector>

namespace LumiCore::ECS::Systems
{

  class PlayerSystem : public BaseSystem
  {
  public:
    void UpdateIntent(std::vector<std::unique_ptr<PlayerStuff::Player>>& players);
  };

  LUMI_REGISTER_SYSTEM(PlayerSystem);
  LUMI_REGISTER_SYSTEM_SIGNATURE(PlayerSystem, LumiCore::Transform, LumiCore::PlayerComponent);

} // namespace LumiCore::ECS::Systems

// This exposes the player system towards LumiCore so that we can use a function pointer towards the
// this system that we want to hot reload.
LUMI_API void PlayerSystemUpdateIntent(LumiCore::ECS::ECSFacade* ecs,
                                       std::vector<std::unique_ptr<PlayerStuff::Player>>& players);



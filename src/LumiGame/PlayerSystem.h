
#pragma once

#include "ECS/EcsFacade.h"
#include "ECS/System.h"
#include "HotReload/Export.h"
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


LUMI_EXPORT void PlayerSystemUpdateIntent(LumiCore::ECS::ECSFacade* ecs,
                                          std::vector<std::unique_ptr<PlayerStuff::Player>>& players);



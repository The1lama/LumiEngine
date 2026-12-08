
#pragma once

#include "../EcsFacade.h"
#include "../System.h"
#include <vector>

namespace PlayerStuff
{
  struct Player;

} // namespace PlayerStuff
namespace LumiCore
{
  class Transform;
  class PlayerComponent;
} // namespace LumiCore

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

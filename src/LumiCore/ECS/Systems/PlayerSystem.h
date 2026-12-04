
#pragma once

#include "../System.h"
#include <vector>

namespace PlayerStuff
{
  struct Player;

} // namespace PlayerStuff

namespace LumiCore::ECS::Systems
{

  class PlayerSystem : public BaseSystem
  {
  public:
    void UpdateIntent(std::vector<std::unique_ptr<PlayerStuff::Player>>& players);
  };

} // namespace LumiCore::ECS::Systems

#include "PlayerSystem.h"

#include "../../Scene/Objects.h"
#include "../../math.h"

namespace LumiCore::ECS::Systems
{
  void PlayerSystem::UpdateIntent(std::vector<std::unique_ptr<PlayerStuff::Player>>& players)
  {
    constexpr float speed = 0.4f;
    auto* ecs = ECSFacade::GetInstance();

    for (int i = 0; i < players.size(); ++i)
    {
      PlayerStuff::Player* player = players[i].get();
      PlayerStuff::playerActions& action = player->Action;
      LumiCore::Camera& camera = player->Camera;

      Transform& transform = ecs->GetComponent<Transform>(player->EntityId);

      auto& pos = transform.Position;
      auto& rot = transform.Rotation;

      rot.x += speed * action.yaw;
      rot.y += speed * action.pitch;

      // Calculate the new camera position after moving player
      const glm::vec3 forwardDir = LumiCore::Math::CalculateForwardDirectionEuler(rot.x, rot.y);
      pos += forwardDir * speed * action.moveX;

      pos += LumiCore::Math::CalculateRightDirection(forwardDir, glm::vec3(0, 1, 0) * speed * action.moveZ);

      camera.SetLocation(pos);
      camera.SetYaw(rot.x);
      camera.SetPitch(rot.y);
    }
  }
} // namespace LumiCore::ECS::Systems

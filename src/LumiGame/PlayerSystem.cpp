#include "PlayerSystem.h"

#include "ComponentTypes.h"
#include "HotReload/HotReloadTypes.h"
#include "Scene/Objects.h"
#include "math.h"

namespace LumiCore::ECS::Systems
{
  void PlayerSystem::UpdateIntent(std::vector<std::unique_ptr<PlayerStuff::Player>>& players)
  {
    constexpr float speed = 0.4f;
    auto* ecs = ECSFacade::GetInstance();

    for (int i = 0; i < players.size(); ++i)
    {
      PlayerStuff::Player* player = players[i].get();
      LumiCore::Camera& camera = player->Camera;

      // Inside this function we are ether getting current player action, or the replayed history of player action
      const PlayerStuff::PlayerActions& action = player->GetCurrentAction();

      Transform& transform = ecs->GetComponent<Transform>(player->EntityId);

      auto& pos = transform.Position;
      auto& rot = transform.Rotation;

      rot.x += speed * action.Yaw;
      rot.y += speed * action.Pitch;

      // Calculate the new camera position after moving player
      const glm::vec3 forwardDir = LumiCore::Math::CalculateForwardDirectionEuler(rot.x, rot.y);
      pos += forwardDir * speed * action.MoveX;

      pos += LumiCore::Math::CalculateRightDirection(forwardDir, glm::vec3(0, 1, 0) * speed * action.MoveZ);

      camera.SetLocation(pos);
      camera.SetYaw(rot.x);
      camera.SetPitch(rot.y);
    }
  }
} // namespace LumiCore::ECS::Systems


LUMI_API void PlayerSystemUpdateIntent(LumiCore::ECS::ECSFacade* ecs,
                                       std::vector<std::unique_ptr<PlayerStuff::Player>>& players)
{
  ecs->GetSystem<LumiCore::ECS::Systems::PlayerSystem>()->UpdateIntent(players);
}

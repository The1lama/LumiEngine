#pragma once

#include "../ECS/ECSTypes.h"
#include "../InputSystem/InputSystem.h"
#include "../LumiCore.fwd.h"

#include "../Camera.h"
#include <glm/vec3.hpp>
#include <string>

namespace PlayerStuff
{

  struct PlayerActions
  {
    float MoveX = 0;
    float MoveZ = 0;

    float Yaw = 0;
    float Pitch = 0;

    void Reset();
  };

  struct Player
  {
  private:
    LumiCore::InputSystem::InputKeyBind m_keybindForward{LumiCore::InputSystem::EKeyCode::Keycode_W, 0};
    LumiCore::InputSystem::InputKeyBind m_keybindLeft{LumiCore::InputSystem::EKeyCode::Keycode_A, 0};
    LumiCore::InputSystem::InputKeyBind m_keybindBackward{LumiCore::InputSystem::EKeyCode::Keycode_S, 0};
    LumiCore::InputSystem::InputKeyBind m_keybindRight{LumiCore::InputSystem::EKeyCode::Keycode_D, 0};
    LumiCore::InputSystem::InputKeyBind m_keybindUp{LumiCore::InputSystem::EKeyCode::Keycode_E, 0};
    LumiCore::InputSystem::InputKeyBind m_keybindDown{LumiCore::InputSystem::EKeyCode::Keycode_Q, 0};

  public:
    LumiCore::ECS::Entity EntityId;
    LumiCore::Camera Camera;
    PlayerActions Action;
    unsigned int PlayerIndex;

    Player(LumiCore::ECS::Entity entityId, unsigned int playerIndex);

    void GetPlayerInputAction(std::string action, float value);

    void InitializeInput(const unsigned int playerIndex);

    void EndPlay();
  };

  // handle player input
} // namespace PlayerStuff



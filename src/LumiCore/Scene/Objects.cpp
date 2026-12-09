#include "Objects.h"

#include "../Camera.h"
#include "../ComponentTypes.h"
#include "../ECS/EcsFacade.h"
#include "../InputSystem/InputSystem.h"

#include <iostream>

namespace PlayerStuff
{
  void PlayerActions::Reset()
  {
    MoveX = 0;
    MoveZ = 0;
    Yaw = 0;
    Pitch = 0;
  }

  Player::Player(LumiCore::ECS::Entity entityId, unsigned int playerIndex) :
      EntityId(entityId), PlayerIndex(playerIndex)
  {
    auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();

    LumiCore::Transform trans = ecs->GetComponent<LumiCore::Transform>(EntityId);

    Camera.SetLocation(trans.Position);
    Camera.SetYaw(trans.Rotation.x);
    Camera.SetPitch(trans.Rotation.y);

    InitializeInput(playerIndex);
  }

  void Player::GetPlayerInputAction(std::string action, float value)
  {
    if (action == "Forward")
    {
      Action.MoveX = value;
    }
    else if (action == "Backward")
    {
      Action.MoveX = -value;
    }
    else if (action == "YawPlus")
    {
      Action.Yaw = value;
    }
    else if (action == "YawMinus")
    {
      Action.Yaw = -value;
    }
    else if (action == "PitchPlus")
    {
      Action.Pitch = value;
    }
    else if (action == "PitchMinus")
    {
      Action.Pitch = -value;
    }
  }

  void Player::InitializeInput(const unsigned int playerIndex)
  {
    // only change input mapping if its the second player
    if (playerIndex != 0)
    {
      m_keybindForward = {LumiCore::InputSystem::EKeyCode::Keycode_Up, 0};
      m_keybindLeft = {LumiCore::InputSystem::EKeyCode::Keycode_Left, 0};
      m_keybindBackward = {LumiCore::InputSystem::EKeyCode::Keycode_Down, 0};
      m_keybindRight = {LumiCore::InputSystem::EKeyCode::Keycode_Right, 0};
      m_keybindUp = {LumiCore::InputSystem::EKeyCode::Keycode_PageUp, 0};
      m_keybindDown = {LumiCore::InputSystem::EKeyCode::Keycode_PageDown, 0};
    }

    // Inputs for player
    auto* inputManager = LumiCore::InputSystem::InputSystem::GetInstance();
    inputManager->BindKeybind(m_keybindForward, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { GetPlayerInputAction("Forward", value); });
    inputManager->BindKeybind(m_keybindBackward, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { GetPlayerInputAction("Backward", value); });
    inputManager->BindKeybind(m_keybindRight, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { GetPlayerInputAction("YawPlus", value); });
    inputManager->BindKeybind(m_keybindLeft, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { GetPlayerInputAction("YawMinus", value); });
    inputManager->BindKeybind(m_keybindUp, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { GetPlayerInputAction("PitchPlus", value); });
    inputManager->BindKeybind(m_keybindDown, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { GetPlayerInputAction("PitchMinus", value); });

    inputManager->BindKeybind(m_keybindForward, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { GetPlayerInputAction("Forward", value); });
    inputManager->BindKeybind(m_keybindBackward, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { GetPlayerInputAction("Backward", value); });
    inputManager->BindKeybind(m_keybindRight, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { GetPlayerInputAction("YawPlus", value); });
    inputManager->BindKeybind(m_keybindLeft, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { GetPlayerInputAction("YawMinus", value); });
    inputManager->BindKeybind(m_keybindUp, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { GetPlayerInputAction("PitchPlus", value); });
    inputManager->BindKeybind(m_keybindDown, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { GetPlayerInputAction("PitchMinus", value); });
    std::cout << this << std::endl;
  }

  void Player::EndPlay()
  {
    auto* inputManager = LumiCore::InputSystem::InputSystem::GetInstance();
    inputManager->RemoveKeybind(m_keybindForward, LumiCore::InputSystem::EKeyState::Hold);
    inputManager->RemoveKeybind(m_keybindBackward, LumiCore::InputSystem::EKeyState::Hold);
    inputManager->RemoveKeybind(m_keybindRight, LumiCore::InputSystem::EKeyState::Hold);
    inputManager->RemoveKeybind(m_keybindLeft, LumiCore::InputSystem::EKeyState::Hold);
    inputManager->RemoveKeybind(m_keybindUp, LumiCore::InputSystem::EKeyState::Hold);
    inputManager->RemoveKeybind(m_keybindDown, LumiCore::InputSystem::EKeyState::Hold);

    inputManager->RemoveKeybind(m_keybindForward, LumiCore::InputSystem::EKeyState::Released);
    inputManager->RemoveKeybind(m_keybindBackward, LumiCore::InputSystem::EKeyState::Released);
    inputManager->RemoveKeybind(m_keybindRight, LumiCore::InputSystem::EKeyState::Released);
    inputManager->RemoveKeybind(m_keybindLeft, LumiCore::InputSystem::EKeyState::Released);
    inputManager->RemoveKeybind(m_keybindUp, LumiCore::InputSystem::EKeyState::Released);
    inputManager->RemoveKeybind(m_keybindDown, LumiCore::InputSystem::EKeyState::Released);
  };
} // namespace PlayerStuff

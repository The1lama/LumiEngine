#pragma once

#include <iostream>

#include "../Camera.h"
#include "../InputSystem/InputSystem.h"
#include <glm/vec3.hpp>
#include <string>

#include "../ECS/EcsFacade.h"

#include "Scene.h"

namespace PlayerStuff
{

  struct playerActions
  {
    float MoveX = 0;
    float MoveZ = 0;

    float Yaw = 0;
    float Pitch = 0;

    void Reset()
    {
      MoveX = 0;
      MoveZ = 0;
      Yaw = 0;
      Pitch = 0;
    }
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
    playerActions Action;
    unsigned int PlayerIndex;

    Player(LumiCore::ECS::Entity entityId, unsigned int playerIndex) : EntityId(entityId), PlayerIndex(playerIndex)
    {
      auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();


      LumiCore::Transform trans = ecs->GetComponent<LumiCore::Transform>(EntityId);

      Camera.SetLocation(trans.Position);
      Camera.SetYaw(trans.Rotation.x);
      Camera.SetPitch(trans.Rotation.y);

      InitializeInput(playerIndex);
    }

    void GetPlayerInputAction(std::string action, float value)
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
    };

    void InitializeInput(const unsigned int playerIndex)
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

    void EndPlay()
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
    }
  };

  // handle player input
} // namespace PlayerStuff



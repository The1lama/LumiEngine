#include "Objects.h"

#include "../Camera.h"
#include "../ComponentTypes.h"
#include "../ECS/EcsFacade.h"
#include "../InputSystem/InputSystem.h"
#include "logger/Logger.h"

namespace PlayerStuff
{
  void PlayerActionHistory::Reset()
  {
    m_actionHistory.clear();
    m_historyIndex = 0;
  }

  void PlayerActionHistory::QueueAction(PlayerActions action)
  {
    m_actionHistory.emplace_back(action);
  }

  const PlayerActions& PlayerActionHistory::GetNextAction(bool& resetLoop)
  {
    m_historyIndex = ++m_historyIndex % m_actionHistory.size();
    resetLoop = m_historyIndex == 0;
    if (resetLoop) LOG_DEBUG("Reseting player action history loop");
    return m_actionHistory[m_historyIndex];
  }

  void Player::SwitchActionState(EActionState newState)
  {
    if (m_currentState == newState) return;

    m_currentState = newState;
    switch (m_currentState)
    {
    case EActionState::Standard:
      {
        LOG_DEBUG("Switched to Standard state");
        break;
      }
    case EActionState::Record:
      {
        LOG_DEBUG("Switched to Recording state");

        m_history.Reset();
        auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();
        LumiCore::Transform& transform = ecs->GetComponent<LumiCore::Transform>(EntityId);

        m_history.StartPosition = transform.Position;
        m_history.StartRotation = transform.Rotation;
        m_history.StartScale = transform.Scale;

        break;
      }
    case EActionState::Replay:
      {
        LOG_DEBUG("Switched to Replaying state");

        auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();
        LumiCore::Transform& transform = ecs->GetComponent<LumiCore::Transform>(EntityId);

        transform.Position = m_history.StartPosition;
        transform.Rotation = m_history.StartRotation;
        transform.Scale = m_history.StartScale;
        break;
      }
    }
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

  const PlayerActions& Player::GetCurrentAction()
  {

    // Here we can set if we want to
    // - Get current actions from player
    // - record the inputs
    // - replay the inputs
    if (m_currentState == EActionState::Replay)
    {
      bool resetLoop{false};
      const auto& action = m_history.GetNextAction(resetLoop);

      if (resetLoop)
      {
        auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();
        LumiCore::Transform& transform = ecs->GetComponent<LumiCore::Transform>(EntityId);

        transform.Position = m_history.StartPosition;
        transform.Rotation = m_history.StartRotation;
        transform.Scale = m_history.StartScale;
      }

      return action;
    }
    if (m_currentState == EActionState::Record) m_history.QueueAction(m_action);
    return m_action;
  }

  void Player::SetPlayerInputAction(std::string action, float value)
  {
    if (action == "Forward")
    {
      m_action.MoveX = value;
    }
    else if (action == "Backward")
    {
      m_action.MoveX = -value;
    }
    else if (action == "YawPlus")
    {
      m_action.Yaw = value;
    }
    else if (action == "YawMinus")
    {
      m_action.Yaw = -value;
    }
    else if (action == "PitchPlus")
    {
      m_action.Pitch = value;
    }
    else if (action == "PitchMinus")
    {
      m_action.Pitch = -value;
    }
  }

  void Player::InitializeInput(const unsigned int playerIndex)
  {
    auto* inputManager = LumiCore::InputSystem::InputSystem::GetInstance();
    //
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
    else
    {
      inputManager->BindKeybind(m_standardBind, EKeyState::Pressed,
                                [this](float) { SwitchActionState(EActionState::Standard); });
      inputManager->BindKeybind(m_recordBind, EKeyState::Pressed,
                                [this](float) { SwitchActionState(EActionState::Record); });
      inputManager->BindKeybind(m_replayBind, EKeyState::Pressed,
                                [this](float) { SwitchActionState(EActionState::Replay); });
    }

    // Inputs for player
    inputManager->BindKeybind(m_keybindForward, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { SetPlayerInputAction("Forward", value); });
    inputManager->BindKeybind(m_keybindBackward, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { SetPlayerInputAction("Backward", value); });
    inputManager->BindKeybind(m_keybindRight, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { SetPlayerInputAction("YawPlus", value); });
    inputManager->BindKeybind(m_keybindLeft, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { SetPlayerInputAction("YawMinus", value); });
    inputManager->BindKeybind(m_keybindUp, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { SetPlayerInputAction("PitchPlus", value); });
    inputManager->BindKeybind(m_keybindDown, LumiCore::InputSystem::EKeyState::Hold,
                              [this](float value) { SetPlayerInputAction("PitchMinus", value); });

    inputManager->BindKeybind(m_keybindForward, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { SetPlayerInputAction("Forward", value); });
    inputManager->BindKeybind(m_keybindBackward, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { SetPlayerInputAction("Backward", value); });
    inputManager->BindKeybind(m_keybindRight, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { SetPlayerInputAction("YawPlus", value); });
    inputManager->BindKeybind(m_keybindLeft, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { SetPlayerInputAction("YawMinus", value); });
    inputManager->BindKeybind(m_keybindUp, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { SetPlayerInputAction("PitchPlus", value); });
    inputManager->BindKeybind(m_keybindDown, LumiCore::InputSystem::EKeyState::Released,
                              [this](float value) { SetPlayerInputAction("PitchMinus", value); });

    LOG_INFO("Finished initializing InputMap for Player {}", playerIndex);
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

    inputManager->RemoveKeybind(m_standardBind, EKeyState::Pressed);
    inputManager->RemoveKeybind(m_recordBind, EKeyState::Pressed);
    inputManager->RemoveKeybind(m_replayBind, EKeyState::Pressed);

    LOG_INFO("Removing inputmapping for player {}", PlayerIndex);
  };
} // namespace PlayerStuff

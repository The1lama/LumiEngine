#pragma once

#include "../Camera.h"
#include "../ECS/ECSTypes.h"
#include "../InputSystem/InputTypes.h"
#include "../Interfaces/Serializer.h"
#include "../LumiCore.fwd.h"

#include "nlohmann/json.hpp"
#include <glm/vec3.hpp>
#include <stdexcept>
#include <string>
#include <sys/types.h>

namespace PlayerStuff
{

  using namespace LumiCore::InputSystem;
  struct PlayerActions
  {
    float MoveX{0};
    float MoveZ{0};

    float Yaw{0};
    float Pitch{0};
    float Roll{0};
  };

  struct PlayerActionHistory : public LumiCore::Interface::ISerializable
  {
  private:
    std::vector<PlayerActions> m_actionHistory;

    unsigned int m_historyIndex{0};

  public:
    PlayerActionHistory() = default;
    ~PlayerActionHistory() = default;

    void Reset();

    glm::vec3 StartPosition;
    glm::vec3 StartRotation;
    glm::vec3 StartScale;

    void QueueAction(PlayerActions action);
    const PlayerActions& GetNextAction(bool& resetLoop);

    const json Serialize() const override
    {
      throw std::logic_error("Not Implemented");
    };
    void Deserialize(const json& data) override
    {
      throw std::logic_error("Not Implemented");
    };
  };

  struct Player
  {
  private:
    InputKeyBind m_keybindForward{EKeyCode::Keycode_W, 0};
    InputKeyBind m_keybindLeft{EKeyCode::Keycode_A, 0};
    InputKeyBind m_keybindBackward{EKeyCode::Keycode_S, 0};
    InputKeyBind m_keybindRight{EKeyCode::Keycode_D, 0};
    InputKeyBind m_keybindUp{EKeyCode::Keycode_E, 0};
    InputKeyBind m_keybindDown{EKeyCode::Keycode_Q, 0};

    InputKeyBind m_standardBind{EKeyCode::Keycode_Key1, (u_int8_t)EModifierFlags::Ctrl};
    InputKeyBind m_recordBind{EKeyCode::Keycode_Key2, (u_int8_t)EModifierFlags::Ctrl};
    InputKeyBind m_replayBind{EKeyCode::Keycode_Key3, (u_int8_t)EModifierFlags::Ctrl};

    PlayerActions m_action;

    enum class EActionState
    {
      Standard,
      Record,
      Replay,
    };

    EActionState m_currentState{EActionState::Standard};
    PlayerActionHistory m_history;

    void SwitchActionState(EActionState newState);

  public:
    LumiCore::ECS::Entity EntityId;
    LumiCore::Camera Camera;
    unsigned int PlayerIndex;

    Player(LumiCore::ECS::Entity entityId, unsigned int playerIndex);

    /**
     * Get the player action progress?
     *
     * It will ether return the current players action, or return a history of the action the player has input
     * It can also save the players input action into history if he wants to.
     */
    const PlayerActions& GetCurrentAction();

    void SetPlayerInputAction(std::string action, float value);

    void InitializeInput(const unsigned int playerIndex);

    void EndPlay();
  };

  // handle player input
} // namespace PlayerStuff



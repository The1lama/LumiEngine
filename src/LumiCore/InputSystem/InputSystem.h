#pragma once


#include "../LumiCore.fwd.h"
#include "../Utility/Classes/EventSystem.h"
#include "../Utility/Classes/Singleton.h"

#include "InputTypes.h"

#include <unordered_map>

namespace LumiCore::InputSystem
{
  class InputSystem : public Utility::Class::Singleton<InputSystem>
  {
  private:
    using EventType = Utility::Class::EventSystem<float>;

    const std::string Directory = "KeyInputs/";

    GLFWwindow* m_window;
    std::string m_keyMapName;

    static void KeyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mods);
    void ProcessInput(int key, int scancode, int action, int mods);

    // stores all the keybinds that we have and a event system for them to process
    // BUT THIS IS FFUUUUUCCKKKEDDD, i do not like
    std::unordered_map<InputKeyBind, EventType> m_keybindsPressed;
    std::unordered_map<InputKeyBind, EventType> m_keybindsHold;
    std::unordered_map<InputKeyBind, EventType> m_keybindsReleased;

    // saves the keys that are currently being used
    std::vector<InputKeyBind> m_currentKeysDown;
    std::vector<InputKeyBind> m_previousKeysDown;

    // stores hold keypresses
    // std::unordered_map<int, int> m_pressedKeys;
    // InputKeyBind m_pressedKeys[348]; // The amount of keycodes that glfw has defined
    // https://www.glfw.org/docs/latest/group__keys.html

    void Cleanup();

  protected:
    void GenerateKeyMap(GLFWwindow* window);

  public:
    InputSystem& Initialize(GLFWwindow* window);

    inline static bool allowInputs{true};

    InputSystem() = default;
    ~InputSystem();


    /**
     * This functions should only run after the glfwPollEvents() function, so that after we have
     * sent all of our newly created input states we go through and compare what was changed from
     * last frame. This will be the function that will send out our input events for Released, Pressed, Hold
     * notifications
     */
    void Update();


    /**
     * This creates and binds a keybind with a function with a state.
     *
     * @ const InputKeyBind& keyBind: The keybind we want to use
     * @ const EKeyState state: What state we want to call the function in, Release, Hold, Pressed
     * @ Callable&& function: The function we want to call when an input event has happened
     */
    template <typename Callable>
    bool BindKeybind(const InputKeyBind& keyBind, const EKeyState state, Callable&& function);

    /**
     * Removes a keybind from the input system
     */
    void RemoveKeybind(const InputKeyBind& keyBind, const EKeyState state);

    /**
     * Looks up if a keybind already exist
     *
     * @ return: true if it exist
     */
    bool KeybindExist(const InputKeyBind& keyBind, const EKeyState state) const;

    /**
     * Removes all of the keybinds we have binded to the input system
     */
    void Reset();
  };

  template <typename Callable>
  inline bool InputSystem::BindKeybind(const InputKeyBind& keyBind, const EKeyState state, Callable&& function)
  {
    switch (state)
    {
    case EKeyState::Released:
      m_keybindsReleased.try_emplace(keyBind, EventType());
      m_keybindsReleased[keyBind].Attach(function);
      return true;
    case EKeyState::Pressed:
      m_keybindsPressed.try_emplace(keyBind, EventType());
      m_keybindsPressed[keyBind].Attach(function);
      return true;
    case EKeyState::Hold:
      m_keybindsHold.try_emplace(keyBind, EventType());
      m_keybindsHold[keyBind].Attach(function);
      return true;
    }
    return false;
  }

} // namespace LumiCore::InputSystem

// this is needed when we are trying to build with release mode on. becuase we are using multiple dlls, each instance of
// a dll would get thier own copy of the singleton, and because of that it would result in that the player would not
// recive its inputs. This ensures that only the `LumiCore` owns the Singleton class, as in the cpp file we are then
// decarling where the singleton is located at?.... becuase that the external dlls would not load in the cpp file that
// `LumiCore` uses, and from the external dll file we would only know that there is a Singleton of the InputSystem
// because of the extern keyword. As it tells the external dll that there is a function somewhere and is defined in
// another file (the cpp file).
extern template class LumiCore::Utility::Class::Singleton<LumiCore::InputSystem::InputSystem>;


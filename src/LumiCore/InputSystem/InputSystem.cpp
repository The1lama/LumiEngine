#include "InputSystem.h"
#include "../Utility/Utility.h"

#include "GLFW/glfw3.h"
#include "imgui.h"
#include "logger/Logger.h"

namespace LumiCore::InputSystem
{
  InputSystem::~InputSystem()
  {
    Cleanup();
  }

  InputSystem& InputSystem::Initialize(GLFWwindow* window)
  {
    m_window = window;
    glfwSetWindowUserPointer(m_window, this);
    glfwSetKeyCallback(window, KeyCallbackStatic);
    return *this;
  }

  void InputSystem::Cleanup()
  {
    if (m_window) m_window = nullptr;
  }

  void InputSystem::KeyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mods)
  {
    // Do not call this if we are holding the key, as we are processing it in our update
    // Or if the user is focused on a ImGuiWindow
    if (action == GLFW_REPEAT || !allowInputs) return;

    InputSystem* instance = static_cast<InputSystem*>(glfwGetWindowUserPointer(window));
    if (instance) instance->ProcessInput(key, scancode, action, mods);
  }

  void InputSystem::ProcessInput(int key, int scancode, int action, int mods)
  {
    // build the key input
    InputKeyBind inputCombo;
    inputCombo.BaseKey = (EKeyCode)key;
    inputCombo.ModifierFlags = mods;

    // Send the notification event if there is a correct input action
    if (action == GLFW_PRESS) m_currentKeysDown.emplace_back(inputCombo);
    if (action == GLFW_RELEASE) std::erase(m_currentKeysDown, inputCombo);
  }

  void InputSystem::RemoveKeybind(const InputKeyBind& keyBind, const EKeyState state)
  {
    switch (state)
    {
    case EKeyState::Released:
      m_keybindsReleased.erase(keyBind);
    case EKeyState::Pressed:
      m_keybindsPressed.erase(keyBind);
    case EKeyState::Hold:
      m_keybindsHold.erase(keyBind);
    }
  }

  bool InputSystem::KeybindExist(const InputKeyBind& keyBind, const EKeyState state) const
  {
    switch (state)
    {
    case EKeyState::Released:
      return m_keybindsReleased.contains(keyBind);
    case EKeyState::Pressed:
      return m_keybindsPressed.contains(keyBind);
    case EKeyState::Hold:
      return m_keybindsHold.contains(keyBind);
    }
    return false;
  }

  void InputSystem::Update()
  {
    glfwPollEvents();

    std::vector<InputKeyBind> proccessedKeys;

    // compare current and previus keys
    for (unsigned int i = 0; i < m_currentKeysDown.size(); ++i)
    {
      InputKeyBind& keydown = m_currentKeysDown[i];

      // if the current key down was inputed last frame call hold key event
      if (Utility::ContainsInVector(m_previousKeysDown, keydown)) m_keybindsHold[keydown].Notify(1);
      //
      // else it was pressed this frame, and call press key event
      else m_keybindsPressed[keydown].Notify(1);
      //
      // add the key to proccessed keys, that we use later for checking if keys has been released
      proccessedKeys.emplace_back(keydown);
    }

    for (unsigned int i = 0; i < m_previousKeysDown.size(); ++i)
    {
      InputKeyBind& keydown = m_previousKeysDown[i];

      // check if the currently checked key is in proccessed key vector.
      // If is NOT, then it means that we have released the key and should call Release
      if (!Utility::ContainsInVector(proccessedKeys, keydown))
      {
        m_keybindsReleased[keydown].Notify(0);
      }
    }

    // override the previous keys down chache for the next frame to compare the inputs
    m_previousKeysDown = m_currentKeysDown;
  }

  void InputSystem::Reset()
  {
    m_keybindsReleased.clear();
    m_keybindsPressed.clear();
    m_keybindsHold.clear();
  }


} // namespace LumiCore::InputSystem

template class LumiCore::Utility::Class::Singleton<LumiCore::InputSystem::InputSystem>;

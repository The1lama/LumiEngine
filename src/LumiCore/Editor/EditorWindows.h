#pragma once

#include "../ECS/ECSTypes.h"
#include <memory>

namespace LumiCore::ECS::Systems
{
  class ImGuiSystem;
} // namespace LumiCore::ECS::Systems


namespace Editor
{

  class Window
  {

  private:
    //// Variabeles ////
    bool m_showHierarchy{true};
    bool m_showInspector{true};
    bool m_showConsole{true};

    LumiCore::ECS::Entity m_selectedEntity;

    std::shared_ptr<LumiCore::ECS::Systems::ImGuiSystem> m_hierarchySystem;

    //// Functions ////

    void Hierarchy();
    void Inspector();
    void Console();

  public:
    Window();
    ~Window() = default;

    void DrawWindows();
  };


} // namespace Editor

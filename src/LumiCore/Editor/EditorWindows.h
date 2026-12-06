#pragma once

#include "../ECS/ECSTypes.h"
#include "GLFW/glfw3.h"
#include <memory>

#include "imgui.h"

namespace LumiCore
{
  namespace ECS::Systems
  {
    class ImGuiSystem;
  } // namespace ECS::Systems
  namespace Scene
  {
    class SceneManager;
  } // namespace Scene
} // namespace LumiCore


namespace Editor
{

  class Window
  {
  public:
    Window(GLFWwindow* window);
    ~Window() = default;
    void Initialize(LumiCore::Scene::SceneManager* sceneManager);
    void CleanUp();

    void BeginDraw();

    void EndDraw();

  private:
    //// Variabeles ////
    bool m_showHierarchy{true};
    bool m_showInspector{true};
    bool m_showConsole{true};
    bool m_showStats{true};

    ImGuiIO* m_io;
    ImGuiWindowFlags m_windowFlags = 0;

    LumiCore::ECS::Entity m_selectedEntity;

    std::shared_ptr<LumiCore::ECS::Systems::ImGuiSystem> m_hierarchySystem;
    LumiCore::Scene::SceneManager* m_sceneManagerCache;

    //// Functions ////
    void Toolbar();

    void Hierarchy();
    void Inspector();
    void Console();
    void Stats();

    void ShowOpenScene();
  };


} // namespace Editor

#pragma once

#include "../ECS/ECSTypes.h"
#include "../LumiCore.fwd.h"
#include <memory>

#include "GLFW/glfw3.h"
#include "imgui.h"

namespace Editor
{

  class Window
  {
  public:
    Window() = default;
    ~Window() = default;

    void Initialize(GLFWwindow* window);
    void CleanUp();

    void BeginDraw();
    void EndDraw();

    bool HasWindowFocus(GLFWwindow* window);

    void DrawViewport(const LumiCore::Render::FrameBufferObject* frameBuffer, const float sizeX, const float sizeY);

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

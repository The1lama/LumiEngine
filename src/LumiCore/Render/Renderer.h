#pragma once

#include "LumiCore.fwd.h"
#include "Render/FrameBuffer.h"
#include "Render/Shader/ShaderResource.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <memory>
#include <vector>

namespace LumiCore
{
  namespace Render
  {
    class GlfwWindow
    {
    public:
      GlfwWindow();
      ~GlfwWindow() = default;

      GLFWwindow* GetWindow() const;

      void SwitchRenderingMode(const int index);

      void RenderPlay(LumiCore::Shaders::ShaderManager& shaderManager, const int activePlayers,
                      std::vector<std::unique_ptr<PlayerStuff::Player>>& players,
                      LumiCore::Resources::AssetManagers& resources,
                      std::shared_ptr<LumiCore::ECS::Systems::RenderSystem> renderSystem,
                      LumiCore::Render::FrameBufferObject& frameBuffer);

    private:
      int m_renderingModeIndex{0};
      GLFWwindow* m_window;

      GLFWwindow* InitializeWindow();

      static void GlDebugOutput(GLenum source, GLenum type, unsigned int id, GLenum severity, GLsizei lenght,
                                const char* message, const void* userParam);

      static void FramebufferSizeCallback(GLFWwindow*, int width, int height);
      static void GlfwErrorCallback(int error, const char* description);


      float UpdateViewPort(int windowWidth, int windowHeight, const int playerIndex, const int activePlayers);
    };
  } // namespace Render


  class Renderer
  {
  public:
    Renderer();
    ~Renderer();

    GLFWwindow* GetWindow() const;
    Shaders::ShaderManager* GetShaderManager() const;
    Render::FrameBufferObject* GetFrameBuffer() const;

    void SwitchRenderingMode(const int index = -1);

    void RenderPlay(const int activePlayers, std::vector<std::unique_ptr<PlayerStuff::Player>>& players,
                    LumiCore::Resources::AssetManagers& resources);

    void BeginRender(Editor::Window& editorWidow);
    void EndRender(Editor::Window& editorWindow);

  private:
    std::unique_ptr<Render::GlfwWindow> m_glfwWindow;
    std::unique_ptr<Shaders::ShaderManager> m_shaderManager;
    std::unique_ptr<Render::FrameBufferObject> m_viewPortFrameBuffer;

    std::shared_ptr<LumiCore::ECS::Systems::RenderSystem> m_renderSystem;
  };

} // namespace LumiCore

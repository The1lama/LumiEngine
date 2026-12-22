#include "Renderer.h"

#include "../ComponentTypes.h"
#include "../ECS/EcsFacade.h"
#include "../ECS/Systems/RenderSystem.h"
#include "../Editor/EditorWindows.h"
#include "../EngineSettings.h"
#include "../InputSystem/InputSystem.h"
#include "../LumiCore/Camera.h"
#include "../LumiCore/EngineSettings.h"
#include "../LumiCore/Scene/Objects.h"
#include "../LumiCore/Scene/Scene.h"
#include "../imgui.h"
#include "../logger/Logger.h"

#include "FrameBuffer.h"
#include "Shader/ShaderResource.h"

#include <memory>
#include <stdexcept>

namespace LumiCore
{

  namespace Render
  {
    GlfwWindow::GlfwWindow()
    {
      m_window = InitializeWindow();
      LOG_INFO("OpenGL: {}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
      LOG_INFO("Renderer: {}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    }

    GLFWwindow* GlfwWindow::InitializeWindow()
    {
      /* Initialize the library */
      if (!glfwInit())
      {
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Failed to initialize GLFW");
        return nullptr;
      }

      glfwSetErrorCallback(GlfwErrorCallback);

      glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
      glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
      glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

      glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);

      /* Create a windowed mode window and its OpenGL context */
      GLFWwindow* window = glfwCreateWindow(LumiEngine::windowWidth, LumiEngine::windowHeight, LumiEngine::windowTitle,
                                            nullptr, nullptr);

      if (!window)
      {
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Something on window initialize went wrong");
        glfwTerminate();
        return nullptr;
      }

      /* Make the window's context current */
      glfwMakeContextCurrent(window);
      glfwSetFramebufferSizeCallback(window, FramebufferSizeCallback);
      glfwSwapInterval(1);

      const int loadedVersion = gladLoadGL();
      if (loadedVersion == 0)
      {
        LOG_ERROR("Failed to load OpenGL functions with GLAD");
        glfwDestroyWindow(window);
        glfwTerminate();
        return nullptr;
      }

      int flags;
      glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
      if (flags & GL_CONTEXT_FLAG_DEBUG_BIT)
      {
        LOG_DEBUG("initialize debug output");
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(GlDebugOutput, nullptr);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
      }


      return window;
    }
    void GlfwWindow::GlDebugOutput(GLenum source, GLenum type, unsigned int id, GLenum severity, GLsizei lenght,
                                   const char* message, const void* userParam)
    {
      if (id == 131169 || id == 131185 || id == 131218 || id == 131204 || id == 131139) return;

      LOG(LumiCore::Logger::ELogVerbose::ERROR, "---------------");
      LOG(LumiCore::Logger::ELogVerbose::ERROR, "Debug Message ({}): {}", id, message);

      switch (source)
      {
      case GL_DEBUG_SOURCE_API:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Source: API");
        break;
      case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Source: Window System");
        break;
      case GL_DEBUG_SOURCE_SHADER_COMPILER:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Source: Shader Compiler");
        break;
      case GL_DEBUG_SOURCE_THIRD_PARTY:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Source: Third Party");
        break;
      case GL_DEBUG_SOURCE_APPLICATION:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Source: Application");
        break;
      case GL_DEBUG_SOURCE_OTHER:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Source: Other");
        break;
      }

      switch (type)
      {
      case GL_DEBUG_TYPE_ERROR:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Type: Error");
        break;
      case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Type: Deprecated Behavior");
        break;
      case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Type: Undefined Behavior");
        break;
      case GL_DEBUG_TYPE_PORTABILITY:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Type: Portability");
        break;
      case GL_DEBUG_TYPE_PERFORMANCE:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Type: Performance");
        break;
      case GL_DEBUG_TYPE_MARKER:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Type: Marker");
        break;
      case GL_DEBUG_TYPE_PUSH_GROUP:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Type: Push Group");
        break;
      case GL_DEBUG_TYPE_POP_GROUP:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Type: Pop Group");
        break;
      case GL_DEBUG_TYPE_OTHER:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Type: Other");
        break;
      }

      switch (severity)
      {
      case GL_DEBUG_SEVERITY_HIGH:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Serverity: High");
        break;
      case GL_DEBUG_SEVERITY_MEDIUM:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Serverity: Medium");
        break;
      case GL_DEBUG_SEVERITY_LOW:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Serverity: Low");
        break;
      case GL_DEBUG_SEVERITY_NOTIFICATION:
        LOG(LumiCore::Logger::ELogVerbose::ERROR, "Serverity: Notification");
        break;
      }
    }

    void GlfwWindow::FramebufferSizeCallback(GLFWwindow*, int width, int height)
    {
      glViewport(0, 0, width, height);
    }

    void GlfwWindow::GlfwErrorCallback(int error, const char* description)
    {
      LOG(LumiCore::Logger::ELogVerbose::ERROR, "GLFW error ({}): {}", error, description);
    }

    GLFWwindow* GlfwWindow::GetWindow() const
    {
      return m_window;
    }

    void GlfwWindow::SwitchRenderingMode(const int index)
    {
      m_renderingModeIndex = index == -1 || index > 3 ? ++m_renderingModeIndex % 3 : index;

      if (m_renderingModeIndex == 0) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // fill in the triangles
      else if (m_renderingModeIndex == 1) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // draws in wire frame mode
      else glPolygonMode(GL_FRONT_AND_BACK, GL_POINT); // draws vertex points
    }

    void GlfwWindow::RenderPlay(LumiCore::Shaders::ShaderManager& shaderManager, const int activePlayers,
                                std::vector<std::unique_ptr<PlayerStuff::Player>>& players,
                                LumiCore::Resources::AssetManagers& resources,
                                std::shared_ptr<LumiCore::ECS::Systems::RenderSystem> renderSystem,
                                LumiCore::Render::FrameBufferObject& frameBuffer, Editor::Window* editorWindow)
    {
      glClearColor(.1f, .09f, .12f, 1.0f);
      glEnable(GL_DEPTH_TEST);

      glEnable(GL_CULL_FACE);
      glCullFace(GL_BACK);
      glFrontFace(GL_CCW);

      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

#ifdef EDITOR_ENABLED
      ImGui::Begin("Scene");
      ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
      const bool hasValidViewport = viewportPanelSize.x > 1.0f && viewportPanelSize.y > 1.0f;
      ImGui::End();

      int panelWidth = (int)viewportPanelSize.x;
      int panelHeight = (int)viewportPanelSize.y;
#else
      // Framebuffer dimensions can differ from window dimensions on high-DPI displays
      int framebufferWidth = 0;
      int framebufferHeight = 0;
      glfwGetFramebufferSize(m_window, &framebufferWidth, &framebufferHeight);

      const bool hasValidViewport = (float)framebufferWidth > 1.0f && (float)framebufferHeight > 1.0f;

      int panelWidth = framebufferWidth;
      int panelHeight = framebufferHeight;

#endif

      if (hasValidViewport)
      {

#ifdef EDITOR_ENABLED
        if (frameBuffer.GetWidth() != panelWidth || frameBuffer.GetHeight() != panelHeight)
        {
          frameBuffer.Resize(panelWidth, panelHeight);
        }

        // Bind Frame buffer
        frameBuffer.Bind();
#endif
        for (int i = 0; i < activePlayers; ++i)
        {
          PlayerStuff::Player* player = players[i].get();

          // Maybe change view port, then we also need to change the aspect ratio
          player->Camera.SetAspectRatio(UpdateViewPort(panelWidth, panelHeight, i, activePlayers));

          shaderManager.UseShaderProgram(i == 0 ? "default" : "normals");

          shaderManager.SetMat4Uniform("u_View", player->Camera.GetViewMatrix());
          shaderManager.SetMat4Uniform("u_Projection", player->Camera.GetProjectionMatrix());

          renderSystem->Render(shaderManager, resources);
          shaderManager.UnuseShaderProgram();
        }
#ifdef EDITOR_ENABLED
        // UnBind Frame buffer
        frameBuffer.UnBind();
#endif
      }

#ifdef EDITOR_ENABLED
      editorWindow->DrawViewport(&frameBuffer, (float)panelWidth, (float)panelHeight);
#else
      LumiCore::InputSystem::InputSystem::allowInputs = glfwGetWindowAttrib(m_window, GLFW_FOCUSED);
#endif // EDITOR_ENABLED

      glDisable(GL_SCISSOR_TEST);
    }

    float GlfwWindow::UpdateViewPort(int windowWidth, int windowHeight, const int playerIndex, const int activePlayers)
    {
      // DO MATH for dividing up the window into a split screen
      if (windowHeight <= 0 || windowWidth <= 0) return 1.0f;

      const bool isPlayerOne = playerIndex == 0;
      const int halftWidth = windowWidth / 2;

      // BOTTOM X
      const int bottomX = (activePlayers < 2) ? 0 : (isPlayerOne ? 0 : halftWidth);

      // TOP X
      const int topX = (activePlayers < 2) ? windowWidth : (isPlayerOne ? halftWidth : windowWidth);
      const int viewportWidth = topX - bottomX;

      // Change the viewport for the screen
      glViewport(bottomX, 0, viewportWidth, windowHeight);
      glEnable(GL_SCISSOR_TEST);
      glScissor(bottomX, 0, viewportWidth,
                windowHeight); // The area we should divide the screen up, same as the viewport

      if (isPlayerOne) glClearColor(0.3f, .0f, .0f, 1.0f);
      else glClearColor(0.0f, .0f, .3f, 1.0f);

      /// DO THE RENDERING HERE ///
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      // return aspect ratio
      return (float)viewportWidth / (float)windowHeight;
    }

  } // namespace Render

  Renderer::Renderer()
  {
    m_glfwWindow = std::make_unique<Render::GlfwWindow>();

    m_viewPortFrameBuffer = std::make_unique<Render::FrameBufferObject>();
    m_viewPortFrameBuffer->Initialie();

    m_shaderManager = std::make_unique<LumiCore::Shaders::ShaderManager>();
    m_shaderManager->Initialize();

    m_renderSystem = ECS::ECSFacade::GetInstance()->GetSystem<LumiCore::ECS::Systems::RenderSystem>();

    m_editorWindow = std::make_unique<Editor::Window>();

    if (!m_glfwWindow)
    {
      throw std::runtime_error("glfw window could not be initialized");
    }
  }

  Renderer::~Renderer()
  {
    m_viewPortFrameBuffer->CleanUp();
    m_viewPortFrameBuffer.reset();

    m_editorWindow->CleanUp();

    glfwTerminate();
  }

  GLFWwindow* Renderer::GetWindow() const
  {
    return m_glfwWindow->GetWindow();
  }
  Shaders::ShaderManager* Renderer::GetShaderManager() const
  {
    return m_shaderManager.get();
  }
  Editor::Window* Renderer::GetEditorWindow() const
  {
    return m_editorWindow.get();
  }
  Render::FrameBufferObject* Renderer::GetFrameBuffer() const
  {
    return m_viewPortFrameBuffer.get();
  }

  void Renderer::SwitchRenderingMode(const int index /*= -1 */)
  {
    m_glfwWindow->SwitchRenderingMode(index);
  }

  // Render the screen
  void Renderer::RenderPlay(const int activePlayers, std::vector<std::unique_ptr<PlayerStuff::Player>>& players,
                            LumiCore::Resources::AssetManagers& resources)
  {
    m_glfwWindow->RenderPlay(*m_shaderManager, activePlayers, players, resources, m_renderSystem,
                             *m_viewPortFrameBuffer, m_editorWindow.get());
  }

  void Renderer::BeginRender()
  {
    m_editorWindow->BeginDraw();
  }

  void Renderer::EndRender()
  {
    m_editorWindow->EndDraw();
    glfwSwapBuffers(m_glfwWindow->GetWindow());
  };
} // namespace LumiCore

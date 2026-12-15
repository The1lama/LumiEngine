#define STB_IMAGE_IMPLEMENTATION

#include "ComponentTypes.h"
#include "LumiCore/Editor/EditorWindows.h"
#include "LumiCore/HotReload/EcsSystemLib.h"
#include "LumiCore/Render/FrameBuffer.h"
#include "LumiCore/Render/Shader/ShaderResource.h"
#include "LumiCore/Utility/FileUtility.h"
#include "imgui.h"

#include "LumiCore/Camera.h"
#include "LumiCore/ECS/EcsFacade.h"
#include "LumiCore/ECS/Systems/RenderSystem.h"
#include "LumiCore/EngineSettings.h"
#include "LumiCore/InputSystem/InputSystem.h"
#include "LumiCore/ResourceManager.h"
#include "LumiCore/Scene/Objects.h"
#include "LumiCore/Scene/Scene.h"
#include "LumiCore/Scene/SceneManager.h"
#include "LumiCore/assets/Model.h" // This need to be here, else line with reinterpet_cast, a conversion from unsigned int to void* craches
#include "LumiCore/logger/Logger.h"

#include <GLFW/glfw3.h>
#include <format>
#include <glad/glad.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace WindowOpenGL
{
  void GlfwErrorCallback(int error, const char* description)
  {
    LOG(LumiCore::Logger::ELogVerbose::ERROR, "GLFW error ({}): {}", error, description);
  }

  void FramebufferSizeCallback(GLFWwindow*, int width, int height)
  {
    glViewport(0, 0, width, height);
  }

  static int renderingModeIndex;
  void SwitchRenderingMode()
  {
    renderingModeIndex = renderingModeIndex + 1 < 3 ? renderingModeIndex + 1 : 0;

    if (renderingModeIndex == 0) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // fill in the triangles
    else if (renderingModeIndex == 1) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // draws in wire frame mode
    else glPolygonMode(GL_FRONT_AND_BACK, GL_POINT); // draws vertex points
  }

  void GlDebugOutput(GLenum source, GLenum type, unsigned int id, GLenum severity, GLsizei lenght, const char* message,
                     const void* userParam)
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

  GLFWwindow* InitializeWindow()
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
    GLFWwindow* window =
        glfwCreateWindow(LumiEngine::windowWidth, LumiEngine::windowHeight, LumiEngine::windowTitle, nullptr, nullptr);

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
  };
} // namespace WindowOpenGL

namespace Pipeline
{

  // return the aspect ratio
  float UpdateViewPort(int windowWidth, int windowHeight, const int playerIndex, const int activePlayers)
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

  // Render the screen
  void RenderPlay(GLFWwindow* window, LumiCore::Shaders::ShaderManager& shaderManager, const int activePlayers,
                  std::vector<std::unique_ptr<PlayerStuff::Player>>& players, LumiCore::Scene::Scene& scene,
                  LumiCore::Resources::AssetManagers& resources,
                  std::shared_ptr<LumiCore::ECS::Systems::RenderSystem> renderSystem,
                  LumiCore::Render::FrameBufferObject& frameBuffer)
  {

    glClearColor(.1f, .09f, .12f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    ImGui::Begin("Scene");
    ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
    const bool hasValidViewport = viewportPanelSize.x > 1.0f && viewportPanelSize.y > 1.0f;
    ImGui::End();

    int panelWidth = (int)viewportPanelSize.x;
    int panelHeight = (int)viewportPanelSize.y;


    if (hasValidViewport)
    {

      if (frameBuffer.GetWidth() != panelWidth || frameBuffer.GetHeight() != panelHeight)
      {
        frameBuffer.Resize(panelWidth, panelHeight);
      }

      // Bind Frame buffer
      frameBuffer.Bind();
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
      // UnBind Frame buffer
      frameBuffer.UnBind();

      // Draw ImGui window for Scene

      ImGui::Begin("Scene");

      unsigned int textureId = frameBuffer.GetColorTexture();

      LumiCore::InputSystem::InputSystem::allowInputs = ImGui::IsWindowFocused();

      ImGui::Image(reinterpret_cast<void*>(textureId), ImVec2(viewportPanelSize.x, viewportPanelSize.y), ImVec2(0, 1),
                   ImVec2(1.0f, 0.0f));

      ImGui::End();
    }
    glDisable(GL_SCISSOR_TEST);
  };

} // namespace Pipeline

void CheckDirtyFlags(LumiCore::Shaders::ShaderManager* shaderManager, LumiCore::LoadExtern::EcsSystemLib& lib,
                     LumiCore::Resources::AssetManagers& resources)
{

  // Check if we have updated the dll file, i.e. recompiled it
  auto dllLastUpdatedTime = LumiCore::Utility::GetFileModifiedDateTime(lib.PathToResource + lib.FileName);
  if (lib.LastUpdated != dllLastUpdatedTime)
  {
    // replace the old dll file with the new one
    LOG_DEBUG("Player System dll file has been changed, updating it...");

    if (!LumiCore::LoadExtern::ReloadLibrary(lib))
    {
      throw std::runtime_error("Could not load in new functions from systemDll");
    }
    LOG_INFO("Reloaded systemDll file successfully");
  }

  // Checks if the shader files is dirty and if they are they are flagged swell's the programs that are using the shader
  for (auto* shader : shaderManager->GetAllShaders())
  {
    auto lastTime = LumiCore::Utility::GetFileModifiedDateTime(shader->PathToResource + shader->FileName);
    shader->DirtyFlagg = shader->LastUpdated != lastTime;

    // Tag the shader program with dirty
    if (shader->DirtyFlagg)
    {
      for (auto* prog : shaderManager->GetShaderProgramsWithShader(shader->PathToResource + shader->FileName))
      {
        prog->DirtyFlagg = true;
      }
    }
  }

  // Get All resources that are loaded, check if we should tag them with dirty
  for (auto* model : resources.Models.GetAllResources())
  {
    if (!model->IsValid()) continue;

    auto modelLast =
        LumiCore::Utility::GetFileModifiedDateTime(model->GetData().PathToResource + model->GetData().FileName);
    model->GetData().DirtyFlagg = model->GetData().LastUpdated != modelLast;
  }

  // Get All resources that are loaded, check if we should tag them with dirty
  for (auto* texture : resources.Textures.GetAllResources())
  {
    auto texLast =
        LumiCore::Utility::GetFileModifiedDateTime(texture->GetData().PathToResource + texture->GetData().FileName);
    texture->GetData().DirtyFlagg = texture->GetData().LastUpdated != texLast;
  }
}

int main()
{
  LOG(LumiCore::Logger::ELogVerbose::INFO, "Debugger initialized");

  GLFWwindow* window = WindowOpenGL::InitializeWindow();
  if (!window)
  {
    LOG_ERROR("Could not Initialize OpenGL or Window");
    return -1;
  }

  LOG_INFO("OpenGL: {}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
  LOG_INFO("Renderer: {}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

  // Initialize ECS and register components that we can use
  auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();
  ecs->Initialize();

  LumiCore::Shaders::ShaderManager shaderManager;
  shaderManager.Initialize();

  auto renderSystem = ecs->GetSystem<LumiCore::ECS::Systems::RenderSystem>();

  auto systemDll = LumiCore::LoadExtern::LoadLibrary();

  // This needs to be called before we initialize ImGui. So that ImGui callbacks does not get
  // ignored. Such as Backspace, CTRL
  //
  // Initializes Input system so it is a singleton should only need to do once
  auto& inputManager = LumiCore::InputSystem::InputSystem::GetInstance()->Initialize(window);

  Editor::Window imGuiWindows(window);

  LumiCore::Scene::SceneManager sceneManager;

  imGuiWindows.Initialize(&sceneManager);

  sceneManager.Initialize();
  {
    const std::vector<std::string> allscenes = sceneManager.GetAllScenes();
    std::string level = std::string("cats.lscene"); // main.lscene // guy.lscene // cats.lscene
    sceneManager.SwitchScene(level);
  }
  sceneManager.CreateNewPlayer();

  LumiCore::Resources::AssetManagers resources;

  ///////////////

  LumiCore::Render::FrameBufferObject viewPortFrameBuffer;
  viewPortFrameBuffer.Initialie();

  ///////////////

  bool focusLastFrame{false};
  /* Loop until the user closes the window */
  while (!glfwWindowShouldClose(window))
  {
    float runningTime = (float)glfwGetTime();

    const bool hasFocus = imGuiWindows.HasWindowFocus(window);
    if (hasFocus && !focusLastFrame)
    {
      LOG_INFO("Got window focus");
      // do check bout dirty flags
      CheckDirtyFlags(&shaderManager, systemDll, resources);
    }
    focusLastFrame = hasFocus;

    imGuiWindows.BeginDraw();

    //////////////////////
    //// Handle input ////
    //////////////////////

    // need to call update so that we can send out the event for the different key states
    inputManager.Update();

    //////////////////////
    //// Handle Logic ////
    //////////////////////

    systemDll.Functions.PlayerIntent(ecs, sceneManager.GetAllPlayers());

    //////////////////////////
    //// Handle Rendering ////
    //////////////////////////

    /* Render here */
    Pipeline::RenderPlay(window, shaderManager, (int)sceneManager.GetAllPlayerCount(), sceneManager.GetAllPlayers(),
                         sceneManager.GetCurrentScene(), resources, renderSystem, viewPortFrameBuffer);

    imGuiWindows.EndDraw();
    glfwSwapBuffers(window);
  }

  imGuiWindows.CleanUp();
  viewPortFrameBuffer.CleanUp();

  // Clean up all of the keybinds we have added
  LumiCore::InputSystem::InputSystem::GetInstance()->Reset();

  glfwTerminate();
  return 0;
}

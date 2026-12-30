#include "EditorWindows.h"

#include "../ComponentTypes.h"
#include "../ECS/EcsFacade.h"
#include "../ECS/Systems/ImGuiSystem.h"
#include "../InputSystem/InputSystem.h"
#include "../Scene/SceneManager.h"
#include "../logger/Logger.h"

#include "GLFW/glfw3.h"

#include "Render/FrameBuffer.h"
#include "Utility/FileUtility.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "imgui_stdlib.h"

#include <string>

namespace Editor
{
  void Window::Initialize(GLFWwindow* window)
  {
    m_sceneManagerCache = LumiCore::Scene::SceneManager::GetInstance();

    //// ImGui Initialization ////
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    //
    // check if there is a imgui config/ else load in the default in
    if (!LumiCore::Utility::IsValidFile("imgui.ini"))
    {
      LOG_WARNING("Could not find imgui config. Loading in the default layout.");
      ImGui::LoadIniSettingsFromDisk("imgui_default.ini");
    }

    m_io = &ImGui::GetIO();
    m_io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard control
    m_io->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad; // Enable Gamepad control
    m_io->ConfigFlags |= ImGuiConfigFlags_DockingEnable; // Enable Docking Branch
    m_io->ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

    // Window Flags
    m_windowFlags |= ImGuiWindowFlags_MenuBar;

    ImGuiStyle& style = ImGui::GetStyle();
    if (m_io->ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
      style.WindowRounding = 0.0f;
      style.Colors[ImGuiCol_WindowBg].w = 1.0f;
    }

    // The second parameter will install GLFW callbacks and chain them to ImGui
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init();

    auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();
    ecs->RegisterSystem<LumiCore::ECS::Systems::ImGuiSystem>();
    m_hierarchySystem = ecs->GetSystem<LumiCore::ECS::Systems::ImGuiSystem>();

    LumiCore::ECS::Signature imguiSignature;
    imguiSignature.set(ecs->GetComponentType<LumiCore::Transform>());
    ecs->SetSystemSignature<LumiCore::ECS::Systems::ImGuiSystem>(imguiSignature);
  }

  void Window::CleanUp()
  {
    m_sceneManagerCache = nullptr;

    // Shutdown for ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
  }

  bool Window::HasWindowFocus(GLFWwindow* window)
  {
    return glfwGetWindowAttrib(window, GLFW_FOCUSED);
  }

  void Window::DrawViewport(const LumiCore::Render::FrameBufferObject* frameBuffer, const float sizeX,
                            const float sizeY)
  {
    // Draw ImGui window for Scene
    ImGui::Begin("Scene");

    unsigned int textureId = frameBuffer->GetColorTexture();

    LumiCore::InputSystem::InputSystem::allowInputs = ImGui::IsWindowFocused();

    ImGui::Image(reinterpret_cast<void*>(textureId), ImVec2(sizeX, sizeY), ImVec2(0, 1), ImVec2(1.0f, 0.0f));

    ImGui::End();
  }

  void Window::EndDraw()
  {
    // End ImGui frame and draws the ImGui frames
    ImGui::Render();

    if (m_io->ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
      GLFWwindow* backup_current_context = glfwGetCurrentContext();

      ImGui::UpdatePlatformWindows();
      ImGui::RenderPlatformWindowsDefault();

      glfwMakeContextCurrent(backup_current_context);
    }
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  }

  void Window::BeginDraw()
  {
    // Start ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

#ifdef EDITOR_ENABLED
    Toolbar();

    if (m_showHierarchy) Hierarchy();
    if (m_showInspector) Inspector();
    if (m_showConsole) Console();
    if (m_showStats) Stats();
#endif // EDITOR_
  }

  void Window::Toolbar()
  {
    bool openSaveAsPopup = false;
    if (ImGui::BeginMainMenuBar())
    {
      if (ImGui::BeginMenu("File"))
      {
        ShowOpenScene();

        // The second string is a hint text. Could show the keybind for the "button"
        if (ImGui::MenuItem("Save Scene", "Ctrl+S"))
        {
          LOG_DEBUG("Saving scene");
          m_sceneManagerCache->SaveActiveScene();
        }
        // The second string is a hint text. Could show the keybind for the "button"
        if (ImGui::MenuItem("Save Ass ..."))
        {
          LOG_DEBUG("Save ass...");
          openSaveAsPopup = true;
        }


        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Options"))
      {
        // Toggle split screen
        if (ImGui::MenuItem("Toggle Splitscreen"))
        {
          m_sceneManagerCache->GetAllPlayerCount() == 2 ? m_sceneManagerCache->RemovePlayer(1)
                                                        : m_sceneManagerCache->CreateNewPlayer();
        }

        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Windows"))
      {
        ImGui::Checkbox("Show Hierarchy", &m_showHierarchy);
        ImGui::Checkbox("Show Inspector", &m_showInspector);
        ImGui::Checkbox("Show Console", &m_showConsole);
        ImGui::Checkbox("Show Stats", &m_showStats);

        ImGui::EndMenu();
      }

      ImGui::EndMainMenuBar();
    }

    if (openSaveAsPopup)
    {
      ImGui::OpenPopup("SaveAss?");
    }

    ImVec2 centerPos = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(centerPos, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

    if (ImGui::BeginPopupModal("SaveAss?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
      static std::string popupText;
      if (ImGui::IsWindowAppearing())
      {
        popupText = "Type in the name/path that you want to save the file to";
      }
      ImGui::Text("%s", popupText.c_str());
      ImGui::Separator();

      static std::string saveFilePath;

      if (ImGui::InputTextWithHint("", "Save file path", &saveFilePath, ImGuiInputTextFlags_EnterReturnsTrue) ||
          ImGui::Button("OK", ImVec2(120, 0)))
      {
        // Save scene to file path given
        popupText = popupText + "\n\nSave file/path cannot be empty!!!";
        if (!saveFilePath.empty())
        {
          m_sceneManagerCache->SaveActiveScene("assets/scenes/" + saveFilePath);
          ImGui::CloseCurrentPopup();
        }
      }
      ImGui::SameLine();
      if (ImGui::Button("CANCEL", ImVec2(120, 0)) || ImGui::IsKeyPressed(ImGuiKey_Escape))
      {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }
  }

  void Window::Hierarchy()
  {

    ImGui::Begin("Hierarchy", &m_showHierarchy);
    m_hierarchySystem->ListAllPlacedEntities(m_selectedEntity);

    ImGui::Dummy(ImGui::GetContentRegionAvail());
    if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
    {
      m_selectedEntity = 0;
    }
    ImGui::End();
  }

  void Window::Inspector()
  {
    ImGui::Begin("Inspector");

    auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();

    // This is a check that the entity is alive
    if (ecs->IsValidEntity(m_selectedEntity))
    {
      // Transform component, should always be on
      ecs->GetComponent<LumiCore::Transform>(m_selectedEntity).DrawInspector();

      ImGui::Separator();

      // Model Component
      if (ecs->EntityHasComponent<LumiCore::ModelComponent>(m_selectedEntity))
      {
        ecs->GetComponent<LumiCore::ModelComponent>(m_selectedEntity).DrawInspector();

        ImGui::PushID(2);
        if (ImGui::Button("Remove Component model"))
        {
          ecs->RemoveComponent<LumiCore::ModelComponent>(m_selectedEntity);
        }
        ImGui::PopID();
      }

      // PlayerComponent
      bool isPlayerOne{false};
      if (ecs->EntityHasComponent<LumiCore::PlayerComponent>(m_selectedEntity))
      {
        ImGui::Separator();

        auto playerComp = ecs->GetComponent<LumiCore::PlayerComponent>(m_selectedEntity);
        playerComp.DrawInspector();
        isPlayerOne = playerComp.Id == 0;

        ImGui::PushID(3);
        if (!isPlayerOne && ImGui::Button("Remove Component player"))
        {
          ecs->RemoveComponent<LumiCore::PlayerComponent>(m_selectedEntity);
        }
        ImGui::PopID();
      }

      // Add component, Remove Entity
      ImGui::Separator();

      if (ImGui::BeginCombo("", "Add Component"))
      {
        static ImGuiTextFilter filter;
        if (ImGui::IsWindowAppearing())
        {
          ImGui::SetKeyboardFocusHere();
          filter.Clear();
        }

        ImGui::SetNextItemShortcut(ImGuiMod_Ctrl | ImGuiKey_F);
        ImGui::SetNextItemWidth(-FLT_MIN);
        filter.Draw();

        auto components = ecs->GetAllComponentByString();
        for (int i = 0; i < components.size(); ++i)
        {
          const std::string component = components[i];
          if (filter.PassFilter(component.c_str()))
          {
            if (ImGui::Selectable(component.c_str()))
            {
              if (!ecs->EntityHasComponent(m_selectedEntity, component))
              {
                LOG_INFO("Adding Component {} to entity", component);
                ecs->AddComponent(m_selectedEntity, component);
              }
            }
          }
          //
        }
        ImGui::EndCombo();
      }

      ImGui::SameLine();
      ImGui::BeginDisabled(isPlayerOne);
      if (ImGui::Button("Delete Entity"))
      {
        ecs->DestroyEntity(m_selectedEntity);
      }
      ImGui::EndDisabled();
    }

    // makes the dead space under the imgui "widgets" clickable, to beable to do stuff
    ImGui::Dummy(ImGui::GetContentRegionAvail());
    if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
    {
      int foo = 0;
    }
    ImGui::End();
    //
  }

  void Window::Console()
  {
    LumiCore::Logger::Logger::GetInstance()->DrawLogWindow();
  }

  void Window::ShowOpenScene()
  {
    if (ImGui::BeginMenu("Open Scene"))
    {
      std::vector<std::string> sceneList = m_sceneManagerCache->GetAllScenes();

      for (int i = 0; i < sceneList.size(); ++i)
      {
        std::string name = sceneList[i];
        ImGui::PushID(i);
        if (ImGui::MenuItem(name.c_str()))
        {
          // Switch the scene
          m_sceneManagerCache->SwitchScene(name);
        }
        ImGui::PopID();
      }
      ImGui::EndMenu();
    } // If- statement
      //
  }

  void Window::Stats()
  {
    ImGui::Begin("Stats");

    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / m_io->Framerate, m_io->Framerate);

    ImGui::End();
  }
} // namespace Editor
//
//

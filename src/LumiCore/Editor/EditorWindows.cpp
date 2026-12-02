#include "EditorWindows.h"

#include "../ECS/EcsFacade.h"
#include "../ECS/Systems/ImGuiSystem.h"
#include "../logger/Logger.h"
#include "imgui.h"

namespace Editor
{
  Window::Window()
  {
    auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();
    m_hierarchySystem = ecs->RegisterSystem<LumiCore::ECS::Systems::ImGuiSystem>();

    LumiCore::ECS::Signature imguiSignature;
    imguiSignature.set(ecs->GetComponentType<LumiCore::Transform>());
    ecs->SetSystemSignature<LumiCore::ECS::Systems::ImGuiSystem>(imguiSignature);
  }

  void Window::Hierarchy()
  {

    if (m_showHierarchy)
    {
      ImGui::Begin("Hierarchy", &m_showHierarchy);
      m_hierarchySystem->ListAllPlacedEntities(m_selectedEntity);
      ImGui::End();
    }
  }

  void Window::Inspector()
  {
    ImGui::Begin("Inspector");

    auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();

    if (ecs->IsValidEntity(m_selectedEntity))
    {

      // Get all components that the entity has

      // Then display it in the Inspector Window

      ecs->GetComponent<LumiCore::Transform>(m_selectedEntity).DrawInspector();

      ImGui::Separator();

      if (ecs->EntityHasComponent<LumiCore::ModelComponent>(m_selectedEntity))
      {
        ecs->GetComponent<LumiCore::ModelComponent>(m_selectedEntity).DrawInspector();
      }

      ImGui::Separator();

      if (ecs->EntityHasComponent<LumiCore::PlayerComponent>(m_selectedEntity))
      {
        ecs->GetComponent<LumiCore::PlayerComponent>(m_selectedEntity).DrawInspector();
      }
    }

    ImGui::End();
    //
  }

  void Window::Console()
  {
    LumiCore::Logger::Logger::GetInstance()->DrawLogWindow();
  }

  void Window::DrawWindows()
  {
    Hierarchy();
    Inspector();
    Console();
  }

} // namespace Editor

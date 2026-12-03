#include "EditorWindows.h"

#include "../ECS/EcsFacade.h"
#include "../ECS/Systems/ImGuiSystem.h"
#include "../logger/Logger.h"
#include "imgui.h"
#include <cfloat>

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
      }
      ImGui::PushID(2);
      if (ImGui::Button("Remove Component"))
      {
        ecs->RemoveComponent<LumiCore::ModelComponent>(m_selectedEntity);
      }
      ImGui::PopID();

      // PlayerComponent
      bool isPlayerOne{false};
      if (ecs->EntityHasComponent<LumiCore::PlayerComponent>(m_selectedEntity))
      {
        ImGui::Separator();

        auto playerComp = ecs->GetComponent<LumiCore::PlayerComponent>(m_selectedEntity);
        playerComp.DrawInspector();
        isPlayerOne = playerComp.Id == 0;

        ImGui::PushID(3);
        if (!isPlayerOne && ImGui::Button("Remove Component"))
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

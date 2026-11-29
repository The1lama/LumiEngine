#include "ImGuiSystem.h"

#include "../EcsFacade.h"
#include "imgui.h"


namespace LumiCore::ECS::Systems
{

  void LumiCore::ECS::Systems::ImGuiSystem::ListAllPlacedEntities()
  {

    auto* ecs = ECSFacade::GetInstance();
    ImGui::Text("Entities alive: %zu", ecs->GetAliveEntities().size());

    if (ImGui::CollapsingHeader("Entities", m_collapseEntityHeader))
    {

      for (const auto entity : Entities)
      {
        LumiCore::Transform transform = ecs->GetComponent<LumiCore::Transform>(entity);
        LumiCore::NameComponent entityName = ecs->GetComponent<LumiCore::NameComponent>(entity);

        std::string entityTransform =
            std::format("{}: pos {},{},{}: rot {},{},{}: scale: {},{},{}", entityName.Name, transform.Position.x,
                        transform.Position.y, transform.Position.z, transform.Rotation.x, transform.Rotation.y,
                        transform.Rotation.z, transform.Scale.x, transform.Scale.y, transform.Scale.z);
        ImGui::Text("%s", entityTransform.c_str());
      }
    }
  }

} // namespace LumiCore::ECS::Systems

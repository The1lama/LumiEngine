#include "ImGuiSystem.h"

#include "../EcsFacade.h"
#include "imgui.h"


namespace LumiCore::ECS::Systems
{

  void LumiCore::ECS::Systems::ImGuiSystem::ListAllPlacedEntities(Entity& selectedReference)
  {
    auto* ecs = ECSFacade::GetInstance();
    ImGui::Text("Entity Count: %zu", ecs->GetAliveEntities().size());
    ImGui::Separator();

    int index{0};
    for (const auto entity : Entities)
    {
      ImGui::PushID(index);

      LumiCore::Transform transform = ecs->GetComponent<LumiCore::Transform>(entity);

      if (ImGui::Selectable(transform.Name.c_str()))
      {
        LOG_WARNING("{} has been clicked", transform.Name);
        selectedReference = entity;
      }

      /*
      std::string entityTransform =
          std::format("{}: pos {},{},{}: rot {},{},{}: scale: {},{},{}", transform.Name, transform.Position.x,
                      transform.Position.y, transform.Position.z, transform.Rotation.x, transform.Rotation.y,
                      transform.Rotation.z, transform.Scale.x, transform.Scale.y, transform.Scale.z);
      ImGui::Text("%s", entityTransform.c_str());
      */
      ++index;

      ImGui::PopID();
    }
  }

} // namespace LumiCore::ECS::Systems

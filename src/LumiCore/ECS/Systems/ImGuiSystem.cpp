#include "ImGuiSystem.h"

#include "../../ComponentTypes.h"
#include "../EcsFacade.h"
#include "imgui.h"


namespace LumiCore::ECS::Systems
{

  void LumiCore::ECS::Systems::ImGuiSystem::ListAllPlacedEntities(Entity& selectedReference)
  {
    auto* ecs = ECSFacade::GetInstance();
    ImGui::Text("Entity Count: %zu", ecs->GetAliveEntities().size());
    ImGui::SameLine();
    if (ImGui::Button("Spawn Entity"))
    {
      auto entity = ecs->CreateEntity();
      ecs->AddComponent(entity, LumiCore::Transform());
    }

    ImGui::Separator();

    static ImGuiTextFilter filter;
    if (ImGui::IsWindowAppearing())
    {
      ImGui::SetKeyboardFocusHere();
      filter.Clear();
    }

    ImGui::SetNextItemShortcut(ImGuiMod_Ctrl | ImGuiKey_F);
    ImGui::SetNextItemWidth(255);
    if (ImGui::InputTextWithHint("##filter", "Search for Entity...", filter.InputBuf, IM_ARRAYSIZE(filter.InputBuf)))
      filter.Build();


    int index{0};
    for (const auto entity : Entities)
    {
      LumiCore::Transform transform = ecs->GetComponent<LumiCore::Transform>(entity);

      if (!filter.PassFilter(transform.Name.c_str())) continue;

      ImGui::PushID(index);
      if (ImGui::Selectable(transform.Name.c_str()))
      {
        LOG_WARNING("{} has been clicked", transform.Name);
        selectedReference = entity;
      }

      ++index;
      ImGui::PopID();
    }
  }

} // namespace LumiCore::ECS::Systems

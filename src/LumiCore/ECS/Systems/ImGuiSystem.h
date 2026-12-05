#pragma once

#include "../ECSTypes.h"
#include "../System.h"


namespace LumiCore::ECS::Systems
{

  class ImGuiSystem : public BaseSystem
  {

  public:
    void ListAllPlacedEntities(Entity& selectedReference);
  };

} // namespace LumiCore::ECS::Systems

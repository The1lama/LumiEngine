#pragma once

#include "../System.h"


namespace LumiCore::ECS::Systems
{

  class ImGuiSystem : public BaseSystem
  {
  private:
    bool m_collapseEntityHeader{false};

  public:
    void ListAllPlacedEntities();
  };

} // namespace LumiCore::ECS::Systems

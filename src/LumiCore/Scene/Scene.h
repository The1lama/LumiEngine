#pragma once

#include "../ComponentTypes.h"

#include <cstdint>
#include <glm/vec3.hpp>
#include <string>

namespace LumiCore
{
  namespace ECS
  {
    using Entity = std::uint32_t;

    class ECSFacade;
  } // namespace ECS
} // namespace LumiCore

namespace LumiCore::Scene
{

  struct Scene
  {
  public:
    // Scene Info //
    std::string SceneName;
    std::string FilePath;

    std::vector<LumiCore::Transform> SpawnPoints;
    LumiCore::Transform GoalPosition;

    void Cleanup();

    LumiCore::Transform GetSpawnTransformByIndex(const int index);
  };

} // namespace LumiCore::Scene

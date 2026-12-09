#pragma once

#include "../ComponentTypes.h"

#include <glm/vec3.hpp>
#include <string>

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

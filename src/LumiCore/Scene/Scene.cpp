#include "Scene.h"

#include "../ECS/ECSTypes.h"
#include "../ECS/EcsFacade.h"
#include "../logger/Logger.h"

namespace LumiCore::Scene
{

  void Scene::Cleanup()
  {
    auto* ecs = ECS::ECSFacade::GetInstance();
    auto entities = ecs->GetAliveEntities();

    LOG_DEBUG("Cleaning up scene with {} amount of entities", ecs->GetAliveEntities().size());
    for (auto entity : entities)
    {
      ecs->DestroyEntity(entity);
    }
  }

  Transform Scene::GetSpawnTransformByIndex(const int index)
  {
    return SpawnPoints[index % SpawnPoints.size()];
  }


} // namespace LumiCore::Scene

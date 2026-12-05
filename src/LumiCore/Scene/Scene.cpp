#include "Scene.h"

#include "../ComponentTypes.h"
#include "../ECS/EcsFacade.h"
#include "../logger/Logger.h"

namespace LumiCore::Scene
{

  void Scene::Cleanup()
  {
    auto* ecs = ECS::ECSFacade::GetInstance();

    LOG_DEBUG("Cleaning up scene with {} amount of entities", ecs->GetAliveEntities().size());

    auto entities = ecs->GetAliveEntities();
    for (int i = (int)entities.size(); i-- > 0;)
    {
      ecs->DestroyEntity(entities[i]);
    }
  }

  Transform Scene::GetSpawnTransformByIndex(const int index)
  {
    return SpawnPoints[index % SpawnPoints.size()];
  }


} // namespace LumiCore::Scene

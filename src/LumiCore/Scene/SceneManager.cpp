#include "SceneManager.h"

#include <format>
#include <memory>

#include "../ComponentTypes.h"
#include "../ECS/EcsFacade.h"
#include "../Utility/SceneSerializer.h"

#include "Objects.h"
#include "Scene.h"

namespace LumiCore::Scene
{

  bool SceneManager::LoadInScenes()
  {
    for (const auto& entry : std::filesystem::directory_iterator(SceneDirectory))
    {
      std::filesystem::path path = entry.path();
      if (entry.path().extension().string() == ".lscene")
      {
        m_sceneNames.emplace_back(path.filename().string());
      }
    }
    return !m_sceneNames.empty();
  }

  const std::vector<std::string>& SceneManager::GetAllScenes()
  {
    m_sceneNames.clear();
    LoadInScenes();
    return m_sceneNames;
  }

  const Scene& SceneManager::SwitchScene(std::string& sceneName)
  {
    auto newScene = Utility::Scene::SceneSerializer::LoadSceneFromFile(SceneDirectory + sceneName);

    if (!newScene)
    {
      // Did not load in new scene do some error handling
      m_currentScene = Utility::Scene::SceneSerializer::GenerateDefaultScene(SceneDirectory + "DefaultScene.lscene");
    }
    else
    {
      m_currentScene = newScene.value();
    }

    RegeneratePlayers();
    return m_currentScene;
  }

  ///// Player Stuff //////
  void SceneManager::RegeneratePlayers()
  {
    auto* ecs = ECS::ECSFacade::GetInstance();

    for (unsigned int i = 0; i < m_activePlayers.size(); ++i)
    {
      auto entity = ecs->CreateEntity();

      Transform transform = GetCurrentScene().GetSpawnTransformByIndex((int)i);
      transform.Name = std::format("Player {}", i);

      ecs->AddComponent(entity, PlayerComponent{i});
      ecs->AddComponent(entity, transform);
      ecs->AddComponent(entity, ModelComponent{"assets/objects/cat/Maxwell.obj", "---"});

      auto& player = m_activePlayers[i];
      player->EntityId = entity;

      LOG_DEBUG("Regenerated player {}. Player amount: {}", i, m_activePlayers.size());
    }
  }

  PlayerStuff::Player* SceneManager::GetPlayerByIndex(const unsigned int index)
  {
    return m_activePlayers[index].get();
  }

  void SceneManager::CreateNewPlayer()
  {
    if (m_activePlayers.size() > 2) return;

    auto* ecs = ECS::ECSFacade::GetInstance();

    auto entity = ecs->CreateEntity();
    const unsigned int playerIndex = m_activePlayers.size();
    Transform transform = GetCurrentScene().GetSpawnTransformByIndex((int)playerIndex);
    transform.Name = std::format("Player {}", playerIndex);

    ecs->AddComponent(entity, PlayerComponent{playerIndex});
    ecs->AddComponent(entity, transform);
    ecs->AddComponent(entity, ModelComponent{"assets/objects/cat/Maxwell.obj", "---"});

    m_activePlayers.emplace_back(std::make_unique<PlayerStuff::Player>(entity, playerIndex));

    LOG_DEBUG("Created new entity for player: {}. Player amount: {}", entity, m_activePlayers.size());
  }

  void SceneManager::RemovePlayer(const int index)
  {
    // Don't do anything if the index is on player 1 or the player vector is bigger than index
    if (m_activePlayers.size() < index || index == 0) return;
    auto* ecs = ECS::ECSFacade::GetInstance();

    ecs->DestroyEntity(m_activePlayers[index]->EntityId);
    m_activePlayers.erase(m_activePlayers.begin() + index);
  }

} // namespace LumiCore::Scene

#include "SceneManager.h"

#include <filesystem>
#include <format>

#include "../ComponentTypes.h"
#include "../ECS/EcsFacade.h"
#include "../Utility/Serializer/SceneSerializer.h"

#include "Objects.h"
#include "Scene.h"

namespace LumiCore::Scene
{
  SceneManager::SceneManager()
  {
    m_currentScene = std::make_unique<Scene>();
  }

  SceneManager::~SceneManager() = default;

  void SceneManager::Shutdown()
  {
    if (!m_currentScene) return;
    m_currentScene->Cleanup();
    m_currentScene.reset();
  }

  bool SceneManager::SaveActiveScene(const std::string& path)
  {
    if (!m_currentScene)
    {
      LOG_CRITICAL("Does not have a valid current scene pointer");
      return false;
    }

    Utility::Serializer::SceneSerializer scene(*m_currentScene);
    if (!scene.SaveSceneToFile(path))
    {
      LOG_CRITICAL("Could not save file to {}", path);
      return false;
    }

    m_currentSceneFilePath = path;
    LOG_INFO("Saved {} scene to file {}", m_currentScene->SceneName, path);
    return true;
  }

  bool SceneManager::SaveActiveScene()
  {
    if (m_currentSceneFilePath.empty())
    {
      LOG_CRITICAL("Current scene file path is empty");
      return false;
    }
    return SaveActiveScene(m_currentSceneFilePath);
  }

  bool SceneManager::LoadInScenes()
  {
    for (const auto& entry : std::filesystem::recursive_directory_iterator(SceneDirectory))
    {
      std::filesystem::path path = entry.path();
      if (entry.path().extension().string() == ".lscene")
      {
        m_sceneNames.emplace_back(Utility::ReplaceAllChar(path.string(), "assets/scenes/", ""));
      }
    }
    return !m_sceneNames.empty();
  }

  const Scene* SceneManager::GetCurrentScene()
  {
    return m_currentScene.get();
  }


  const std::vector<std::string>& SceneManager::GetAllScenes()
  {
    m_sceneNames.clear();
    LoadInScenes();
    return m_sceneNames;
  }

  const Scene* SceneManager::SwitchScene(const std::string& sceneName)
  {
    m_currentScene->Cleanup();
    m_currentSceneFilePath = "";


    Utility::Serializer::SceneSerializer scene(*m_currentScene);
    if (!scene.LoadSceneFromFile(SceneDirectory + sceneName))
    {
      // Did not load in new scene do some error handling
      scene.GenerateDefaultScene(SceneDirectory + "DefaultScene.lscene");
    }

    m_currentSceneFilePath = m_currentScene->FilePath;
    RegeneratePlayers();
    return m_currentScene.get();
  }
  ///
  ///// Player Stuff //////
  void SceneManager::RegeneratePlayers()
  {
    auto* ecs = ECS::ECSFacade::GetInstance();

    for (unsigned int i = 0; i < m_activePlayers.size(); ++i)
    {
      auto entity = ecs->CreateEntity();

      Transform transform = m_currentScene->GetSpawnTransformByIndex((int)i);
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
    Transform transform = m_currentScene->GetSpawnTransformByIndex((int)playerIndex);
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

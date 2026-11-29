#include "SceneManager.h"

#include <format>
#include <memory>

#include "../ComponentTypes.h"
#include "../ECS/EcsFacade.h"
#include "../Utility.h"
#include "Objects.h"
#include "Scene.h"

namespace LumiCore::Scene
{

  void SceneManager::GenerateNewScene()
  {
    const std::string sceneName = "Default Level";
    const std::string fileName = std::format("{}.lscene", LumiCore::Utility::ReplaceAllChar(sceneName, " ", "_"));
    const std::string filePathName = std::string(std::format("{}{}", SceneDirectory, fileName));

    std::ofstream fs;
    fs.open(filePathName.c_str());

    fs << std::format("o {}\n", sceneName);

    fs << "# Position Rotation\n";
    fs << "sp  1,1,0  90,0,0\n";
    fs << "sp -8,1,0 -90,0,0\n";

    fs << "# Position\n";
    fs << "gp 8,1,0\n";

    fs << "STATIC\n";
    fs << "# Model_Name           Texture_Name   POS   ROTATION     SCALE\n";
    fs << "e engine/Plane.obj      noise.jpg    0,-4,0   0,0,0   20.0,20.0,20.0\n";
    fs << "e engine/Cube.obj       uvTest.png   0,0,0    0,0,0   2,2,1\n";
    fs << "e guy/MaleVillager.obj  NONE         4,1,1    0,0,0   1,1,1\n";
    fs << "END\n";

    fs.close();

    LOG_INFO("Scene file generated: {}", filePathName);
    m_sceneNames.emplace_back(fileName);
  }

  bool SceneManager::LoadInScenes()
  {
    for (const auto& entry : std::filesystem::directory_iterator(SceneDirectory))
    {
      std::filesystem::path path = entry.path();
      if (entry.path().extension().string() == ".lscene")
      {
        m_sceneNames.emplace_back(path.filename().string());
        // LOG_INFO("Scene file found: {}", path.filename().string());
      }
    }
    return !m_sceneNames.empty();
  }

  const std::vector<std::string>& SceneManager::GetAllScenes()
  {
    m_sceneNames.clear();
    if (!LoadInScenes()) GenerateNewScene();
    return m_sceneNames;
  }

  const Scene* SceneManager::SwitchScene(std::string& sceneName)
  {
    if (!LumiCore::Utility::ContainsInVector(m_sceneNames, sceneName))
    {
      LOG_CRITICAL("Could not find scene {}   Loading in default scene...", sceneName);

      sceneName = "Default_Level.lscene";
      if (!LumiCore::Utility::ContainsInVector(m_sceneNames, sceneName)) GenerateNewScene();
    }

    if (m_currentScene) m_currentScene->Cleanup();
    m_currentScene.reset();

    m_currentScene = std::make_unique<Scene>();
    m_currentScene->Initialize(SceneDirectory + sceneName);
    RegeneratePlayers();

    return m_currentScene.get();
  }

  ///// Player Stuff //////
  void SceneManager::RegeneratePlayers()
  {
    auto* ecs = ECS::ECSFacade::GetInstance();

    for (unsigned int i = 0; i < m_activePlayers.size(); ++i)
    {
      auto entity = ecs->CreateEntity();

      Transform transform = GetCurrentScene().GetSpawnTransformByIndex((int)i);
      ecs->AddComponent(entity, PlayerComponent{i});
      ecs->AddComponent(entity, transform);
      ecs->AddComponent(entity, ModelComponent{"assets/objects/cat/Maxwell.obj"});
      ecs->AddComponent(entity, NameComponent{std::format("Player {}", i)});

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

    ecs->AddComponent(entity, PlayerComponent{playerIndex});
    ecs->AddComponent(entity, transform);
    ecs->AddComponent(entity, ModelComponent{"assets/objects/cat/Maxwell.obj"});
    ecs->AddComponent(entity, NameComponent{std::format("Player {}", playerIndex)});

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

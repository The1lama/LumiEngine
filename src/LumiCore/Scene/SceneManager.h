#pragma once

#include "../ECS/ECSTypes.h"
#include "../LumiCore.fwd.h"
#include "Utility/Classes/Singleton.h"

#include <memory>
#include <vector>


namespace LumiCore::Scene
{

  class SceneManager : public Utility::Class::Singleton<SceneManager>
  {
  private:
    std::vector<std::string> m_sceneNames;
    const std::string SceneDirectory = "assets/scenes/";

    std::vector<std::unique_ptr<PlayerStuff::Player>> m_activePlayers;

    std::unique_ptr<Scene> m_currentScene;
    std::string m_currentSceneFilePath;

    bool LoadInScenes();

    void RegeneratePlayers();

  public:
    SceneManager();
    ~SceneManager();
    void Shutdown();

    const std::vector<std::string>& GetAllScenes();

    const Scene* SwitchScene(const std::string& sceneName);

    const Scene* GetCurrentScene();

    bool SaveActiveScene(const std::string& path);
    bool SaveActiveScene();

    void CreateNewPlayer();
    void RemovePlayer(const int index);

    unsigned int GetAllPlayerCount() const
    {
      return m_activePlayers.size();
    }

    PlayerStuff::Player* GetPlayerByIndex(const unsigned int index);
    unsigned int GetPlayerByEntity(const ECS::Entity entity);

    std::vector<std::unique_ptr<PlayerStuff::Player>>& GetAllPlayers()
    {
      return m_activePlayers;
    }
  };

} // namespace LumiCore::Scene

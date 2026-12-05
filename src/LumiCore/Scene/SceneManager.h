#pragma once

#include "../ECS/ECSTypes.h"
#include "Objects.h"

#include <memory>
#include <vector>


namespace PlayerStuff
{
  struct Player;
} // namespace PlayerStuff


namespace LumiCore::Scene
{
  struct Scene;

  class SceneManager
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
    void Initialize();

    const std::vector<std::string>& GetAllScenes();

    const Scene& SwitchScene(std::string& sceneName);

    Scene& GetCurrentScene()
    {
      return *m_currentScene;
    };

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

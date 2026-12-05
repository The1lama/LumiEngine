#pragma once

#include <cstdint>
#include <glm/vec3.hpp>
#include <string>

namespace LumiCore
{
  class Transform;

  namespace ECS
  {
    using Entity = std::uint32_t;

    class ECSFacade;
  } // namespace ECS
} // namespace LumiCore

namespace LumiCore::Scene
{

  enum class ObjectType
  {
    None,
    Static,
    Dynamic,
  };

  class Scene
  {
  private:
    // Scene Info //
    std::string m_sceneName;
    std::string m_filePath;

    std::vector<LumiCore::Transform> m_spawnPoints;
    glm::vec3 m_goalPosition;

    bool IsNotAComment(std::string str);

  public:
    Scene();
    ~Scene();
    bool Initialize(const std::string& newScene);

    bool ReadCustomFileFormat(const std::string& newScene);

    bool ReadJsonFileFormat(const std::string& newScene);


    void Cleanup();

#pragma region Getters
    LumiCore::Transform GetSpawnTransformByIndex(const int index);

    std::string GetScenename() const
    {
      return m_sceneName;
    }
    std::string GetFilePath() const
    {
      return m_filePath;
    }
#pragma endregion // Getters
  };

} // namespace LumiCore::Scene

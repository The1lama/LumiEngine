#pragma once

#include "glm/ext/vector_float3.hpp"
#include <nlohmann/json_fwd.hpp>
#include <string>

namespace LumiCore
{
  namespace Scene
  {
    struct Scene;
  } // namespace Scene
  class Transform;
} // namespace LumiCore

namespace LumiCore::Utility::Scene
{

  class SceneSerializer
  {

  public:
    explicit SceneSerializer(::LumiCore::Scene::Scene& scene) : m_scene(scene) {};

    bool SaveSceneToFile(const std::string& filePath);

    bool LoadSceneFromFile(const std::string& filePath);

    bool GenerateDefaultScene(const std::string& filePath);

  private:
    ::LumiCore::Scene::Scene& m_scene;

    nlohmann::json TransformToJson(const ::LumiCore::Transform& transfrom);
    nlohmann::json SceneToJson(const ::LumiCore::Scene::Scene& scene);

    bool ReadJsonFileFormat(const std::string& newScene);

    glm::vec3 ParseJsonVec3(const nlohmann::json& array, const std::string& typeName,
                            glm::vec3 fallbackValue = {0.0, 0.0, 0.0});
  };

} // namespace LumiCore::Utility::Scene

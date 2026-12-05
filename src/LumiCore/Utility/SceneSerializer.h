#pragma once

#include "glm/ext/vector_float3.hpp"
#include <nlohmann/json_fwd.hpp>
#include <optional>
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
    static bool SaveSceneToFile(const ::LumiCore::Scene::Scene& scene);

    static std::optional<::LumiCore::Scene::Scene> LoadSceneFromFile(const std::string& path);

    static ::LumiCore::Scene::Scene GenerateDefaultScene(const std::string& path);

  private:
    static nlohmann::json TransformToJson(const ::LumiCore::Transform& transfrom);
    static nlohmann::json SceneToJson(const ::LumiCore::Scene::Scene& scene);

    static std::optional<::LumiCore::Scene::Scene> ReadJsonFileFormat(const std::string& newScene);

    static glm::vec3 ParseJsonVec3(const nlohmann::json& array, const std::string& typeName,
                                   glm::vec3 fallbackValue = {0.0, 0.0, 0.0});
  };

} // namespace LumiCore::Utility::Scene

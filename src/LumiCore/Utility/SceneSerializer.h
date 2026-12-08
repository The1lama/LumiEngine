#pragma once

#include <nlohmann/json_fwd.hpp>
#include <string>

namespace LumiCore
{
  namespace ECS
  {
    class ECSFacade;
  } // namespace ECS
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
    bool SerializeV1(ECS::ECSFacade* ecs, const nlohmann::json& data);
    bool SerializeV2(ECS::ECSFacade* ecs, const nlohmann::json& data);
  };

} // namespace LumiCore::Utility::Scene

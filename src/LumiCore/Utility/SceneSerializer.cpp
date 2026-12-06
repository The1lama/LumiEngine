#include "SceneSerializer.h"

#include "../ECS/EcsFacade.h"
#include "../Scene/Scene.h"
#include "../logger/Logger.h"

#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>


namespace LumiCore::Utility::Scene
{
  using ::LumiCore::Scene::Scene;
  using nlohmann::json;

  bool SceneSerializer::SaveSceneToFile(const std::string& filePath)
  {
    // Check if the filepath is valid
    std::filesystem::path path(filePath);
    if (path.has_parent_path())
    {
      // Create directories if needed
      std::filesystem::create_directory(path.parent_path());
    }

    // Check extension if not correct add the correct extension
    if (!path.has_extension() || path.extension() != ".lscene")
    {
      path.replace_extension(".lscene");
    }

    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file.is_open())
    {
      LOG_CRITICAL("Could not open {} for writing!!", path.string());
      return false;
    }

    file << SceneToJson(m_scene).dump(2) << '\n';
    if (!file.good())
    {
      LOG_ERROR("Error happend when trying to write to file: {}", path.string());
      return false;
    }

    return true;
  }

  bool SceneSerializer::LoadSceneFromFile(const std::string& filePath)
  {
    // check if file is correct
    if (std::filesystem::path(filePath).extension() != ".lscene")
      return false; // This have to be done before calling initialize but is here now

    return ReadJsonFileFormat(filePath);
  }

  bool SceneSerializer::GenerateDefaultScene(const std::string& filePath)
  {
    m_scene.SceneName = "Defulat Scene";
    m_scene.FilePath = filePath;
    m_scene.SpawnPoints = {
        Transform{glm::vec3{0.0, 2.0, 3.0}, glm::vec3{0.0, 0.0, 0.0}, glm::vec3{1.0, 1.0, 1.0}},
        Transform{glm::vec3{0.0, 2.0, 3.0}, glm::vec3{180.0, 0.0, 0.0}, glm::vec3{1.0, 1.0, 1.0}},
    };

    Transform goalTransform;
    goalTransform.Position = glm::vec3{10.0, 2.0, 10.0};
    m_scene.GoalPosition = goalTransform;
    //
    //
    // GENERATE COUPLE OF ENTITIES //
    ECS::ECSFacade* ecs = ECS::ECSFacade::GetInstance();
    { // Ground
      auto entity = ecs->CreateEntity();

      Transform transform;

      // Get entity name
      transform.Name = "Ground";

      // entity model
      // entity override texture
      ecs->AddComponent(entity, ModelComponent{"assets/objects/engine/Plane.obj", "assets/textures/noise.jpg"});

      // Add transforms to entity
      transform.Scale = glm::vec3{50};

      ecs->AddComponent(entity, transform);
    }

    { // Cat
      auto entity = ecs->CreateEntity();

      Transform transform;

      // Get entity name
      transform.Name = "Catto";

      // entity model
      // entity override texture
      ecs->AddComponent(entity, ModelComponent{"assets/objects/cat/Maxwell.obj", "---"});

      // Add transforms to entity
      transform.Position = glm::vec3{4, 2, 9};
      transform.Rotation = glm::vec3{30, 0, 0};
      transform.Scale = glm::vec3{1};

      ecs->AddComponent(entity, transform);
    }
    { // Guy
      auto entity = ecs->CreateEntity();

      Transform transform;

      // Get entity name
      transform.Name = "Guy";

      // entity model
      // entity override texture
      ecs->AddComponent(entity, ModelComponent{"assets/objects/guy/MaleVillager.obj", "---"});

      // Add transforms to entity
      transform.Position = glm::vec3{1, 1, 1};
      transform.Rotation = glm::vec3{-30, 0, 0};
      transform.Scale = glm::vec3{0.9};

      ecs->AddComponent(entity, transform);
    }

    return true;
  }

  nlohmann::json SceneSerializer::TransformToJson(const ::LumiCore::Transform& transfrom)
  {
    return json{
        {"position", {transfrom.Position.x, transfrom.Position.y, transfrom.Position.z}},
        {"rotation", {transfrom.Rotation.x, transfrom.Rotation.y, transfrom.Rotation.z}},
        {"scale", {transfrom.Scale.x, transfrom.Scale.y, transfrom.Scale.z}},
    };
  }

  nlohmann::json SceneSerializer::SceneToJson(const ::LumiCore::Scene::Scene& scene)
  {
    ECS::ECSFacade* ecs = ECS::ECSFacade::GetInstance();

    json spawnPoints = json::array();
    for (const auto& transform : scene.SpawnPoints)
    {
      spawnPoints.push_back(TransformToJson(transform));
    }

    json entities = json::array();
    for (const auto& entity : ecs->GetAliveEntities())
    {
      // we don't want to save the players entity
      if (ecs->EntityHasComponent<PlayerComponent>(entity)) continue;

      Transform transform = ecs->GetComponent<Transform>(entity);
      ModelComponent model = ecs->GetComponent<ModelComponent>(entity);


      const bool hasTexturePath = (!model.TexturePath.empty() && !(model.TexturePath == "---"));

      entities.push_back(json{
          {"entity_name", transform.Name},
          {"model_path", model.ModelPath},
          {"texture_path", hasTexturePath ? json(model.TexturePath) : json(nullptr)},
          {"position", {transform.Position.x, transform.Position.y, transform.Position.z}},
          {"rotation", {transform.Rotation.x, transform.Rotation.y, transform.Rotation.z}},
          {"scale", {transform.Scale.x, transform.Scale.y, transform.Scale.z}},
      });
    }

    return json{
        {"scene_name", scene.SceneName},
        {"spawn_transforms", spawnPoints},
        {"goal_transform", TransformToJson(scene.GoalPosition)},
        {"entities", entities},
    };
  }

  bool SceneSerializer::ReadJsonFileFormat(const std::string& newScene)
  {
    std::ifstream file(newScene);
    if (!file.is_open())
    {
      LOG_CRITICAL("Save file could not be opened");
      return false;
    }

    ECS::ECSFacade* ecsFacade = ECS::ECSFacade::GetInstance();

    // Create scene struct
    json data = json::parse(file);

    m_scene.SceneName = data.value("scene_name", "");
    m_scene.FilePath = newScene;
    LOG_INFO("Scene loading {} ", m_scene.SceneName);

    //// save spawn points ////
    for (const auto& spawnPoint : data["spawn_transforms"])
    {
      Transform transform;
      if (spawnPoint.contains("position") && spawnPoint["position"].is_array())
      {
        transform.Position = ParseJsonVec3(spawnPoint["position"], "spawnPoint.Position");
      }
      if (spawnPoint.contains("rotation") && spawnPoint["rotation"].is_array())
      {
        transform.Rotation = ParseJsonVec3(spawnPoint["rotation"], "spawnPoint.Rotation");
      }
      m_scene.SpawnPoints.emplace_back(transform);
    }
    if (m_scene.SpawnPoints.empty())
    {
      LOG_CRITICAL("No spawn points found. Has created a default spawn point");

      Transform transform;
      transform.Name = "Spawn point 1";
      m_scene.SpawnPoints.emplace_back(transform);
    }

    //// Save goal position ////
    {
      if (data.contains("goal_position") && data["goal_position"].is_array())
      {
        const auto& tra = data["goal_position"];
        Transform transform;
        if (tra.contains("position") && tra["position"].is_array())
        {
          transform.Position = ParseJsonVec3(tra["position"], "spawnPoint.Position");
        }
        if (tra.contains("rotation") && tra["rotation"].is_array())
        {
          transform.Rotation = ParseJsonVec3(tra["rotation"], "spawnPoint.Rotation");
        }
        m_scene.GoalPosition = transform;
      }
      else LOG_CRITICAL("No Goal position found.");
    }

    //// Create Entities ////

    for (const auto& entityData : data["entities"])
    {
      // entity name
      auto entity = ecsFacade->CreateEntity();

      Transform transform;

      // Get entity name
      transform.Name = entityData["entity_name"];

      // entity model
      // entity override texture
      std::string overrideTexture = "---";
      if (entityData.contains("texture_path") && !entityData["texture_path"].is_null())
        overrideTexture = entityData["texture_path"].get<std::string>();

      ecsFacade->AddComponent(entity, ModelComponent{entityData.value("model_path", ""), overrideTexture});

      // Add transforms to entity
      if (entityData.contains("position") && entityData["position"].is_array())
      {
        transform.Position = ParseJsonVec3(entityData["position"], "entity.Position");
      }
      if (entityData.contains("rotation") && entityData["rotation"].is_array())
      {
        transform.Rotation = ParseJsonVec3(entityData["rotation"], "entity.Rotation");
      }
      if (entityData.contains("scale") && entityData["scale"].is_array())
      {
        transform.Scale = ParseJsonVec3(entityData["scale"], "entity.Scale");
      }
      ecsFacade->AddComponent(entity, transform);
    } // for loop

    return true;
  }

  glm::vec3 SceneSerializer::ParseJsonVec3(const nlohmann::json& array, const std::string& typeName,
                                           glm::vec3 fallbackValue /* = {0.0, 0.0, 0.0} */)
  {
    if (array.size() < 3)
    {
      LOG_WARNING("When tying to parse {}, the array size was less than 3. Returning fallback value.", typeName);
      return fallbackValue;
    }

    return glm::vec3(array.at(0).get<float>(), array.at(1).get<float>(), array.at(2).get<float>());
  }
} // namespace LumiCore::Utility::Scene

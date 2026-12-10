#include "SceneSerializer.h"

#include "../../ECS/EcsFacade.h"
#include "../../Scene/Scene.h"
#include "../../logger/Logger.h"

#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>


namespace LumiCore::Utility::Serializer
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

  nlohmann::json SceneSerializer::SceneToJson(const ::LumiCore::Scene::Scene& scene)
  {
    ECS::ECSFacade* ecs = ECS::ECSFacade::GetInstance();

    json spawnPoints = json::array();
    for (const auto& transform : scene.SpawnPoints)
    {
      spawnPoints.push_back(transform.SerializeComponent());
    }

    json entities = json::array();
    for (const auto& entity : ecs->GetAliveEntities())
    {
      // we don't want to save the players entity
      if (ecs->EntityHasComponent<PlayerComponent>(entity)) continue;

      json entityObj = json::object();

      entityObj["components"] = ecs->SerializeEntity(entity);
      entities.push_back(entityObj);
    }

    return json{
        {"version", 2},
        {"scene_name", scene.SceneName},
        {"spawn_transforms", spawnPoints},
        {"goal_transform", scene.GoalPosition.SerializeComponent()},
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

    const int version = data["version"].get<int>();

    if (version == 1) return SerializeV1(ecsFacade, data);
    if (version == 2) return SerializeV2(ecsFacade, data);
    return false;
  }

  bool SceneSerializer::SerializeV1(ECS::ECSFacade* ecs, const nlohmann::json& data)
  {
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
      auto entity = ecs->CreateEntity();

      Transform transform;

      // Get entity name
      transform.Name = entityData["entity_name"];

      // entity model
      // entity override texture
      std::string overrideTexture = "---";
      if (entityData.contains("texture_path") && !entityData["texture_path"].is_null())
        overrideTexture = entityData["texture_path"].get<std::string>();

      ecs->AddComponent(entity, ModelComponent{entityData.value("model_path", ""), overrideTexture});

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
      ecs->AddComponent(entity, transform);
    } // for loop
    return true;
  }

  bool SceneSerializer::SerializeV2(ECS::ECSFacade* ecs, const nlohmann::json& data)
  {
    //// save spawn points ////
    for (const auto& spawnPoint : data["spawn_transforms"])
    {
      m_scene.SpawnPoints.emplace_back(Transform(spawnPoint));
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
        m_scene.GoalPosition = Transform(tra);
      }
      else LOG_CRITICAL("No Goal position found.");
    }

    //// Create Entities ////

    for (const auto& entityData : data["entities"])
    {
      if (!entityData.contains("components") || !entityData["components"].is_object()) continue;

      // entity name
      auto entity = ecs->CreateEntity();

      if (!ecs->DeserializeEntity(entity, entityData["components"]))
      {
        ecs->DestroyEntity(entity);
        return false;
      }

    } // for loop
    return true;
  }
} // namespace LumiCore::Utility::Serializer

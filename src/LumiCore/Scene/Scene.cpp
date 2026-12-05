#include "Scene.h"

#include "../ComponentTypes.h"
#include "../ECS/EcsFacade.h"
#include "../Utility/Utility.h"
#include "../logger/Logger.h"
#include "glm/ext/vector_float3.hpp"

#include <fstream>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>

namespace LumiCore::Scene
{

  Scene::Scene() = default;
  // Then we should add systems that do stuff
  // and register signatures that said system uses

  Scene::~Scene() = default;

  void Scene::Cleanup()
  {
    auto* ecs = ECS::ECSFacade::GetInstance();

    LOG_DEBUG("Cleaning up scene with {} amount of entities", ecs->GetAliveEntities().size());

    auto entities = ecs->GetAliveEntities();
    // for (int i = (int)entities.size() - 1; i > 0; --i)
    for (int i = (int)entities.size(); i-- > 0;)
    {
      ecs->DestroyEntity(entities[i]);
    }
  }


  bool Scene::Initialize(const std::string& newScene)
  {
    // check if file is correct
    if (std::filesystem::path(newScene).extension() != ".lscene")
      return false; // This have to be done before calling initialize but is here now

    m_filePath = newScene;
    return ReadJsonFileFormat(newScene);
    // return ReadCustomFileFormat(newScene);
  }

  bool Scene::ReadJsonFileFormat(const std::string& newScene)
  {
    using nlohmann::json;
    ECS::ECSFacade* ecsFacade = ECS::ECSFacade::GetInstance();

    std::ifstream file(newScene);
    if (!file.is_open())
    {
      LOG_CRITICAL("Save file could not be opened");
      return false;
    }

    json data = json::parse(file);

    m_sceneName = data.value("scene_name", "");
    LOG_INFO("Scene loading {} ", m_sceneName);

    //// save spawn points ////
    for (const auto& spawnPoint : data["spawn_transforms"])
    {
      Transform transform;
      if (spawnPoint.contains("position") && spawnPoint["position"].is_array())
      {
        transform.Position =
            glm::vec3(spawnPoint["position"].at(0).get<float>(), spawnPoint["position"].at(1).get<float>(),
                      spawnPoint["position"].at(2).get<float>());
      }
      if (spawnPoint.contains("rotation") && spawnPoint["rotation"].is_array())
      {
        transform.Rotation =
            glm::vec3(spawnPoint["rotation"].at(0).get<float>(), spawnPoint["rotation"].at(1).get<float>(),
                      spawnPoint["rotation"].at(2).get<float>());
      }
      m_spawnPoints.emplace_back(transform);
    }
    if (m_spawnPoints.empty())
    {
      LOG_CRITICAL("No spawn points found. Has created a default spawn point");

      Transform tranform;
      tranform.Name = "Spawn point 1";
      m_spawnPoints.emplace_back(tranform);
    }

    //// Save goal position ////
    {
      if (data.contains("goal_position") && data["goal_position"].is_array())
      {
        Transform transform;

        auto const& transformData = data["goal_position"];

        transform.Position =
            glm::vec3(data["goal_position"].at(0).get<float>(), data["goal_position"].at(1).get<float>(),
                      data["goal_position"].at(2).get<float>());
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
        transform.Position =
            glm::vec3(entityData["position"].at(0).get<float>(), entityData["position"].at(1).get<float>(),
                      entityData["position"].at(2).get<float>());
      }
      if (entityData.contains("rotation") && entityData["rotation"].is_array())
      {
        transform.Rotation =
            glm::vec3(entityData["rotation"].at(0).get<float>(), entityData["rotation"].at(1).get<float>(),
                      entityData["rotation"].at(2).get<float>());
      }
      if (entityData.contains("scale") && entityData["scale"].is_array())
      {
        transform.Scale = glm::vec3(entityData["scale"].at(0).get<float>(), entityData["scale"].at(1).get<float>(),
                                    entityData["scale"].at(2).get<float>());
      }
      ecsFacade->AddComponent(entity, transform);
    }

    return false;
  }

  bool Scene::ReadCustomFileFormat(const std::string& newScene)
  {
    ECS::ECSFacade* ecsFacade = ECS::ECSFacade::GetInstance();

    // read file
    std::ifstream file(newScene);
    if (!file.is_open())
    {
      LOG_CRITICAL("Failed to open scene file: {}", newScene);
      return false;
    }

    ObjectType objectType = ObjectType::None;

    // This will read the line in the file, line by line
    std::string line;
    unsigned int row = -1;
    while (std::getline(file, line))
    {
      std::stringstream ss(line);
      std::string prefix;
      ss >> prefix;
      ++row;
      if (prefix == std::string("o")) // file name
      {
        std::string str;
        while (ss >> str || IsNotAComment(str))
        {
          m_sceneName = std::format("{} {}", m_sceneName, str);
        }
        LOG_DEBUG("Scene Loaded: {}", m_sceneName);
      }
      else if (prefix == std::string("sp")) // spawn point, is in a vector as there could be more SpawnPoints in scene
      {
        Transform transfrom{};
        std::string stringTransform;

        // Get Position
        ss >> stringTransform;
        std::vector<std::string> positions = LumiCore::Utility::SplitString(stringTransform, ",");
        if (!LumiCore::Utility::VectorIsGreaterOrEqualTo(positions, 3))
        {
          LOG_WARNING("Could not load in {} row. As poition is wrongly formated", row);
          transfrom.Position = glm::vec3(0);
        }
        else transfrom.Position = glm::vec3(std::stof(positions[0]), std::stof(positions[1]), std::stof(positions[2]));

        // Get Rotation
        ss >> stringTransform;
        positions = LumiCore::Utility::SplitString(stringTransform, ",");
        if (!LumiCore::Utility::VectorIsGreaterOrEqualTo(positions, 3))
        {
          LOG_WARNING("Could not load in row {}. As poition is wrongly formated", row);
          transfrom.Rotation = glm::vec3(0);
        }
        else transfrom.Rotation = glm::vec3(std::stof(positions[0]), std::stof(positions[1]), std::stof(positions[2]));

        m_spawnPoints.emplace_back(transfrom);
      }
      else if (prefix == std::string("gp")) // Goal position
      {
        ss >> m_goalPosition.x >> m_goalPosition.y >> m_goalPosition.z;
      }
      else if (prefix == std::string("END")) // Set the object type to None
      {
        objectType = ObjectType::None;
      }
      else if (prefix == std::string("STATIC")) // Set the object type to Static
      {
        objectType = ObjectType::Static;
      }
      else if (prefix == std::string("DYNAMIC")) // Set the object type to Dynamic
      {
        objectType = ObjectType::Dynamic;
      }
      else if (prefix == std::string("e")) // Create Object/ model
      {
        auto entity = ecsFacade->CreateEntity();
        LOG_DEBUG("Created entity {}", entity);

        Transform transform{};

        // Get Entity name
        std::string output;
        ss >> output;

        transform.Name = output;

        // get model path
        std::string model;
        ss >> model;
        ss >> output;

        output = "assets/textures/" + output;
        if (output == "assets/textures/NONE")
        {
          output = "---";
        }

        // object.ModelPath = "assets/objects/" + filePath;
        //
        // Add the model component to entity
        ecsFacade->AddComponent(entity, ModelComponent{"assets/objects/" + model, output});

        // Get texture if there is a specified
        //
        // if (filePath != "NONE") object.TexturePath = "assets/textures/" + filePath;
        //
        // only add a texture component if we want to override the texture on the model.
        // else we will not add the texture component to the entity, and on render we handel
        // if we should override the textures

        ss >> output;
        std::vector<std::string> positions = LumiCore::Utility::SplitString(output, ",");
        if (!LumiCore::Utility::VectorIsGreaterOrEqualTo(positions, 3))
        {
          LOG_WARNING("Could not load in {} row. As poition is wrongly formated", row);
          continue;
        }
        transform.Position = glm::vec3(std::stof(positions[0]), std::stof(positions[1]), std::stof(positions[2]));

        // Get Rotation
        ss >> output;
        positions = LumiCore::Utility::SplitString(output, ",");
        if (!LumiCore::Utility::VectorIsGreaterOrEqualTo(positions, 3))
        {
          LOG_WARNING("Could not load in {} row. As Rotation is wrongly formated", row);
          continue;
        }
        transform.Rotation = glm::vec3(std::stof(positions[0]), std::stof(positions[1]), std::stof(positions[2]));

        // Get Scale
        ss >> output;
        positions = LumiCore::Utility::SplitString(output, ",");
        if (!LumiCore::Utility::VectorIsGreaterOrEqualTo(positions, 3))
        {
          LOG_WARNING("Could not load in {} row. As Scale is wrongly formated", row);
          continue;
        }
        transform.Scale = glm::vec3(std::stof(positions[0]), std::stof(positions[1]), std::stof(positions[2]));

        ecsFacade->AddComponent(entity, transform);
      }
    } // while
      // parse through it
    LOG_DEBUG("Created scene with {} amount of entities", ecsFacade->GetAliveEntities().size());
    return true;
  }


  bool Scene::IsNotAComment(std::string str)
  {
    return str == "#";
  }

  Transform Scene::GetSpawnTransformByIndex(const int index)
  {
    return m_spawnPoints[index % m_spawnPoints.size()];
  }


} // namespace LumiCore::Scene

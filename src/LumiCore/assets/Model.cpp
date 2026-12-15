#include "Model.h"

#include "../ComponentTypes.h"
#include "../EngineSettings.h"
#include "../Render/Shader/ShaderResource.h"
#include "../ResourceManager.h"
#include "../logger/Logger.h"
#include "3D/GeneratedMesh.h"
#include "Texture.h"

#include "assimp/material.h"
#include "assimp/types.h"
#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <filesystem>
#include <format>
#include <string>
#include <utility>
#include <vector>

namespace LumiCore::Assets
{

  std::pair<bool, ModelData> ModelSerializer::LoadModel(const std::string& path, Resources::AssetManagers& resources)
  {
    if (!LumiCore::Utility::IsValidFile(path, LumiEngine::ValidObjectFileExtentsions))
    {
      LOG_WARNING("File {} is not valid", path);
      return std::make_pair(false, ModelData());
    };

    LOG_INFO("Generating model: {}", path);

    ModelData model;
    Utility::SplitPathToTreeAndFile(path, model.PathToResource, model.FileName);

    std::string pd = model.PathToResource + model.FileName;
    LOG_DEBUG("Object {} has file path {} ", model.FileName, path);
    model.LastUpdated = Utility::GetFileModifiedDateTime(path);

    if (LumiEngine::useCustomObjectLoader) return CustomLoader(path, resources, model);
    return AssLoader(path, resources, model);
  }

#pragma region ModelSerializer

  bool ModelSerializer::ProccessNode(aiNode* node, const aiScene* scene, Resources::AssetManagers& resources,
                                     ModelData& model)
  {

    // Process all the different meshes the model has, and adds them to a list that we can use for rendering out the
    // meshes later, but we need to process the mesh from Assimp to fit our structure
    for (unsigned int i = 0; i < node->mNumMeshes; ++i)
    {
      aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
      model.Meshes.push_back(ProcessMesh(mesh, scene, resources, model));
    }

    // Then we check if this node has any children and process them also

    for (unsigned int i = 0; i < node->mNumChildren; ++i)
    {
      ProccessNode(node->mChildren[i], scene, resources, model);
    }
    return true;
  }

  Mesh ModelSerializer::ProcessMesh(aiMesh* mesh, const aiScene* scene, Resources::AssetManagers& resources,
                                    const ModelData& model)
  {
    std::vector<Vertex> vertecies;
    std::vector<unsigned int> indices;
    std::vector<std::string> textures;

    // Generate Vertexes
    for (unsigned int i = 0; i < mesh->mNumVertices; ++i)
    {
      Vertex vertex;
      vertex.position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
      vertex.normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);

      // Check if the mesh has UV coordinates
      if (mesh->mTextureCoords[0])
        vertex.uvCoord = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
      else vertex.uvCoord = glm::vec2(0.0f, 0.0f);

      vertecies.push_back(vertex);
    }

    // Process Indices
    // it irate through all the faces on the mesh
    for (unsigned int i = 0; i < mesh->mNumFaces; ++i)
    {
      // Then we add each vertex index to the indices list that would combine to one face, that is only three vertexes,
      // as we set the option for `aiProcess_Triangulate` to generate faces with three vertexes
      aiFace face = mesh->mFaces[i];
      for (unsigned int j = 0; j < face.mNumIndices; ++j)
      {
        indices.push_back(face.mIndices[j]);
      }
    }

    // Process textures
    if (mesh->mMaterialIndex >= 0)
    {
      aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

      std::vector<std::string> diffuseMaps =
          LoadMaterialTextures(material, aiTextureType_DIFFUSE, "diffuse", resources, model);
      textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());

      std::vector<std::string> specularMaps =
          LoadMaterialTextures(material, aiTextureType_SPECULAR, "specular", resources, model);
      textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());

      std::vector<std::string> normalMaps =
          LoadMaterialTextures(material, aiTextureType_NORMALS, "normal", resources, model);
      textures.insert(textures.end(), normalMaps.begin(), normalMaps.end());
    }

    // Returns a finished created mesh for the model
    return LumiCore3D::GenMesh(vertecies, indices, textures);
  }

  std::pair<bool, ModelData> ModelSerializer::AssLoader(const std::string& path, Resources::AssetManagers& resources,
                                                        ModelData& model)
  {
    Assimp::Importer importer;

    // This generates and fixes up the model that we want to import, we can extract out the data it generated to and
    // move the data to fit our formatting
    const aiScene* scene = importer.ReadFile(
        path, aiProcessPreset_TargetRealtime_Fast | aiProcess_Triangulate | aiProcess_JoinIdenticalVertices);

    // check if error occurred
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
      LOG_CRITICAL("ASSIMP could not generate model: {}", importer.GetErrorString());
      return std::make_pair(false, std::move(model));
    }

    model.Meshes.reserve(scene->mNumMeshes);
    model.Valid = ProccessNode(scene->mRootNode, scene, resources, model);
    return std::make_pair(model.Valid, std::move(model));
  }

  std::pair<bool, ModelData> ModelSerializer::CustomLoader(const std::string& path, Resources::AssetManagers& resources,
                                                           ModelData& model)
  {
    std::vector<glm::vec3> tempPositions;
    std::vector<glm::vec3> tempNormals;
    std::vector<glm::vec2> tempUvs;

    std::vector<Vertex> vertecies;
    std::vector<unsigned int> indices;
    std::vector<std::string> textures;

    std::ifstream file(path);
    if (!file.is_open())
    {
      LOG_CRITICAL("Failed to open OBJ file: {}", path);
      return std::make_pair(false, std::move(model));
    }

    // this will read the line in the file, line by line
    std::string line;
    while (std::getline(file, line))
    {

      // we get the current line and save it to the ss variable
      std::stringstream ss(line);
      std::string prefix;
      // We skip leading spaces and will read directly into a string until we hit
      // whitespaces on the row. We then extract said string with the >> to it is
      // gone and save the string to the prefix variable.
      ss >> prefix;

      if (prefix == std::string("v"))
      {
        std::string x;
        std::string y;
        std::string z;
        ss >> x;
        ss >> y;
        ss >> z;

        tempPositions.push_back(glm::vec3(std::stof(x), std::stof(y), std::stof(z)));
      }
      else if (prefix == std::string("vn"))
      {
        std::string x;
        std::string y;
        std::string z;
        ss >> x;
        ss >> y;
        ss >> z;

        tempNormals.push_back(glm::vec3(std::stof(x), std::stof(y), std::stof(z)));
      }

      else if (prefix == std::string("vt"))
      {
        std::string x;
        std::string y;
        ss >> x;
        ss >> y;

        tempUvs.push_back(glm::vec2(std::stof(x), std::stof(y)));
      }
      // Create vertexes and indices
      else if (prefix == std::string("f"))
      {

        std::vector<std::string> faces;
        std::string faceLine;
        while (ss >> faceLine)
        {
          faces.push_back(faceLine);
        }

        // only proccess if we have more than 3 faces
        if (faces.size() < 3 || faces.size() > 4)
        {
          continue;
        }
        // assemble the faces

        // 1. Loop through the faces vector
        // 2. Split up the string by /
        // 3. Each value goes from vertex position/uv/normal index: remember that
        // .OBJ starts from 1 so we need to do -1
        // 4. Create the indexes for the face

        // assemble vertex data
        for (int i = 0; i < faces.size(); ++i)
        {
          std::vector<std::string> values = LumiCore::Utility::SplitString(faces[i], "/");

          const int posIndex = std::stoi(values[0]) - 1;
          const int uvIndex = std::stoi(values[1]) - 1;
          const int normIndex = std::stoi(values[2]) - 1;

          const LumiCore::Assets::Vertex vertex{tempPositions[posIndex], tempNormals[normIndex], tempUvs[uvIndex]};
          vertecies.push_back(vertex);
        }

        // assemble indecies order
        if (faces.size() == 3)
        {
          const int first = vertecies.size() - 3;
          const int second = vertecies.size() - 2;
          const int third = vertecies.size() - 1;
          indices.push_back(first);
          indices.push_back(second);
          indices.push_back(third);
        }
        if (faces.size() == 4)
        {
          const int first = vertecies.size() - 4;
          const int second = vertecies.size() - 3;
          const int third = vertecies.size() - 2;
          const int fourth = vertecies.size() - 1;

          // first triangle
          indices.push_back(first);
          indices.push_back(second);
          indices.push_back(third);

          // second triangle
          indices.push_back(fourth);
          indices.push_back(first);
          indices.push_back(third);
        }
      }
      else if (prefix == std::string("o"))
      {
        //
        std::string name;
        ss >> name;
        LOG_INFO("Object name: {}", name);
      }

    } // while

    // Returns a finished created mesh for the model
    model.Meshes.push_back(LumiCore3D::GenMesh(vertecies, indices, textures));
    model.Valid = !model.Meshes.empty();
    return std::make_pair(true, std::move(model));
  }

  std::vector<std::string> ModelSerializer::LoadMaterialTextures(aiMaterial* mat, aiTextureType type,
                                                                 std::string typeName,
                                                                 Resources::AssetManagers& resources,
                                                                 const ModelData& model)
  {
    std::vector<std::string> textures;

    const unsigned int textureAmount = mat->GetTextureCount(type);
    if (textureAmount > 0)
    {
      for (unsigned int i = 0; i < textureAmount; ++i)
      {
        aiString str;
        aiReturn result = mat->GetTexture(type, i, &str);

        std::string texturePath = model.PathToResource + '/' + str.C_Str();

        const bool isMissingTexture =
            (result != AI_SUCCESS) || (!std::filesystem::exists(std::filesystem::path(texturePath)));

        // create MissinTexture
        // if we the file is not valid we default to a missingTexture.png file
        if (isMissingTexture)
        {
          GenerateDefaultTexture(type, typeName, texturePath, resources);
        }
        // checck if we already have generated the texture once before
        else if (!resources.Textures.Contains(texturePath))
        {
          Texture texture;
          texture.GetData() = std::move(Utility::CreateTextureData(texturePath, typeName));

          resources.Textures.Create(texturePath, texture);
        }

        textures.push_back(texturePath);
      }
    }
    else
    {
      std::string texturePath;

      GenerateDefaultTexture(type, typeName, texturePath, resources);
      textures.push_back(texturePath);
    }

    return textures;
  }
  void ModelSerializer::GenerateDefaultTexture(const aiTextureType type, const std::string& typeName, std::string& path,
                                               Resources::AssetManagers& resources)
  {
    const std::string fallbackDiffuseTexture = "assets/textures/MissingTexture.png";

    if (type == aiTextureType_DIFFUSE)
    {
      path = fallbackDiffuseTexture;
      if (!resources.Textures.Contains(path))
      {
        Texture texture;
        texture.GetData() = std::move(Utility::CreateTextureData(path, typeName));
        resources.Textures.Create(path, texture);
      }
    }
  }

  bool ModelSerializer::HotReload(Model& model, Resources::AssetManagers& resources)
  {
    // This need chaning, we need to ether just return this LoadModel and
    // change out the modeldata in the function that calls this function OR
    // change out the modeldata in this functions, by passing in a reference to the model class

    LOG_CRITICAL("Path model to new is: {}", model.m_data.PathToResource + model.m_data.FileName);

    auto [valid, data] = LoadModel(model.m_data.PathToResource + model.m_data.FileName, resources);

    // By change out I mean that we need to clean up the meshes and then change out the
    // private member variable m_data inside the model struct;

    //
    // if it did delete the old one and replace the new one
    if (!valid)
    {
      LOG_ERROR("Could not hot reload file {}. Using old file for know.",
                model.m_data.PathToResource + model.m_data.FileName);
      return false;
    }

    // clean up the old mesh data
    model.m_data.Meshes.clear();

    // switch out the new one
    model.m_data = std::move(data);
    return true;
  }

#pragma endregion // ModelSerializer

  ////////////////
  ////  MODEL ////
  ////////////////

  Model::Model(const std::string& path, Resources::AssetManagers& resources)
  {
    ModelSerializer makeModel;
    auto [valid, model] = makeModel.LoadModel(path, resources);
    if (valid) m_data = std::move(model);
  }

  void Model::Draw(LumiCore::Shaders::ShaderManager& shaderManager, std::string& overrideTexture,
                   Resources::AssetManagers& resources)
  {
    // Do the hot reloading here if is dirty
    if (!m_data.Valid) return;

    if (m_data.DirtyFlagg)
    {
      LOG_WARNING("Model {} is dirty, we need to reload it...", m_data.PathToResource + m_data.FileName);
      ModelSerializer newModel;
      newModel.HotReload(*this, resources);
    }

    std::string pd = m_data.PathToResource + m_data.FileName;

    for (auto& mesh : m_data.Meshes)
    {
      mesh.Render(shaderManager, overrideTexture, resources);
    }
  }

  bool Model::IsValid() const
  {
    return m_data.Valid;
  }


} // namespace LumiCore::Assets

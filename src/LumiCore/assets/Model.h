#pragma once

#include "../LumiCore.fwd.h"
#include "Mesh.h"
#include "Utility/Classes/FileWatcher.h"
#include "assimp/material.h"

#include <vector>

struct aiNode;
struct aiMesh;
struct aiScene;

namespace LumiCore::Assets
{

  class ModelSerializer
  {
  public:
    ModelSerializer() = default;
    std::pair<bool, Assets::ModelData> LoadModel(const std::string& path, Resources::AssetManagers& resources);

    bool HotReload(Model& model, Resources::AssetManagers& resources);

  private:
    bool ProccessNode(aiNode* node, const aiScene* scene, Resources::AssetManagers& resources, ModelData& model);
    Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene, Resources::AssetManagers& resources, const ModelData& model);

    std::pair<bool, ModelData> AssLoader(const std::string& path, Resources::AssetManagers& resources,
                                         ModelData& model);
    std::pair<bool, ModelData> CustomLoader(const std::string& path, Resources::AssetManagers& resources,
                                            ModelData& model);

    std::vector<std::string> LoadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName,
                                                  Resources::AssetManagers& resources, const ModelData& model);

    void GenerateDefaultTexture(const aiTextureType type, const std::string& typeName, std::string& path,
                                Resources::AssetManagers& resources);
  };

  struct ModelData : public LumiCore::Utility::Class::FileWatcher
  {
    bool Valid{false};
    std::vector<Mesh> Meshes;
  };

  struct Model
  {
  private:
    ModelData m_data;

  public:
    Model(const std::string& path, Resources::AssetManagers& resources);

    ModelData& GetData()
    {
      return m_data;
    };

    void Draw(LumiCore::Shaders::ShaderManager& shaderManager, std::string& overrideTexture,
              Resources::AssetManagers& resources);

    bool IsValid() const;

    friend class ModelSerializer;
  };

} // namespace LumiCore::Assets

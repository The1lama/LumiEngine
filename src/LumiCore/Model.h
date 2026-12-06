#pragma once


#include "ComponentTypes.h"
#include "ECS/Systems/RenderSystem.h"
#include "Mesh.h"
#include "assimp/material.h"

class Shader;
class Mesh;

struct aiNode;
struct aiMesh;
struct aiScene;

namespace LumiCore
{
  namespace Resources
  {
    struct AssetManagers;

  } // namespace Resources
  namespace Renderer
  {
    struct RenderData;
  } // namespace Renderer

} // namespace LumiCore

namespace LumiCore
{
  struct Texture;

  class Model
  {
  public:
    Model(const std::string& path, Resources::AssetManagers& resources);

    void Draw(const Shader& shader, const Texture& overrideTexture);

    bool IsValid() const;

  private:
    std::vector<Mesh> m_meshes;
    std::string m_directory;

    void SaveInputedMesh(const std::vector<Vertex>& vertecies, const std::vector<unsigned int>& indices,
                         const std::vector<Texture>& textures);


    void LoadModel(const std::string& path, Resources::AssetManagers& resources);
    void ProccessNode(aiNode* node, const aiScene* scene, Resources::AssetManagers& resources);
    Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene, Resources::AssetManagers& resources);

    void AssLoader(const std::string& path, Resources::AssetManagers& resources);
    void CustomLoader(const std::string& path, Resources::AssetManagers& resources);

    std::vector<Texture> LoadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName,
                                              Resources::AssetManagers& resources);

    void GenerateDefaultTexture(const aiTextureType type, const std::string& typeName, std::string& path,
                                Resources::AssetManagers& resources);
  };

} // namespace LumiCore

#pragma once

#include "../assets/Mesh.h"
#include "../assets/Texture.h"

namespace LumiCore3D
{
  class GenMesh : public LumiCore::Assets::Mesh
  {

  public:
    GenMesh(const std::vector<LumiCore::Assets::Vertex>& vertecies, const std::vector<unsigned int>& indices,
            const std::vector<LumiCore::Assets::Texture>& textures) :
        Mesh(GenerateMeshData(vertecies, indices, textures), GL_TRIANGLES) {};

  private:
    static inline LumiCore::Assets::MeshData GenerateMeshData(const std::vector<LumiCore::Assets::Vertex>& vert,
                                                              const std::vector<unsigned int>& indeces,
                                                              const std::vector<LumiCore::Assets::Texture>& textures)
    {
      LumiCore::Assets::MeshData data;

      data.Vertecies = std::move(vert);
      data.Indices = std::move(indeces);
      data.Textures = std::move(textures);

      return data;
    };
  };

} // namespace LumiCore3D

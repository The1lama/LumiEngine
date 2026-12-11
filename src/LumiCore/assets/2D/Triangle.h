#pragma once

#include "../assets/Mesh.h"
#include "../assets/Texture.h"

namespace LumiCore2D
{

  class Triangle : public LumiCore::Assets::Mesh
  {
  public:
    Triangle() : Mesh(GenerateMeshData(), GL_TRIANGLES) {};

  private:
    static inline LumiCore::Assets::MeshData GenerateMeshData()
    {
      LumiCore::Assets::MeshData data;

      data.Vertecies = std::move(Triangle::GenerateVertexArray());
      data.Indices = std::move(Triangle::GenerateIndicies());

      return data;
    };

    static inline std::vector<LumiCore::Assets::Vertex> GenerateVertexArray()
    {
      return std::vector<LumiCore::Assets::Vertex>{
          // Position //                      // Normal //              // UV Coord //
          LumiCore::Assets::Vertex(glm::vec3(-0.5f, -0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(0.0f, 0.0f)),
          LumiCore::Assets::Vertex(glm::vec3(0.5f, -0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(1.0f, 0.0f)),
          LumiCore::Assets::Vertex(glm::vec3(-0.5f, 0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(0.5f, 0.5f)),
      };
    }
    static inline std::vector<unsigned int> GenerateIndicies()
    {
      return std::vector<unsigned int>{0, 1, 2};
    }
  };

} // namespace LumiCore2D

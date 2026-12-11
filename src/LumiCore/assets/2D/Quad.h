#pragma once

#include "../assets/Mesh.h"
#include "../assets/Texture.h"
#include "glm/ext/vector_float3.hpp"

namespace LumiCore2D
{

  class Quad : public LumiCore::Assets::Mesh
  {
  public:
    Quad() : Mesh(GenerateMeshData(), GL_TRIANGLES) {};

  private:
    static inline LumiCore::Assets::MeshData GenerateMeshData()
    {
      LumiCore::Assets::MeshData data;

      data.Vertecies = std::move(Quad::GenerateVertexArray());
      data.Indices = std::move(Quad::GenerateIndicies());

      return data;
    };

    static inline std::vector<LumiCore::Assets::Vertex> GenerateVertexArray()
    {
      return std::vector<LumiCore::Assets::Vertex>{
          // Position //                      // Normal //
          LumiCore::Assets::Vertex(glm::vec3(-0.5f, -0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(0.0f, 0.0f)),
          LumiCore::Assets::Vertex(glm::vec3(-0.5f, 0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(1.0f, 0.0f)),
          LumiCore::Assets::Vertex(glm::vec3(0.5f, 0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(0.0f, 1.0f)),
          LumiCore::Assets::Vertex(glm::vec3(0.5f, -0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(1.0f, 1.0f))};
    }
    static inline std::vector<unsigned int> GenerateIndicies()
    {
      // clang-format off
    return std::vector<unsigned int>{
      0, 2, 1, 
      0, 3, 2,
    };
      // clang-format on
    }
  };

} // namespace LumiCore2D

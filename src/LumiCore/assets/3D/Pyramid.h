#pragma once

#include "../assets/Mesh.h"
#include "../assets/Texture.h"
#include <vector>

namespace LumiCore3D
{

  class Pyramid : public LumiCore::Assets::Mesh
  {
  public:
    Pyramid(const std::vector<LumiCore::Assets::Texture> textures) : Mesh(GenerateMeshData(textures), GL_TRIANGLES) {};

  private:
    static inline LumiCore::Assets::MeshData GenerateMeshData(const std::vector<LumiCore::Assets::Texture> textures)
    {
      LumiCore::Assets::MeshData data;

      data.Vertecies = std::move(Pyramid::GenerateVertexArray());
      data.Indices = std::move(Pyramid::GenerateIndicies());
      data.Textures = std::move(textures);

      return data;
    };

    static inline std::vector<LumiCore::Assets::Vertex> GenerateVertexArray()
    {
      return std::vector<LumiCore::Assets::Vertex>{
          //                 // Position // // Normal // UV COORD //
          // Forward side
          LumiCore::Assets::Vertex(0.f, 1.f, 0.f, 1.0f, 0.5f, 0.0f, 0.5f, 0.5f), // TOP
          LumiCore::Assets::Vertex(1.f, -1.f, -1.f, 1.0f, 0.5f, 0.0f, 1.0f, 0.0f), // Bottom RIGHT
          LumiCore::Assets::Vertex(1.f, -1.f, 1.f, 1.0f, 0.5f, 0.0f, 0.0f, 0.0f), // BOTTOM LEFT

          // Back side
          LumiCore::Assets::Vertex(0.f, 1.f, 0.f, -1.0f, 0.5f, 0.0f, 0.5f, 0.5f), // TOP
          LumiCore::Assets::Vertex(-1.f, -1.f, 1.f, -1.0f, 0.5f, 0.0f, 1.0f, 0.0f), // Bottom RIGHT
          LumiCore::Assets::Vertex(-1.f, -1.f, -1.f, -1.0f, 0.5f, 0.0f, 0.0f, 0.0f), // BOTTOM LEFT

          // Right side
          LumiCore::Assets::Vertex(0.f, 1.f, 0.f, 0.0f, 0.5f, 1.0f, 0.5f, 0.5f), // TOP
          LumiCore::Assets::Vertex(1.f, -1.f, 1.f, 0.0f, 0.5f, 1.0f, 1.0f, 0.0f), // Bottom RIGHT
          LumiCore::Assets::Vertex(-1.f, -1.f, 1.f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f), // BOTTOM LEFT

          // Left side
          LumiCore::Assets::Vertex(0.f, 1.f, 0.f, 0.0f, 0.5f, -1.0f, 0.5f, 0.5f), // TOP
          LumiCore::Assets::Vertex(-1.f, -1.f, -1.f, 0.0f, 0.5f, -1.0f, 1.0f, 0.0f), // Bottom RIGHT
          LumiCore::Assets::Vertex(1.f, -1.f, -1.f, 0.0f, 0.5f, -1.0f, 0.0f, 0.0f), // BOTTOM LEFT

          // Bottom side
          LumiCore::Assets::Vertex(-1.f, -1.f, 1.f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f), // TOP LEFT
          LumiCore::Assets::Vertex(1.f, -1.f, 1.f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f), // TOP RIGHT
          LumiCore::Assets::Vertex(1.f, -1.f, -1.f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f), // BOTTOM RIGHT
          LumiCore::Assets::Vertex(-1.f, -1.f, -1.f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f) // BOTTOM LEFT
      };
    }
    static inline std::vector<unsigned int> GenerateIndicies()
    {
      // clang-format off
    return std::vector<unsigned int>{
      // Front Side
      0,2,1,
      // Back Side
      3,5,4,
      // Right Side
      6,8,7,
      // Left Side
      9,11,10,
      // Bottom Side
      12,14,13,
      12,15,14,
    };
      // clang-format on
    }
  };

} // namespace LumiCore3D

#include "Mesh.h"

#include "../Render/Shader/ShaderResource.h"
#include "../ResourceManager.h"
#include "../logger/Logger.h"
#include "Texture.h"

#include <cstddef>
#include <format>
#include <string>
#include <utility>

namespace LumiCore::Assets
{

  Mesh::Mesh(const MeshData& data, const GLenum renderType)
  {
    m_indicies = std::move(data.Indices);
    m_textures = std::move(data.Textures);
    m_renderType = renderType;

    CreateMesh(data);
  }

  Mesh::~Mesh()
  {
    Release();
  }

  // Move constructor
  // the noexcept tells the compiler that this funcion is not going to throw exceptions
  Mesh::Mesh(Mesh&& other) noexcept
  {
    m_vao = std::exchange(other.m_vao, 0);
    m_vbo = std::exchange(other.m_vbo, 0);
    m_ebo = std::exchange(other.m_ebo, 0);

    m_indicies = std::move(other.m_indicies);
    m_textures = std::move(other.m_textures);

    m_renderType = other.m_renderType;
  }
  Mesh& Mesh::operator=(Mesh&& other) noexcept
  {
    if (this != &other)
    {
      m_vao = std::exchange(other.m_vao, 0);
      m_vbo = std::exchange(other.m_vbo, 0);
      m_ebo = std::exchange(other.m_ebo, 0);

      m_indicies = std::move(other.m_indicies);
      m_textures = std::move(other.m_textures);

      m_renderType = other.m_renderType;
    }
    return *this;
  }

  void Mesh::Release()
  {
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_vao) glDeleteVertexArrays(1, &m_vao);
    if (m_ebo) glDeleteBuffers(1, &m_ebo);

    m_indicies.clear();
    m_textures.clear();
  }

  void Mesh::CreateMesh(const MeshData& data)
  {
    constexpr size_t vertexSize = sizeof(Vertex);

    // Create VAO
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    // Create VBO
    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, data.Vertecies.size() * vertexSize, data.Vertecies.data(), GL_STATIC_DRAW);

    // Create EBO
    glGenBuffers(1, &m_ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.Indices.size() * sizeof(unsigned int), data.Indices.data(),
                 GL_STATIC_DRAW);

    constexpr GLsizei stride = sizeof(Vertex);

    // Position Attribute //
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, static_cast<void*>(0));
    glEnableVertexAttribArray(0);
    // Position Attribute //

    // Normal Attribute //
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, normal)));
    glEnableVertexAttribArray(1);
    // Normal Attribute //

    // UV Attribute //
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, uvCoord)));
    glEnableVertexAttribArray(2);
    // UV Attribute //

    glBindVertexArray(0);
  }

  bool Mesh::IsValid() const
  {
    return glIsVertexArray(m_vao);
  }


  void Mesh::Render(LumiCore::Shaders::ShaderManager& shaderManager, std::string& overrideTexturePath,
                    Resources::AssetManagers& resources)
  {
    if (!IsFunctional())
    {
      LOG_CRITICAL("Could not load in mesh: {}", m_vao);
      return;
    }

    unsigned int diffuseNr = 1;
    unsigned int specularNr = 1;
    unsigned int normalNr = 1;
    unsigned int textureUnit = 0;

    GLint maxTextures;
    glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &maxTextures);

    // If the override Texture is not set, i.e. default, then use default textures
    // that got loaded in with assimp


    if (!overrideTexturePath.empty())
    {
      auto& tex = resources.Textures.Get(overrideTexturePath, resources);

      glActiveTexture(GL_TEXTURE0 + textureUnit);
      glBindTexture(GL_TEXTURE_2D, tex.GetData().Id);

      shaderManager.SetIntUniform("u_Texture_diffuse1", static_cast<int>(textureUnit));
      ++diffuseNr;
      ++textureUnit;
    }
    else if (!m_textures.empty())
    {
      for (unsigned int i = 0; i < m_textures.size(); ++i)
      {
        if (static_cast<GLint>(textureUnit) >= maxTextures) break;

        // We can to GL_TEXUTRE0 + 1 becuase of how the macro is layed out in when going
        // inside, i.e. hypotheticla we can increment the texture slot up to 31

        std::string number;
        auto& tex = resources.Textures.Get(m_textures[i], resources);
        std::string name = tex.GetData().Type;

        if (name == "diffuse") number = std::to_string(diffuseNr++);
        else if (name == "specular") number = std::to_string(specularNr++);
        else if (name == "normal") number = std::to_string(normalNr++);
        else continue;

        glActiveTexture(GL_TEXTURE0 + textureUnit);
        glBindTexture(GL_TEXTURE_2D, tex.GetData().Id);
        shaderManager.SetIntUniform(("u_Texture_" + name + number), static_cast<int>(textureUnit));
        ++textureUnit;
      }
    }
    else
    {
      LOG_CRITICAL("Could not load in mesh: {}", m_vao);
      return;
    }

    glActiveTexture(GL_TEXTURE0); // Reset the active texture

    // Draw mesh
    glBindVertexArray(m_vao);
    glDrawElements(m_renderType, static_cast<GLsizei>(m_indicies.size()), GL_UNSIGNED_INT, nullptr);

    // unbind the VAO
    glBindVertexArray(0);
  }

} // namespace LumiCore::Assets

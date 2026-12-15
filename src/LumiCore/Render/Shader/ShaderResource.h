#pragma once

#include "Utility/Classes/FileWatcher.h"
#include "glm/fwd.hpp"
#include <glad/glad.h>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace LumiCore::Shaders
{
  inline std::map<std::string, std::pair<std::string, std::string>> programDefinitions = {
      // Program name // Vertex Shader file // Fragment Shader file
      {"default", std::make_pair("Shader.vert", "Shader.frag")},
      {"normals", std::make_pair("Shader.vert", "Normals.frag")},
  };

  struct ShaderComponent : public Utility::Class::FileWatcher
  {
    GLenum Type; // GL_FRAGMENT_SHADER or GL_VERTEX_SHADER
    std::string SourceData; // The Content of the file
    GLuint ShaderId = 0; // What position it is on the GPU
  };

  struct ShaderProgram
  {
    bool DirtyFlagg{false};
    GLuint ProgramId = 0;
    std::string VsPath; // file name for vertex shader
    std::string FsPath; // file name for fragment shader
    std::map<std::string, GLint> UniformLocations; // The name of the uniform function, the id location of it
  };

  struct RenderGlobals
  {
    std::map<std::string, ShaderComponent> Shaders; // Key: File name // Value: struct ShaderComponent
    std::map<std::string, ShaderProgram> Programs; // Key: Name of shader program // Value: Shader struct program

    int DrawMode = 0; // 0 = GL_FILL // 1 = GL_LINE // 2 // GL_POINT
  };

  class ShaderManager
  {
  public:
    ShaderManager() = default;
    ~ShaderManager() = default;

    void Initialize();

    std::vector<std::string> GetAllShaderProgramNames() const;
    std::vector<ShaderComponent*> GetAllShaders();

    std::vector<ShaderProgram*> GetShaderProgramsWithShader(const std::string& shaderName);

    ShaderProgram& GetShaderProgram(const std::string& programName);

    bool HotReloadShaderProgram(const std::string& programName, const ShaderProgram& program);

    void UseShaderProgram(const std::string& programName);
    void UnuseShaderProgram();

    void SetBoolUniform(const std::string& uniformName, const bool value);
    void SetFloatUniform(const std::string& uniformName, const float value);
    void SetIntUniform(const std::string& uniformName, const int value);
    void SetVec3Uniform(const std::string& uniformName, const glm::vec3 value);
    void SetMat3Uniform(const std::string& uniformName, const glm::mat3 value);
    void SetMat4Uniform(const std::string& uniformName, const glm::mat4 value);

    void SetDrawMode(const int val);

    RenderGlobals& GetRenderGlobals()
    {
      return m_renderStorage;
    };


  private:
    RenderGlobals m_renderStorage;
    std::string m_currentShaderProgram;


    ShaderComponent& CreateShaderComponent(const GLenum shaderType, const std::string& sourceData,
                                           const std::string& path);

    ShaderProgram CreateShaderProgram(const std::string& programName, const std::string& vertexFileName,
                                      const std::string& fragmentFileName, bool& succseeded);

    bool CreateShaderProgram(const std::string& programName, const std::string& vertexFileName,
                             const std::string& fragmentFileName);

    const ShaderComponent& GetShaderComponent(const std::string& component) const;

    std::pair<bool, GLint> GetUniformLocation(const std::string& uniformName);

    void UpdateProgramUniforms(ShaderProgram& prog);
  };

} // namespace LumiCore::Shaders

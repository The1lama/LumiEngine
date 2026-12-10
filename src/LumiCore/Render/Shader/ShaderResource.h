#pragma once


#include "glm/fwd.hpp"
#include <ctime>
#include <glad/glad.h>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace LumiCore::Shaders
{
  inline std::map<std::string, std::pair<std::string, std::string>> programDefinitions = {
      // Program name    // Vertex Shader file  // Fragment Shader file
      {"default", std::make_pair("Shader.vert", "Shader.frag")},
      {"normals", std::make_pair("Shader.vert", "Normals.frag")},
  };

  struct ShaderComponent
  {
    GLenum Type; // GL_FRAGMENT_SHADER or GL_VERTEX_SHADER
    std::time_t LastUpdated; // The timestamp of when the last updated time the file had
    bool DirtyFlag{false}; // Toggles if we have changed the file
    std::string PathToResource; // Path to the file
    std::string Name; // Name of the file
    std::string SourceData; // The Content of the file
    GLuint ShaderId = 0; // What position it is on the GPU
  };

  struct ShaderProgram
  {
    GLuint ProgramId = 0;
    std::string VsName; // file name for vertex shader
    std::string FsName; // file name for fragment shader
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

    std::vector<std::string> GetAllShaderProgramNames() const;

    ShaderProgram& GetShaderProgram(const std::string& programName);

    void UseShaderProgram(const std::string& programName);
    void UnuseShaderProgram();

    void SetBoolUniform(const std::string& uniformName, const bool value);
    void SetFloatUniform(const std::string& uniformName, const float value);
    void SetIntUniform(const std::string& uniformName, const int value);
    void SetVec3Uniform(const std::string& uniformName, const glm::vec3 value);
    void SetMat3Uniform(const std::string& uniformName, const glm::mat3 value);
    void SetMat4Uniform(const std::string& uniformName, const glm::mat4 value);

    void SetDrawMode(const int val);

    const RenderGlobals& GetRenderGlobals() const
    {
      return m_renderStorage;
    };

    void Initialize();

  private:
    RenderGlobals m_renderStorage;
    std::string m_currentShaderProgram;

    bool HotReloadShaderProgram(const std::string& programName, const ShaderProgram& program);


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

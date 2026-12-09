#include "ShaderResource.h"

#include "../../Utility/FileUtility.h"
#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <cassert>

namespace LumiCore::Shaders
{

  void ShaderManager::Initialize()
  {
    // create all shader programs and add them to the render globals member variable map
    for (const auto& [programName, files] : programDefinitions)
    {
      CreateShaderProgram(programName, files.first, files.second);
    }
  }

  ShaderComponent& ShaderManager::CreateShaderComponent(const GLenum shaderType, const std::string& sourceData,
                                                        const std::string& path)
  {
    if (m_renderStorage.Shaders.contains(path) && !m_renderStorage.Shaders[path].DirtyFlag)
      return m_renderStorage.Shaders[path];

    ShaderComponent component;

    component.Type = shaderType;
    component.LastUpdated = Utility::GetFileModifiedDateTime(path);
    component.DirtyFlag = false;
    Utility::SplitPathToTreeAndFile(path, component.PathToResource, component.Name);

    component.ShaderId = glCreateShader(component.Type);
    component.SourceData = sourceData;
    const char* sourcePtr = sourceData.c_str();

    glShaderSource(component.ShaderId, 1, &sourcePtr, nullptr);
    glCompileShader(component.ShaderId);

    // this will insert the new component to key if its empty, else it will override the curently
    // occupied component.
    int compileStatus;
    glGetShaderiv(component.ShaderId, GL_COMPILE_STATUS, &compileStatus);

    // Only add the new shader if the compile was successfull
    if (compileStatus)
    {
      m_renderStorage.Shaders.insert_or_assign(path, std::move(component));
    }
    else
    {
      char infoLog[512];
      glGetProgramInfoLog(component.ShaderId, 512, nullptr, infoLog);
      LOG_ERROR("Shader {} could not be compiled. Using the old one. Fail code:", path, infoLog);
    }

    return m_renderStorage.Shaders[path];
  }

  bool ShaderManager::CreateShaderProgram(const std::string& programName, const std::string& vertexFileName,
                                          const std::string& fragmentFileName)
  {
    const std::string shaderBaseSourcePath = "assets/shaders/";

    const std::string vertexSource = Utility::ReturnFileContent(shaderBaseSourcePath + vertexFileName);
    const std::string fragmentSource = Utility::ReturnFileContent(shaderBaseSourcePath + fragmentFileName);

    ShaderComponent& vertexShader =
        CreateShaderComponent(GL_VERTEX_SHADER, vertexSource, shaderBaseSourcePath + vertexFileName);
    ShaderComponent& fragmentShader =
        CreateShaderComponent(GL_FRAGMENT_SHADER, fragmentSource, shaderBaseSourcePath + fragmentFileName);

    if (vertexShader.ShaderId == 0 || fragmentShader.ShaderId == 0)
    {
      // do som error handeling, as the one or both shaders could not compile
      LOG_ERROR("Failed to not compile a shader component for program: {}", programName);

      return false;
    }

    ShaderProgram program;
    program.ProgramId = glCreateProgram();
    program.VsName = vertexFileName;
    program.FsName = fragmentFileName;

    glAttachShader(program.ProgramId, vertexShader.ShaderId);
    glAttachShader(program.ProgramId, fragmentShader.ShaderId);
    glLinkProgram(program.ProgramId);

    int linkStatus;
    glGetProgramiv(program.ProgramId, GL_LINK_STATUS, &linkStatus);
    if (!linkStatus)
    {
      // Do some error handeling
      char infoLog[512];
      glGetProgramInfoLog(program.ProgramId, 512, nullptr, infoLog);
      LOG_ERROR("Shader program could not be linked together {}", infoLog);
      return false;
    }

    LOG_INFO("{} Shader program was successfully created and linked", programName);
    m_renderStorage.Programs.emplace(programName, std::move(program));
    return true;
  }

  std::vector<std::string> ShaderManager::GetAllShaderProgramNames() const
  {
    std::vector<std::string> names;
    names.reserve(m_renderStorage.Programs.size());
    for (const auto& [key, value] : m_renderStorage.Programs)
    {
      names.emplace_back(key);
    }
    return names;
  }

  ShaderProgram& ShaderManager::GetShaderProgram(const std::string& programName)
  {
    assert(m_renderStorage.Programs.contains(programName) &&
           "Program name does not exist, either it failed to create or we haven't tried yet. Note remeber to add a "
           "shader program to the program definitions.");
    return m_renderStorage.Programs[programName];
  }

  void ShaderManager::UseShaderProgram(const std::string& programName)
  {
    assert(m_renderStorage.Programs.contains(programName) && "Shader program has not been registered");
    const auto& program = m_renderStorage.Programs.find(programName);
    m_currentShaderProgram = program->first;
    glUseProgram(program->second.ProgramId);
  }
  void ShaderManager::UnuseShaderProgram()
  {
    glUseProgram(0);
    m_currentShaderProgram = "";
  }

  void ShaderManager::SetBoolUniform(const std::string& uniformName, const bool value)
  {
    glUniform1i(GetUniformLocation(uniformName), (int)value);
  }
  void ShaderManager::SetFloatUniform(const std::string& uniformName, const float value)
  {
    glUniform1f(GetUniformLocation(uniformName), value);
  }
  void ShaderManager::SetIntUniform(const std::string& uniformName, const int value)
  {
    glUniform1i(GetUniformLocation(uniformName), value);
  }
  void ShaderManager::SetVec3Uniform(const std::string& uniformName, const glm::vec3 value)
  {
    glUniform3fv(GetUniformLocation(uniformName), 1, glm::value_ptr(value));
  }
  void ShaderManager::SetMat3Uniform(const std::string& uniformName, const glm::mat3 value)
  {
    glUniformMatrix3fv(GetUniformLocation(uniformName), 1, GL_FALSE, glm::value_ptr(value));
  }
  void ShaderManager::SetMat4Uniform(const std::string& uniformName, const glm::mat4 value)
  {
    glUniformMatrix4fv(GetUniformLocation(uniformName), 1, GL_FALSE, glm::value_ptr(value));
  }

  GLint ShaderManager::GetUniformLocation(const std::string& uniformName)
  {
    auto& data = m_renderStorage.Programs[m_currentShaderProgram];
    if (!data.UniformLocations.contains(uniformName))
    {
      data.UniformLocations.emplace(uniformName, glGetUniformLocation(data.ProgramId, uniformName.c_str()));
    }
    return data.UniformLocations[uniformName];
  }

} // namespace LumiCore::Shaders

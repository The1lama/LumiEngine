#include "ShaderResource.h"

#include "../../Utility/FileUtility.h"
#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <cassert>
#include <utility>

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

  void ShaderManager::UpdateProgramUniforms(ShaderProgram& prog)
  {
    prog.UniformLocations.clear();

    GLint count = 0;
    glGetProgramiv(prog.ProgramId, GL_ACTIVE_UNIFORMS, &count);

    GLint size{0}; // size of the variable
    GLenum type; // what data type the uniform is

    const GLsizei nameBuffSize{255}; // max length of a variable name
    GLchar name[nameBuffSize]; // variable name in GLSL
    GLsizei lenght; // acutal lenght of the name

    for (int i = 0; i < count; ++i)
    {
      glGetActiveUniform(prog.ProgramId, (GLuint)i, nameBuffSize, &lenght, &size, &type, name);
      GLint location = glGetUniformLocation(prog.ProgramId, name);

      LOG_INFO("Uniform location {} of type {} with name {}", location, type, name);
      prog.UniformLocations[name] = location;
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

  ShaderProgram ShaderManager::CreateShaderProgram(const std::string& programName, const std::string& vertPath,
                                                   const std::string& fragPath, bool& succseeded)
  {
    ShaderProgram program;

    const std::string vertexSource = Utility::ReturnFileContent(vertPath);
    const std::string fragmentSource = Utility::ReturnFileContent(fragPath);

    ShaderComponent& vertexShader = CreateShaderComponent(GL_VERTEX_SHADER, vertexSource, vertPath);
    ShaderComponent& fragmentShader = CreateShaderComponent(GL_FRAGMENT_SHADER, fragmentSource, fragPath);

    if (vertexShader.ShaderId == 0 || fragmentShader.ShaderId == 0)
    {
      // do som error handeling, as the one or both shaders could not compile
      LOG_ERROR("Failed to not compile a shader component for program: {}", programName);

      succseeded = false;
      return program;
    }

    program.ProgramId = glCreateProgram();
    program.VsName = vertPath;
    program.FsName = fragPath;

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
      succseeded = false;
      return program;
    }

    LOG_INFO("{} Shader program was successfully created and linked", programName);

    succseeded = true;
    UpdateProgramUniforms(program);
    return program;
  }

  bool ShaderManager::CreateShaderProgram(const std::string& programName, const std::string& vertexFileName,
                                          const std::string& fragmentFileName)
  {
    bool sucsess;

    const std::string shaderBaseSourcePath = "assets/shaders/";

    m_renderStorage.Programs.emplace(programName,
                                     std::move(CreateShaderProgram(programName, shaderBaseSourcePath + vertexFileName,
                                                                   shaderBaseSourcePath + fragmentFileName, sucsess)));
    return sucsess;
  }

  const ShaderComponent& ShaderManager::GetShaderComponent(const std::string& component) const
  {
    assert(m_renderStorage.Shaders.contains(component) && "Shader component does not exist in created shaders");
    const auto& comp = m_renderStorage.Shaders.find(component);
    return comp->second;
  }

  bool ShaderManager::HotReloadShaderProgram(const std::string& programName, const ShaderProgram& program)
  {
    bool sucess;
    ShaderProgram newProgram = CreateShaderProgram(programName, program.VsName, program.FsName, sucess);

    if (!sucess)
    {
      LOG_ERROR("Could not Link {}, or compile {}, {} shader files.", programName, program.VsName, program.FsName);
      return false;
    }

    // Get the old shader and delete it.
    const auto& shader = GetShaderComponent(program.FsName);
    glDeleteShader(shader.ShaderId);

    m_renderStorage.Programs[programName] = newProgram;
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
    auto& program = m_renderStorage.Programs[programName];

    // Check if the file is dirty
    // The dirty pattern should be moved out of this function into another function that only runs when
    // We get back focus on the window of the game.
    {
      ShaderComponent& vertShader = m_renderStorage.Shaders[program.VsName];
      auto lastUpdatedVert = Utility::GetFileModifiedDateTime(program.VsName);
      vertShader.DirtyFlag = vertShader.DirtyFlag || vertShader.LastUpdated != lastUpdatedVert;
      if (vertShader.DirtyFlag)
      {
        LOG_WARNING(
            "{} Shader file has been changed. Times are Last, {}, Now: {}, Diff {}. Wil try and hot reaload the file",
            vertShader.Name, vertShader.LastUpdated, lastUpdatedVert, lastUpdatedVert - vertShader.LastUpdated);
        HotReloadShaderProgram(programName, program);
      }
    }
    {
      ShaderComponent& fragShader = m_renderStorage.Shaders[program.FsName];
      auto lastUpdatedFrag = Utility::GetFileModifiedDateTime(program.FsName);
      fragShader.DirtyFlag = fragShader.LastUpdated != lastUpdatedFrag || fragShader.DirtyFlag;
      if (fragShader.DirtyFlag)
      {
        LOG_WARNING(
            "{} Shader file has been changed. Times are Last, {}, Now: {}, Diff {}. Wil try and hot reaload the file",
            fragShader.Name, fragShader.LastUpdated, lastUpdatedFrag, lastUpdatedFrag - fragShader.LastUpdated);
        HotReloadShaderProgram(programName, program);
      }
    }

    // if it is then reload the shader

    m_currentShaderProgram = programName;
    glUseProgram(program.ProgramId);
  }
  void ShaderManager::UnuseShaderProgram()
  {
    glUseProgram(0);
    m_currentShaderProgram = "";
  }

  void ShaderManager::SetBoolUniform(const std::string& uniformName, const bool value)
  {
    auto [contains, location] = GetUniformLocation(uniformName);
    if (contains) glUniform1i(location, (int)value);
  }
  void ShaderManager::SetFloatUniform(const std::string& uniformName, const float value)
  {
    auto [contains, location] = GetUniformLocation(uniformName);
    if (contains) glUniform1f(location, value);
  }
  void ShaderManager::SetIntUniform(const std::string& uniformName, const int value)
  {
    auto [contains, location] = GetUniformLocation(uniformName);
    if (contains) glUniform1i(location, value);
  }
  void ShaderManager::SetVec3Uniform(const std::string& uniformName, const glm::vec3 value)
  {
    auto [contains, location] = GetUniformLocation(uniformName);
    if (contains) glUniform3fv(location, 1, glm::value_ptr(value));
  }
  void ShaderManager::SetMat3Uniform(const std::string& uniformName, const glm::mat3 value)
  {
    auto [contains, location] = GetUniformLocation(uniformName);
    if (contains) glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(value));
  }
  void ShaderManager::SetMat4Uniform(const std::string& uniformName, const glm::mat4 value)
  {
    auto [contains, location] = GetUniformLocation(uniformName);
    if (contains) glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
  }

  std::pair<bool, GLint> ShaderManager::GetUniformLocation(const std::string& uniformName)
  {
    auto& data = m_renderStorage.Programs[m_currentShaderProgram];
    const bool contains = data.UniformLocations.contains(uniformName);
    const GLint value = contains ? data.UniformLocations[uniformName] : -1;
    return std::make_pair(contains, value);
  }

} // namespace LumiCore::Shaders

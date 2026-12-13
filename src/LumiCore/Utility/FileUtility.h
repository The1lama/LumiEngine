#pragma once

#include "../assets/Texture.h"
#include "UtilityIncludes.h"

#include <chrono>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <glad/glad.h>
#include <iostream>
#include <stb_image.h>

#include <chrono>
#include <thread>

namespace LumiCore::Utility
{
  namespace fs = std::filesystem;

  /**
   * Check is a file exist in a given path
   *
   * @ const std::string& path: The path to the file
   *
   * @ return bool: If the file exist on said path
   */
  inline bool IsValidFile(const std::string& path)
  {
    std::ifstream file(path);
    return file.good();
  }

  /**
   * Check is a file exist in a given path and if the given file extentions is also included in said file
   *
   * @ const std::string& filePath: The file path to the file
   * @ const std::vector<std::string>& validExtentions: Is a vector of all the valid file extentions the files can have
   *
   * @ return bool: if both of the statements are true
   */
  inline bool IsValidFile(const std::string& filePath, const std::vector<std::string>& validExtentions)
  {
    const std::filesystem::path path(filePath);
    const bool isValidExtention = std::find(std::begin(validExtentions), std::end(validExtentions),
                                            path.extension().string()) != std::end(validExtentions);
    const bool fileExist = IsValidFile(filePath);

    return fileExist && isValidExtention;
  }

  inline std::vector<std::string> GetAllItemsFromDirectory(const std::string& path,
                                                           const std::vector<std::string>& extentions = {})
  {
    std::vector<std::string> files;

    // If we don't specify what file extentions we want to use, include all files in path

    // Need to traverse inside directories/subfolders

    for (const auto& entry : std::filesystem::recursive_directory_iterator(path))
    {
      const std::filesystem::path file = entry.path();

      if (extentions.empty() || IsValidFile(file.string(), extentions)) files.emplace_back(file.string());
    }
    return files;
  }

  inline std::string ReturnFileContent(const std::string& filePath)
  {

    std::ifstream file(filePath);
    if (!IsValidFile(filePath) || !file)
    {
      LOG_ERROR("Could not open file: {}", filePath);
      return "";
    }

    std::ostringstream contents;
    contents << file.rdbuf();
    return contents.str();
  }

  inline std::time_t GetFileModifiedDateTime(const std::string& filePath)
  {
    assert(IsValidFile(filePath) && "File path is not valid");
    const auto sysTime = std::chrono::clock_cast<std::chrono::system_clock>(std::filesystem::last_write_time(filePath));
    return std::chrono::system_clock::to_time_t(sysTime);
  }

  inline void SplitPathToTreeAndFile(const std::string& filePath, std::string& path, std::string& file)
  {
    std::filesystem::path fsPath(filePath);
    path = fsPath.parent_path().string() + '/';
    file = fsPath.filename().string();
  }


  /**
   * Generates a texture from a filepath that is given
   *
   * @ const std::string& filePath: The file path where the texture is located at
   *
   * @ return unsigned int: The texture Id that was genereated
   */
  inline unsigned int GenerateTextureId(const std::string& filePath)
  {
    stbi_set_flip_vertically_on_load(true);

    unsigned int id{0};
    int width;
    int height;
    int channels;


    // load the texture data
    unsigned char* data = stbi_load(filePath.c_str(), &width, &height, &channels, 0);
    if (data)
    {
      // generate texture object
      glGenTextures(1, &id);

      GLenum format;
      if (channels == 1) // Gray sacle
        format = GL_RED;
      else if (channels == 3) // RGB values
        format = GL_RGB;
      else if (channels == 4) // RBGA values
        format = GL_RGBA;

      glBindTexture(GL_TEXTURE_2D, id);

      // set texture optionsmesh
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

      glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
      glGenerateMipmap(GL_TEXTURE_2D);
    }
    else LOG_WARNING("Could not load in texture: {}", filePath);

    // Once we have called `glTexImage2D`, we have bound the texture object and
    // attached an image to it. We can generate a Mipmap with `glGenerateMipmap`,
    // and after that has been done it is good practice to free the image memory
    stbi_image_free(data);

    return id;
  }

  /**
   * Generates a texture from a filepath that is given
   *
   * @ const std::string& filename: the file name of the texture
   * @ const std::string& directory: the directory where the texture is located at
   *
   * @ return unsigned int: The texture Id that was genereated
   */
  inline unsigned int GenerateTextureId(const std::string& filename, const std::string& directory)
  {
    const std::string path = directory + '/' + filename;
    return GenerateTextureId(path);
  }

  /**
   * Create a new texture data. It will generate new texture
   *
   * @ return TextureData: newly created texture data struct
   */
  inline LumiCore::Assets::TextureData CreateTextureData(const std::string& filePath,
                                                         const std::string& type = "diffuse")
  {
    LumiCore::Assets::TextureData data;

    SplitPathToTreeAndFile(filePath, data.PathToFile, data.FileName);
    data.Id = GenerateTextureId(filePath);
    data.Type = type;
    data.LastUpdated = GetFileModifiedDateTime(filePath);

    data.Valid = data.Id != 0;

    return data;
  }

  inline bool WaitForFileReady(const std::string& path, const int maxAttempts = 20)
  {

    std::error_code err;
    uintmax_t prevSize{0};

    for (int i = 0; i < maxAttempts; ++i)
    {
      auto currentSize = fs::file_size(path, err);
      if (!err && currentSize > 0 && currentSize == prevSize) return true;

      prevSize = err ? 0 : currentSize;
      std::this_thread::sleep_for(std::chrono::milliseconds(15));
    }

    return false;
  }


} // namespace LumiCore::Utility

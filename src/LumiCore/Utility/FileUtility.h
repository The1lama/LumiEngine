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
    const auto sysTime = std::chrono::clock_cast<std::chrono::system_clock>(std::filesystem::last_write_time(filePath));
    return std::chrono::system_clock::to_time_t(sysTime);
  }

  inline void SplitPathToTreeAndFile(const std::string& filePath, std::string& path, std::string& file)
  {
    std::filesystem::path fsPath(filePath);
    path = fsPath.parent_path().string() + '/';
    file = fsPath.filename().string();
  }

  inline bool RemoveFile(const std::string& filePath)
  {
    return std::filesystem::remove(filePath);
  }


  /**
   * Generates a texture from a filepath that is given
   *
   * @ const std::string& filePath: The file path where the texture is located at
   *
   * @ return unsigned int: The texture Id that was genereated
   */
  unsigned int GenerateTextureId(const std::string& filePath);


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

    SplitPathToTreeAndFile(filePath, data.PathToResource, data.FileName);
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

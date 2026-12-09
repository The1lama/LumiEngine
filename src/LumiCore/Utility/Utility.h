#pragma once

#include "../logger/Logger.h"
#include "UtilityIncludes.h"
#include <format>
#include <glad/glad.h>

#include <stb_image.h>

namespace LumiCore::Utility
{

  /**
   * If a vector is greater or equal to a value
   *
   * @ std::vector<T> vector: The vector we want to get the size of
   * @ std::unsigned int value: The amount we want to check from
   *
   * @ return bool: if the vector size is greater or equal to value
   */
  template <typename T>
  inline bool VectorIsGreaterOrEqualTo(std::vector<T> vector, unsigned int value)
  {
    return vector.size() >= value;
  }


  /**
   * Checks if an item is contained in a vector
   *
   * @ cosnt std::vector<T>& vector: The vector we want to search
   * @ const T& item: The item we want to look up
   *
   * @ return bool: If the item is contained in vectector
   */
  template <typename T>
  inline bool ContainsInVector(const std::vector<T>& vector, const T& item)
  {
    return std::find(vector.begin(), vector.end(), item) != vector.end();
  }

  /**
   * Generates a texture from a filepath that is given
   *
   * @ const std::string& filePath: The file path where the texture is located at
   *
   * @ return unsigned int: The texture Id that was genereated
   */
  inline unsigned int GenerateTexture(const std::string& filePath)
  {
    stbi_set_flip_vertically_on_load(true);

    unsigned int id;
    int width, height, channels;
    // generate texture object
    glGenTextures(1, &id);

    // load the texture data
    unsigned char* data = stbi_load(filePath.c_str(), &width, &height, &channels, 0);
    if (data)
    {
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
  inline unsigned int GenerateTexture(const std::string& filename, const std::string& directory)
  {
    const std::string path = directory + '/' + filename;
    return GenerateTexture(path);
  }


} // namespace LumiCore::Utility

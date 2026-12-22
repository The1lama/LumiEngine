#include "FileUtility.h"
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace LumiCore::Utility
{
  unsigned int GenerateTextureId(const std::string& filePath)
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
} // namespace LumiCore::Utility

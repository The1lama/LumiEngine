#pragma once

#include "../LumiCore.fwd.h"

#include <ctime>
#include <string>

namespace LumiCore::Assets
{
  struct TextureData
  {
    bool Valid{false};
    bool IsDirty{false};

    unsigned int Id = 0;
    std::string Type = "diffuse";

    std::time_t LastUpdated;

    std::string FileName = "MissingTexture.png";
    std::string PathToFile = "assets/textures/";
  };

  struct Texture
  {
  private:
    TextureData m_data;

    bool HotReload();

  public:
    TextureData& GetData();

    Texture() = default;
    Texture(const std::string& filePath, Resources::AssetManagers& /*unused*/);
  };
} // namespace LumiCore::Assets


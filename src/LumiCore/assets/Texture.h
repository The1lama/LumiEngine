#pragma once

#include "../LumiCore.fwd.h"
#include "Utility/Classes/FileWatcher.h"

#include <string>

namespace LumiCore::Assets
{
  struct TextureData : public LumiCore::Utility::Class::FileWatcher
  {
    bool Valid{false};

    unsigned int Id = 0;
    std::string Type = "diffuse";

    TextureData()
    {
      FileName = "MissingTexture.png";
      PathToResource = "assets/textures/";
    }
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


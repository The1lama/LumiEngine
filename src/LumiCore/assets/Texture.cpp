#include "Texture.h"

#include "../ResourceManager.h"
#include "../Utility/FileUtility.h"

namespace LumiCore::Assets
{
  TextureData& Texture::GetData()
  {
    return m_data;
  }

  Texture::Texture(const std::string& filePath, Resources::AssetManagers& /*unused*/)
  {
    if (!filePath.empty()) m_data = Utility::CreateTextureData(filePath);
  }
} // namespace LumiCore::Assets


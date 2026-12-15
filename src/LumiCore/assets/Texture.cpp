#include "Texture.h"

#include "../ResourceManager.h"
#include "../Utility/FileUtility.h"
#include "../logger/Logger.h"

namespace LumiCore::Assets
{
  bool Texture::HotReload()
  {
    auto newData = Utility::CreateTextureData(m_data.PathToResource + m_data.FileName);
    if (!newData.Valid)
    {
      LOG_ERROR("Could not hot reload texture {}. Using the old texture", m_data.FileName);
      return false;
    }

    // clean up old texture.
    if (m_data.Id != 0)
    {
      glDeleteTextures(1, &m_data.Id);
      m_data.Id = 0;
      m_data.Valid = false;
    }

    // change out the data
    m_data = std::move(newData);
    return true;
  }

  TextureData& Texture::GetData()
  {

    if (m_data.DirtyFlagg)
    {
      LOG_WARNING("Model {} is dirty, we need to reload it...", m_data.PathToResource + m_data.FileName);
      HotReload();
    }

    return m_data;
  }

  Texture::Texture(const std::string& filePath, Resources::AssetManagers& /*unused*/)
  {
    if (!filePath.empty()) m_data = Utility::CreateTextureData(filePath);
  }
} // namespace LumiCore::Assets


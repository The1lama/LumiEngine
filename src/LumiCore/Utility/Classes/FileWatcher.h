#pragma once

#include <ctime>
#include <string>

namespace LumiCore::Utility::Class
{

  struct FileWatcher
  {
    bool DirtyFlagg{false};
    std::time_t LastUpdated;
    std::string FileName;
    std::string PathToResource;
  };

} // namespace LumiCore::Utility::Class


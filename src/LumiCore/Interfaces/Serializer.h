#pragma once

#include "nlohmann/json_fwd.hpp"
using namespace nlohmann;

namespace LumiCore::Interface
{

  struct ISerializable
  {
  public:
    virtual const json Serialize() const = 0;
    virtual void Deserialize(const json& data) = 0;
  };
} // namespace LumiCore::Interface


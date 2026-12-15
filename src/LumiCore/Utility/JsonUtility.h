#pragma once

#include "../logger/Logger.h"
#include "glm/vec3.hpp"
#include "nlohmann/json.hpp"


inline glm::vec3 ParseJsonVec3(const nlohmann::json& array, const std::string& typeName,
                               glm::vec3 fallbackValue = {0, 0, 0})
{
  if (array.size() < 3)
  {
    LOG_WARNING("When tying to parse {}, the array size was less than 3. Returning fallback value.", typeName);
    return fallbackValue;
  }

  return glm::vec3(array.at(0).get<float>(), array.at(1).get<float>(), array.at(2).get<float>());
}

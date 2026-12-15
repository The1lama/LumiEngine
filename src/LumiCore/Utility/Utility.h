#pragma once

#include "UtilityIncludes.h"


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


} // namespace LumiCore::Utility

#pragma once

#include "UtilityIncludes.h"

#ifndef _MSC_VER
#include <regex>
#endif

namespace LumiCore::Utility
{

  /**
   * This will split a string by a delimiter
   *
   * @ std::string s: The string to split
   * @ const std::string& delimiter: The character(s) that the string should be split with
   *
   * @ return std::vector<std::string>: A vector of the strings that is divided up by the delimiter
   */
  inline std::vector<std::string> SplitString(std::string s, const std::string& delimiter)
  {
    std::vector<std::string> tokens;

    size_t pos{0};
    std::string token;
    // - std::string::npos when used with len or this function .find, means "until
    // - the end of the string" .find(delimiter) searches for the first occurrence
    // in a string with the delimiter
    // - .substr() creates a new string string object from 0 to pos. pos is the
    // position until we find the delimiter
    // - .erase() we remove the newly copied string from the original string + the
    // delimiter
    while ((pos = s.find(delimiter)) != std::string::npos)
    {
      token = s.substr(0, pos);
      tokens.push_back(token);
      s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);

    return tokens;
  }

  //
  // Helper for removing unnecessary prefixes from component type
  inline static std::string CleanTypeName(const char* rawName)
  {
    std::string name(rawName);
    std::string cleanName;
    // remove struct/ class prefixes from MSVC

#ifdef _MSC_VER
    if (auto spacePos = name.find_last_of(' '); spacePos != std::string::npos)
    {
      name = name.substr(spacePos + 1);
    }
    // remove namespaces from name
    if (auto spacePos = name.find_last_of("::"); spacePos != std::string::npos)
    {
      name = name.substr(spacePos + 1);
    }
#else
    // Clean up code for clang/gcc
    if (!name.empty() && name.front() == 'N' && name.back() == 'E')
    {
      name = name.substr(1, name.size() - 2);
    }
    std::regex numPrefixReg("[0-9]+");
    std::sregex_token_iterator iter(name.begin(), name.end(), numPrefixReg, -1);
    std::sregex_token_iterator end;

    for (; iter != end; ++iter)
    {
      if (iter->length() > 0)
      {
        cleanName = iter->str();
      }
    }
#endif

    return cleanName.empty() ? name : cleanName;
  }

  /**
   * Replaces all characters in a string
   *
   * @ std::string str: The string we want to modify
   * @ const std::string& from: The character(s) we want to replace
   * @ const std::string& to: The character(s) we want to replace with
   *
   * @ return std::string: The new string with the changed character(s)
   */
  inline std::string ReplaceAllChar(std::string str, const std::string& from, const std::string& to)
  {
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::string::npos)
    {
      str.replace(start_pos, from.length(), to);
      start_pos += to.length(); // Handles case where 'to' is a substring of 'from'
    }
    return str;
  }

} // namespace LumiCore::Utility

#pragma once

#include "../Utility/Classes/Singleton.h"
#include "imgui.h"
#include <chrono>
#include <fstream>

namespace LumiCore::Logger
{

  // Log level enums
  enum class ELogVerbose
  {
    LDEBUG = 0,
    LINFO = 1,
    LWARNING = 2,
    LCRITICAL = 3,
    LERROR = 4,
  };

  class Logger : public Utility::Class::Singleton<Logger>
  {
  private:
    struct LogData
    {
      std::string Time;
      std::string Info;
      std::string Location;
      ELogVerbose VerboseLevel;
    };


    std::vector<LogData> m_history;

    ELogVerbose m_minLogLevel = ELogVerbose::LDEBUG;

    std::string GetCurrentTime() const;
    std::string FormatExectionLocation(const std::string& executionFile, const int lineNumber) const;

    std::ofstream m_currentFile;

  protected:
    const std::string m_logFile = "debug/log";

    bool FileExist(const std::string filePath);
    bool RenameOldFile(const std::string& oldFile);
    int GetFileAmountInDirectory(const std::string& filePath);

    void LogToConsole(const LogData& data);
    void LogToFile(const std::string& logInfo);

    std::string EnumToString(const ELogVerbose level) const;
    std::string LogFormat(const LogData& data);

  public:
    Logger();
    ~Logger();

    // Send out a log that prints out on console and writes to file
    void Log(const std::string& message, const ELogVerbose logLevel, const std::string& executionFile,
             const int lineNumber);

    // Used if we want to change the logfile
    void ChangeLogFile(std::string filePath);

    void DrawLogWindow();
  };

} // namespace LumiCore::Logger


extern template class LumiCore::Utility::Class::Singleton<LumiCore::Logger::Logger>;

#define LOG(verbosity, message, ...)                                                                                   \
  do                                                                                                                   \
  {                                                                                                                    \
    if (MIN_LOG_LEVEL <= static_cast<int>(verbosity))                                                                  \
      LumiCore::Logger::Logger::GetInstance()->Log(std::format(message __VA_OPT__(, ) __VA_ARGS__), verbosity,         \
                                                   __FILE__, __LINE__);                                                \
  }                                                                                                                    \
  while (0)

#define LOG_DEBUG(message, ...) LOG(LumiCore::Logger::ELogVerbose::LDEBUG, message __VA_OPT__(, ) __VA_ARGS__)
#define LOG_INFO(message, ...) LOG(LumiCore::Logger::ELogVerbose::LINFO, message __VA_OPT__(, ) __VA_ARGS__)
#define LOG_WARNING(message, ...) LOG(LumiCore::Logger::ELogVerbose::LWARNING, message __VA_OPT__(, ) __VA_ARGS__)
#define LOG_CRITICAL(message, ...) LOG(LumiCore::Logger::ELogVerbose::LCRITICAL, message __VA_OPT__(, ) __VA_ARGS__)
#define LOG_ERROR(message, ...) LOG(LumiCore::Logger::ELogVerbose::LERROR, message __VA_OPT__(, ) __VA_ARGS__)

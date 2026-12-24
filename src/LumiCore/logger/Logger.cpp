#include "Logger.h"
#include "imgui.h"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace LumiCore::Logger
{


  Logger::Logger()
  {
    ChangeLogFile(m_logFile);
  };
  Logger::~Logger()
  {
    if (m_currentFile.is_open())
    {
      m_currentFile.close();
    }
  };

#pragma region Log

  void Logger::Log(const std::string& message, const ELogVerbose logLevel, const std::string& executionFile,
                   const int lineNumber)
  {

    LogData data(GetCurrentTime(), message, FormatExectionLocation(executionFile, lineNumber), logLevel);

    const std::string logInfo = LogFormat(data);

    LogToConsole(data);

    if (m_currentFile.is_open())
    {
      LogToFile(logInfo);
    }
  };

  std::string Logger::LogFormat(const LogData& data)
  {

    return std::string(
        std::format("[{}][{}]{} {}\n", data.Time, EnumToString(data.VerboseLevel), data.Location, data.Info));
  }

  void Logger::LogToConsole(const LogData& data)
  {
    const std::string info = LogFormat(data);
    m_history.emplace_back(data);
    std::cout << info;
  };

  void Logger::LogToFile(const std::string& logInfo)
  {
    if (!m_currentFile && !m_currentFile.is_open())
    {

      const std::string message = "Could not log to file, as it is not opened, OR there is no log file "
                                  "to write to";
      const LogData data(GetCurrentTime(), message, FormatExectionLocation(__FILE__, __LINE__), ELogVerbose::LCRITICAL);
      std::string logInfo = LogFormat(data);
      LogToConsole(data);

      return;
    }

    // Append to file with the log info
    m_currentFile << logInfo;
  };

  void Logger::ChangeLogFile(std::string filePath)
  {
    auto workingDir = std::filesystem::current_path();

    auto thing = workingDir.append(filePath);
    std::string newFilePath = thing.string();

    std::filesystem::path pathObj(newFilePath);
    if (pathObj.has_parent_path())
    {
      std::filesystem::create_directories(pathObj.parent_path());
    }

    // check if the file is open
    if (m_currentFile.is_open())
    {
      m_currentFile.close();
    }
    // Check if there is already a file with name
    // if: Rename the old file
    if (FileExist(newFilePath))
    {
      RenameOldFile(newFilePath);
    }

    // Apppend to file automatiacly, will create file if not exsiting already.
    // then open the new file
    m_currentFile.open(newFilePath, std::ios::app);

    if (!m_currentFile.is_open())
    {
      const std::string message(std::format("Could not open log file: {}", newFilePath));
      const LogData data(GetCurrentTime(), message, FormatExectionLocation(__FILE__, __LINE__), ELogVerbose::LCRITICAL);
      std::string logInfo = LogFormat(data);
      LogToConsole(data);
    }
    else
    {
      const std::string message(std::format("Switched log file to: {}", newFilePath));
      const LogData data(GetCurrentTime(), message, FormatExectionLocation(__FILE__, __LINE__), ELogVerbose::LINFO);
      std::string logInfo = LogFormat(data);
      LogToConsole(data);
    }
  }

  std::string Logger::GetCurrentTime() const
  {
    const auto localTime = std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()};
    return std::format("{:%Y-%m-%d %T}", localTime);
  }

  std::string Logger::FormatExectionLocation(const std::string& executionFile, const int lineNumber) const
  {
    // Get current timestamp
    return std::format("[{}:{}]", executionFile, lineNumber);
  }

  bool Logger::FileExist(const std::string filePath)
  {
    std::ifstream fiel(filePath);
    return fiel.good();
  }

  bool Logger::RenameOldFile(const std::string& oldFile)
  {

    std::filesystem::path bakFile(oldFile);
    int fileAmount = GetFileAmountInDirectory(bakFile.parent_path().string());

    std::string bakFilePath = std::format("{}_bakNr_{}", bakFile.string(), std::to_string(fileAmount));
    std::rename(oldFile.c_str(), bakFilePath.c_str());

    const std::string message(std::format("Renamed old log file to: {}", bakFilePath));
    const LogData data(GetCurrentTime(), message, FormatExectionLocation(__FILE__, __LINE__), ELogVerbose::LINFO);
    std::string logInfo = LogFormat(data);
    LogToConsole(data);
    return true;
  }

  int Logger::GetFileAmountInDirectory(const std::string& filePath)
  {
    int fileAmount{0};
    for (const auto& entry : std::filesystem::directory_iterator(filePath))
    {
      ++fileAmount;
    }
    return fileAmount;
  }

  std::string Logger::EnumToString(const ELogVerbose level) const
  {
    switch (level)
    {
    case ELogVerbose::LDEBUG:
      return std::string("DEBUG");
    case ELogVerbose::LINFO:
      return std::string("INFO");
    case ELogVerbose::LWARNING:
      return std::string("WARNING");
    case ELogVerbose::LCRITICAL:
      return std::string("CRITICAL");
    case ELogVerbose::LERROR:
      return std::string("ERROR");
    default:
      return std::string("NONE");
    }
  }

#pragma endregion Log

  void Logger::DrawLogWindow()
  {
    ImGui::Begin("Debug Console");
    static ImGuiTextFilter filter;

    if (ImGui::BeginPopup("Options"))
    {
      if (ImGui::SmallButton("Clear")) m_history.clear();
      if (ImGui::SmallButton("Copy All"))
      {
        ImGui::LogToClipboard();
        for (const auto& item : m_history)
        {
          const std::string text = LogFormat(item);
          if (filter.PassFilter(text.c_str())) ImGui::LogText("%s", text.c_str());
        }
        ImGui::LogFinish();
      }
      ImGui::EndPopup();
    }

    if (ImGui::Button("Options")) ImGui::OpenPopup("Options");
    ImGui::SameLine();

    filter.Draw("Filter (inc,-exc)");

    ImGui::Separator();

    ImGuiStyle& style = ImGui::GetStyle();
    const float footer_height_to_reserve =
        style.SeparatorSize + style.ItemSpacing.y + ImGui::GetFrameHeightWithSpacing();
    if (ImGui::BeginChild("ScrollingRegion", ImVec2(0, -footer_height_to_reserve), ImGuiChildFlags_NavFlattened,
                          ImGuiWindowFlags_HorizontalScrollbar))
    {
      int i{0};
      for (const auto& item : m_history)
      {
        const std::string text = LogFormat(item);
        if (!filter.PassFilter(text.c_str())) continue;

        ImVec4 color = ImVec4(0.9f, 0.9f, 0.9f, 1.0f); // GRAY // INFO
        if (item.VerboseLevel == ELogVerbose::LERROR) color = ImVec4(0.804f, 0.11f, 0.094f, 1.0f);
        else if (item.VerboseLevel == ELogVerbose::LCRITICAL) color = ImVec4(0.471f, 0.024f, 0.024f, 1.0f);
        else if (item.VerboseLevel == ELogVerbose::LWARNING) color = ImVec4(0.945f, 0.765f, 0.22f, 1.0f);
        else if (item.VerboseLevel == ELogVerbose::LDEBUG) color = ImVec4(0.275f, 0.51f, 0.706f, 1.0f);

        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.2f, 0.5f, 0.8f, 0.18f)); // BLUE
        ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(0.2f, 0.5f, 0.8f, 0.60f)); // MORE BLUE WITH ALPHA

        ImGui::PushID(i);
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        if (ImGui::Selectable(text.c_str()))
        {
          ImGui::SetClipboardText(text.c_str());
        }

        ImGui::PopStyleColor(3);
        ImGui::PopID();

        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
        {
          ImGui::SetScrollHereY(1.0f);
        }
        ++i;
      }
    }
    ImGui::EndChild();

    ImGui::End();
  }


} // namespace LumiCore::Logger

template class LumiCore::Utility::Class::Singleton<LumiCore::Logger::Logger>;

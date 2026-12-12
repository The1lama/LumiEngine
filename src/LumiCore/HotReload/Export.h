#pragma once

#include "../LumiCore.fwd.h"

#include <ctime>
#include <dlfcn.h>
#include <filesystem>
#include <memory>
#include <vector>

#define LUMI_EXPORT extern "C"

using UpdatePlayerIntentFn = void (*)(LumiCore::ECS::ECSFacade* systems,
                                      std::vector<std::unique_ptr<PlayerStuff::Player>>& players);
namespace LumiCore::LoadExtern
{
  namespace fs = std::filesystem;

  constexpr const char* dllPath = "./libLumiGame.so";
  constexpr const char* dllTempPath = "./libLumiGame_Temp.so";

  struct EcsSystemFns
  {
    UpdatePlayerIntentFn PlayerIntent;
  };

  struct EcsSystemLib
  {
    EcsSystemFns Functions;
    void* Handel;
    fs::path OriginalPath{};
    std::time_t LastUpdatedTime;
  };

  EcsSystemFns LoadFunctions(void* handel);
  EcsSystemLib LoadLibrary();
  bool ReloadLibrary(EcsSystemLib& library);


} // namespace LumiCore::LoadExtern

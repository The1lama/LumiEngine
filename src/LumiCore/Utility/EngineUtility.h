#pragma once

#include "LumiCore.fwd.h"
#include "UtilityIncludes.h"

namespace LumiCore::Utility
{

  void CheckDirtyFlags(LumiCore::Shaders::ShaderManager* shaderManager, LumiCore::LoadExtern::EcsSystemLib& lib,
                       LumiCore::Resources::AssetManagers& resources);

} // namespace LumiCore::Utility

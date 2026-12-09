#pragma once

#include "../../LumiCore.fwd.h"
#include "../EcsFacade.h"
#include "../System.h"

namespace LumiCore::ECS::Systems
{

  class RenderSystem : public BaseSystem
  {
  public:
    void Render(LumiCore::Shaders::ShaderManager& shaderManager, Resources::AssetManagers& resources);
  };

  LUMI_REGISTER_SYSTEM(RenderSystem);
  LUMI_REGISTER_SYSTEM_SIGNATURE(RenderSystem, LumiCore::Transform, LumiCore::ModelComponent);

} // namespace LumiCore::ECS::Systems

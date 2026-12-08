#pragma once

#include "../EcsFacade.h"
#include "../System.h"

class Shader;

namespace LumiCore
{
  class Transform;
  class ModelComponent;

  namespace Resources
  {
    struct AssetManagers;
  } // namespace Resources

} // namespace LumiCore

namespace LumiCore::ECS::Systems
{

  class RenderSystem : public BaseSystem
  {
  public:
    void Render(Shader& shader, Resources::AssetManagers& resources);
  };

  LUMI_REGISTER_SYSTEM(RenderSystem);
  LUMI_REGISTER_SYSTEM_SIGNATURE(RenderSystem, LumiCore::Transform, LumiCore::ModelComponent);

} // namespace LumiCore::ECS::Systems

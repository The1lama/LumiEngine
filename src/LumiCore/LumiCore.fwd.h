#pragma once

class Shader;
class Mesh;

namespace LumiCore
{
  class Transform;
  class ModelComponent;

  // ComponentTypes.h
  class BaseComponent;
  class Transform;
  class ModelComponent;
  class PlayerComponent;
  struct Texture;

  namespace Resources
  {
    class AssetManagers;
  } // namespace Resources

  // ShaderResources.h
  namespace Shaders
  {
    struct ShaderComponent;
    struct ShaderProgram;
    struct RenderGlobals;
    class ShaderManager;
  } // namespace Shaders

  // FrameBuffer.h
  namespace Render
  {
    class FrameBufferObject;
  } // namespace Render
  namespace Renderer
  {
    struct RenderData;
  } // namespace Renderer

} // namespace LumiCore



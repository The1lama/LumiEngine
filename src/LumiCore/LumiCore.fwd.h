#pragma once

class Shader;

struct GLFWwindow;

namespace PlayerStuff
{
  struct Player;
  struct PlayerActions;
  struct PlayerActionHistory;
} // namespace PlayerStuff

namespace Editor
{
  class Window;
} // namespace Editor

namespace LumiCore
{
  namespace Assets
  {
    struct Vertex;
    struct MeshData;
    class Mesh;
    class Model;

    class ModelData;
    class ModelSerializer;

    struct Texture;
    struct TextureData;

  } // namespace Assets


  class Camera;
  class Transform;
  class ModelComponent;

  // ComponentTypes.h
  class BaseComponent;
  class Transform;
  class ModelComponent;
  class PlayerComponent;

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

  namespace Scene
  {
    struct Scene;
    class SceneManager;
  } // namespace Scene

  // Components.h
  namespace ECS
  {
    class BaseSystem;
    namespace Systems
    {
      class ImGuiSystem;
      class PlayerSystem;
      class RenderSystem;
    } // namespace Systems

    class IComponentArray;
    template <typename T>
    class ComponentArray;
    class ComponentManager;
    struct ComponentInfo;

    class EntityManager; // Entity.h
    class SystemsManager; // Systems.h
    class ECSFacade; // ECSFacade.h
  } // namespace ECS

  namespace Class
  {
    struct FileWatcher;
  } // namespace Class

  namespace InputSystem
  {
    struct InputKeyBind;
  } // namespace InputSystem

  namespace LoadExtern
  {
    struct EcsSystemFns;
    struct EcsSystemLib;
  } // namespace LoadExtern

} // namespace LumiCore



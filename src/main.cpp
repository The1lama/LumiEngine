#include "ECS/EcsFacade.h"
#include "LumiCore/Editor/EditorWindows.h"
#include "LumiCore/HotReload/EcsSystemLib.h"
#include "LumiCore/InputSystem/InputSystem.h"
#include "LumiCore/Render/Renderer.h"
#include "LumiCore/ResourceManager.h"
#include "LumiCore/Scene/SceneManager.h"
#include "LumiCore/logger/Logger.h"

#ifdef EDITOR_ENABLED
#include "Utility/EngineUtility.h"
#endif

#include <format>
#include <memory>
#include <string>

int main()
{
  LOG(LumiCore::Logger::ELogVerbose::LINFO, "Debugger initialized");

  // 1. The first this we initialize in the application
  std::unique_ptr<LumiCore::Renderer> renderer = std::make_unique<LumiCore::Renderer>();

  // 2.
  // Initialize ECS and register components that we can use, Initialize needs to be explicitly called, because of how we
  // have set up the automatically adding the components and the systems we use.
  auto* ecs = LumiCore::ECS::ECSFacade::GetInstance();
  ecs->Initialize();

  // 3.
  // This needs to be called before we initialize ImGui. So that ImGui callbacks does not get
  // ignored. Such as Backspace, CTRL
  //
  // Initializes Input system so it is a singleton should only need to do once
  LumiCore::InputSystem::InputSystem::GetInstance()->Initialize(renderer->GetWindow());

  // 4.
  // This need to be called after inputManager so that the imgui library does not steal our inputs away, and that
  // we are initializing the input callbacks and that stuff inside the inputmanager;
  // Editor::Window imGuiWindows(renderer->GetWindow());
  if (auto* editorWindow = renderer->GetEditorWindow()) editorWindow->Initialize(renderer->GetWindow());

  // 5.
  // Creates the scene/world and populates it with the scene that we are loading
  auto* sceneManager = LumiCore::Scene::SceneManager::GetInstance();
  {
    const std::string level = std::string("cats.lscene"); // main.lscene // guy.lscene // cats.lscene
    sceneManager->SwitchScene(level);
  }
  sceneManager->CreateNewPlayer();

  ///////////////

  bool focusLastFrame{false};
  LumiCore::Resources::AssetManagers resources;
  auto systemDll = LumiCore::LoadExtern::LoadLibrary();

#ifdef EDITOR_ENABLED
  // callback funcion for refocus on window
  using EventType = LumiCore::Utility::Class::EventSystem<LumiCore::Renderer*, LumiCore::LoadExtern::EcsSystemLib&,
                                                          LumiCore::Resources::AssetManagers&>;

  EventType onRefocus = EventType();

  onRefocus.Attach([](LumiCore::Renderer* renderer, LumiCore::LoadExtern::EcsSystemLib& systemDll,
                      LumiCore::Resources::AssetManagers& resources)
                   { LumiCore::Utility::CheckDirtyFlags(renderer->GetShaderManager(), systemDll, resources); });
#endif

  /* Loop until the user closes the window */
  while (!glfwWindowShouldClose(renderer->GetWindow()))
  {
    float runningTime = (float)glfwGetTime();

    const bool hasFocus = renderer->GetEditorWindow()->HasWindowFocus(renderer->GetWindow());
    if (hasFocus && !focusLastFrame)
    {
      LOG_INFO("Got window focus");

#ifdef EDITOR_ENABLED
      onRefocus.Notify(renderer.get(), systemDll, resources);
#endif
    }
    focusLastFrame = hasFocus;

    renderer->BeginRender();

    //////////////////////
    //// Handle input ////
    //////////////////////

    // need to call update so that we can send out the event for the different key states
    // inputManager.Update();
    LumiCore::InputSystem::InputSystem::GetInstance()->Update();
    //////////////////////
    //// Handle Logic ////
    //////////////////////

    systemDll.Functions.PlayerIntent(ecs, sceneManager->GetAllPlayers());

    //////////////////////////
    //// Handle Rendering ////
    //////////////////////////

    /* Render here */
    renderer->RenderPlay((int)sceneManager->GetAllPlayerCount(), sceneManager->GetAllPlayers(), resources);

    renderer->EndRender();
  }

#ifdef EDITOR_ENABLED
  onRefocus.Clear();
#endif

  // Clean up all of the keybinds we have added
  LumiCore::InputSystem::InputSystem::GetInstance()->Reset();

  renderer.reset();
  LumiCore::Scene::SceneManager::GetInstance()->Shutdown();

  LumiCore::ECS::ECSFacade::GetInstance()->Shutdown();
  LumiCore::LoadExtern::ReleaseLibrary(systemDll);
  return 0;
}

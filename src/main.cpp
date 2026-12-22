#include "ECS/EcsFacade.h"
#include "LumiCore/Editor/EditorWindows.h"
#include "LumiCore/HotReload/EcsSystemLib.h"
#include "LumiCore/InputSystem/InputSystem.h"
#include "LumiCore/Render/Renderer.h"
#include "LumiCore/ResourceManager.h"
#include "LumiCore/Scene/SceneManager.h"
#include "LumiCore/Utility/EngineUtility.h"
#include "LumiCore/logger/Logger.h"

#include <format>
#include <memory>
#include <string>
#include <vector>

int main()
{
  LOG(LumiCore::Logger::ELogVerbose::INFO, "Debugger initialized");

  // 1.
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
  auto& inputManager = LumiCore::InputSystem::InputSystem::GetInstance()->Initialize(renderer->GetWindow());

  // 4.
  std::unique_ptr<LumiCore::Scene::SceneManager> sceneManager = std::make_unique<LumiCore::Scene::SceneManager>();
  {
    const std::vector<std::string> allscenes = sceneManager->GetAllScenes();
    std::string level = std::string("cats.lscene"); // main.lscene // guy.lscene // cats.lscene
    sceneManager->SwitchScene(level);
  }
  sceneManager->CreateNewPlayer();

  // 5.
  // This need to be called after inputManager so that the imgui library does not steal our inputs away, and that
  // we are initializing the input callbacks and that stuff inside the inputmanager;
  Editor::Window imGuiWindows(renderer->GetWindow());
  imGuiWindows.Initialize(sceneManager.get());

  ///////////////

  bool focusLastFrame{false};
  LumiCore::Resources::AssetManagers resources;
  auto systemDll = LumiCore::LoadExtern::LoadLibrary();


  // callback funcion for refocus on window
  using EventType = LumiCore::Utility::Class::EventSystem<LumiCore::Renderer*, LumiCore::LoadExtern::EcsSystemLib&,
                                                          LumiCore::Resources::AssetManagers&>;
  EventType onRefocus = EventType();

  onRefocus.Attach([](LumiCore::Renderer* renderer, LumiCore::LoadExtern::EcsSystemLib& systemDll,
                      LumiCore::Resources::AssetManagers& resources)
                   { LumiCore::Utility::CheckDirtyFlags(renderer->GetShaderManager(), systemDll, resources); });


  /* Loop until the user closes the window */
  while (!glfwWindowShouldClose(renderer->GetWindow()))
  {
    float runningTime = (float)glfwGetTime();

    const bool hasFocus = imGuiWindows.HasWindowFocus(renderer->GetWindow());
    if (hasFocus && !focusLastFrame)
    {
      LOG_INFO("Got window focus");
      // do check bout dirty flags
      // LumiCore::Utility::CheckDirtyFlags(renderer->GetShaderManager(), systemDll, resources);
      onRefocus.Notify(renderer.get(), systemDll, resources);
    }
    focusLastFrame = hasFocus;

    renderer->BeginRender(imGuiWindows);

    //////////////////////
    //// Handle input ////
    //////////////////////

    // need to call update so that we can send out the event for the different key states
    inputManager.Update();

    //////////////////////
    //// Handle Logic ////
    //////////////////////

    systemDll.Functions.PlayerIntent(ecs, sceneManager->GetAllPlayers());

    //////////////////////////
    //// Handle Rendering ////
    //////////////////////////

    /* Render here */
    renderer->RenderPlay((int)sceneManager->GetAllPlayerCount(), sceneManager->GetAllPlayers(), resources);

    renderer->EndRender(imGuiWindows);
  }

  onRefocus.Clear();
  imGuiWindows.CleanUp();

  // Clean up all of the keybinds we have added
  inputManager.Reset();

  renderer.reset();
  return 0;
}

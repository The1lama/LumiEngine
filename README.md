# Lumi Engine
------

# Dependencies
- xmake
- c++ 20
- glfw
- glad
- glm
- stb
- minizip
- assimp
- ImGui
- nlohmann/json

# Install
Add **compile_commands.json** file with command `xmake project -k compile_commands`

Generate **.sln** files with `xmake project -k vsxmake`

To compile the program just run `xmake` and then to run the program `xmake run`
Or run the `compile.sh` file to compile and run the program.

---
# Week 1
**Tag Version:** `Week1/2dHouse` 

This week I implemented render of a house with triangles and quads. With the refactor I started with abstraction of the objects to a mesh class and child classes of the mesh class, so I can easily create more objects such as circle, cubes, or planes easier. 

To change the rooftop color use the space key

This is the house progress.

![Week1Progress.](media/Week1House.png)

---
# Week 2 
**Tag Version:** `Week2/3dObject`

This week I implemented rendering of basic 3D Objects in world. With it I also implemented 
projection matrices, view matrix and model matrix that would be renderd in the world.

The Basic Objects is Cube, Pyramid, Sphere.
Each of the different objects ether moves, rotates or scales 

There is two different projection matrices that we can switch between with keypress `2`. 
The two is `Perspective` and `Orthographic` projection.

![Week2Progress.](media/Week2Objects.png)

---
# Week 3 
**Tag Version:** `Week3/ObjectLoader`

This week I have implemented two different object loaders. One custom made and the other with Assimp.

We have added 5 different objects that we can load in. We also have added a resource manager where we
can get or create new object meshes, so we dont create duplicate models.

We have also added a lighting model of Phong. This is so we can create shadows on the objects and to 
test the normals if they are correct on the models we are loading in.

![Week3Progress.](media/Week3Loader.png)

---
# Week 4 
**Tag Version:** `Week4/SplitScene`

This week I have implemented two player split screen and scene loader, using my own formatting.

How the split screen works is by modifying an int variable `activePlayers` from a 1 to 2, and then it will 
give me split screen mode or single mode.

| Action | Player 1 | Player 2 |
| --------------- | --------------- | --------------- |
| Forward | W | Up |
| Backward | S | Down |
| Yaw Right | D | Right |
| Yaw Left | A | Left |
| Pitch Up | E | PgUp |
| Pitch Down | Q | PgDn |


How to switch scene then is with the gui library ImGui. Where we have the potions for where we can 
see some stats about the game and player Transforms. Right now we have three different scenes we can 
switch between.

![Week4Progress.](media/Week4SplitScene.png)

---

# Week 5 
**Tag Version:** `Week5/ECS`

This week I have implemented a custom made Entity Component System (ECS) for the engine. 

All of the objects in the scene are stored in the world with different kinds of components, that gets added when we load from the scene.
The player is also a entity that have the compoents of playerComponent and Transform, but it also still have the player struct that stores the camera and intent.

![Week5Progress.](media/Week5ECS.png)

---

# Week 6 
**Tag Version:** `Week6/LevelEditor`

This week I have implemented a more customizable level editor with the help of ImGui. I have also refactored the scene file to be in JSON formatting, and thus added the library **nlohmann/json* for JSON parsing.

What has changed is that I have implemented Inspector, Hierarchy, console, and scene window, where every diffrent window is doing their own thing. 

- Inspector displays the selected entities component and makes it so we can edit them.
- Hierarchy displays all entities, and we can select one entity to inspect
- console displays the debug output that we are logging with the logger 
- scene displays the renderer scene that we are seeing the world in. 

How we are rendering the scene is in a framebuffer texture, that we bind and unbind between the render calls, and then using the texture to display an image in the ImGui Scene window. 

https://github.com/user-attachments/assets/769ef30d-334f-4ba3-82b7-1298024eda1c

# Week 7 
**Tag Version:** `Week7/Hotreloading`

This week I have implemented hot reloading for objects, textures, shaders, functions. 

What changed in the codebase is how we are storing my texture data, models/objects, data, that I split up the project into different dll's.

How I stored the texture, model data before was in a "raw" form so that I could not easily modify the current model with new data.
So I moved out the parts that was model/texture/shader specific and started storing them as a separate struct that we could easily change. 
This was done so that when we hot reload the resources we could create a temporary struct of the data, and see if it was successful in creating the new data.
If it was then we would just override the old struct with the new data.

How we are hot reloading C++ functions was by creating new library just for hot reloading said function, it is not streamed of how we are adding new 
functions that we want to hot reload right now. 

To create a hot reloadable function we first need to define a couple of things such as that file name we should look for when checking if the file is dirty.
What library we should use, if we are in windows we should use `<windows.h>` but on Linux we use `<dlfcn.h>`. And becuase we are using two different libraries 
we also need to define some macro functions that has the same name, like `LUMI_API`. In windows we use the `__declspec(dllexport)` and in Linux we don't really need 
anything but we have added `__attribute__((visibility("default")))` becuase of if we would try and have some compiler optimization such as `-fvissability=hidden`. 
Which tells the compiler that in a shared library it should hide functions, variables, classes by default. This is used because we get smaller binary size, faster load times,
better optimizations, prevents symbol collision.

<details>
<summary> Code Snippet</summary>

``` cpp
#ifdef _WIN32
#include <windows.h>
#define LUMI_API extern "C" __declspec(dllexport)
#define LUMI_LIB_HANDLER HMODULE
#define LUMI_LOAD_LIB(filePath) LoadLibraryA(filePath)
#define LUMI_UNLOAD_LIB(handler) (FreeLibrary(handler) == 0)
#define LUMI_LIB_FUNCTIONS(handle, functionName) GetProcAddress(handle, functionName)
#define LUMI_LIB_ERROR GetLastError()
inline constexpr const char* dllPath = "LumiGame_Compiled.dll";
inline constexpr const char* dllTempPath = "LumiGame_Temp.dll";

#else
#include <dlfcn.h>
#define LUMI_API extern "C" __attribute__((visibility("default")))
#define LUMI_LIB_HANDLER void*
#define LUMI_LOAD_LIB(filePath) dlopen(filePath, RTLD_NOW)
#define LUMI_UNLOAD_LIB(handler) dlclose(handler) == 0
#define LUMI_LIB_FUNCTIONS(handle, functionName) dlsym(handle, functionName)
#define LUMI_LIB_ERROR dlerror()
inline constexpr const char* dllPath = "./libLumiGame_Compiled.so";
inline constexpr const char* dllTempPath = "./libLumiGame_Temp.so";
#endif
```

</details>

So right now we have one function that is hot reloadable that is the player system from the ECS systems. To do this we add the macro `LUMI_API` before the function name, 
in the global space. 

What is needed for my hot reloading is to create a struct, for this it is called `EcsSystemLib` that is basically the dll file that we want to use. 
Inside it there is another struct named `EcsSystemFns` which keeps track of the functions that we want to load in from the other dll file `LumiGame`. 
These functions and function definitions are what we are going to interact with from the main part of the engine `LumiCore`.

<details>
<summary> Code Snippet</summary>

``` cpp
// Inside the Library `LumiGame`
LUMI_API void PlayerSystemUpdateIntent(LumiCore::ECS::ECSFacade* ecs, std::vector<std::unique_ptr<PlayerStuff::Player>>& players);

// Inside the file `EcsSystemLib.h`

using UpdatePlayerIntentFn = void (*)(LumiCore::ECS::ECSFacade* systems,
                                      std::vector<std::unique_ptr<PlayerStuff::Player>>& players);

struct EcsSystemFns
{
UpdatePlayerIntentFn PlayerIntent;
};

struct EcsSystemLib : public LumiCore::Utility::Class::FileWatcher
{
EcsSystemFns Functions;
LUMI_LIB_HANDLER Handel;
};

```

</details>

https://github.com/user-attachments/assets/c94dcd6a-7809-4aa6-801b-2c6335956979


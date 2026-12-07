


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



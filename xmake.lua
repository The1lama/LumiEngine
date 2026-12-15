set_defaultmode("debug")
add_rules("mode.debug", "mode.release")

add_rules("plugin.compile_commands.autoupdate", { outputdir = "." })
add_rules("plugin.vsxmake.autoupdate")

set_languages("c++20")

add_requires("nlohmann_json 3.12.0")
add_requires("glfw")
add_requires("stb 2026.03.18")
add_requires("minizip 1.3.2")
add_requires("assimp 6.0.5", {
  debug = is_mode("debug")
  }
)
add_requires("imgui 1.92.9+b-docking", {
  configs = {
    shared = true,
    opengl3 = true,
    glfw = true
  }
})

-- OpenGL Version
local GL_MAJOR_VERSION = 4
local GL_MINOR_VERSION = 6

-- OpenGL Extensions
local glad_extensions = {
  -- Add glad extensions if you want it later
}

-- OpenGL Loader
local gl_api = "gl=" .. GL_MAJOR_VERSION .. "." .. GL_MINOR_VERSION

add_requires("glad v0.1.36", {
	configs = {
		spec = "gl",
		api = gl_api,
		profile = "core",
		extensions = table.concat(glad_extensions, ","),
		generator = "c",
		loader = true,
	},
})

add_requires("glm 1.0.3")

-- Core Engine Library
target("LumiCore")
  set_kind("shared")
  add_includedirs("src", "src/LumiCore", {public = true})
  add_files("src/LumiCore/**.cpp")

  add_packages("glfw", "glad", "glm", "stb", {public = true})
  add_packages("minizip", "assimp", "imgui", "nlohmann_json", {public = true})

  if is_plat("windows") then 
    add_defines("LUMI_CORE_EXPORTS")
    add_cxflags("/Zc:preprocessor", "/permissive-", {force = true})
    add_rules("utils.symbols.export_all", { export_classes = true})
  end

-- This is where we have our Hot-reloadable code
target("LumiGame")
  set_kind("shared")
  set_default(true)
  add_deps("LumiCore")
  add_includedirs("src/LumiGame", {public = true})
  add_files("src/LumiGame/**.cpp")

  if is_plat("windows") then 
    add_defines("LUMI_GAME_EXPORTS")
    add_cxflags("/Zc:preprocessor", "/permissive-", {force = true})
    if is_mode("debug") then
      add_ldflags("/PDBALTPATH:%_PDB%", {force = true})
    end
  end

  after_link(function (target)
    local targetfile = target:targetfile()
    local tmpfile = targetfile .. ".building"

  if is_plat("windows") then 
    os.mv(targetfile, path.join(path.directory(targetfile), "LumiGame_Compiled.dll"))
  else 
    os.mv(targetfile, path.join(path.directory(targetfile), "libLumiGame_Compiled.so"))
  end
  end)

-- Executable 
target("LumiEngine")
  set_kind("binary")
  set_default(true)
  add_deps("LumiCore")
  add_files("src/main.cpp")

  if is_plat("windows")  then
    add_cxflags("/Zc:preprocessor", "/permissive-", {force = true})
  elseif is_plat("linux") then
    add_syslinks("dl")
    add_rpathdirs("$ORIGIN")
  end

  after_build(function(target)
    os.cp("assets", target:targetdir())
  end)


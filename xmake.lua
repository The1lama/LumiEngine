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


-- flag for if we should compile for editor or game 
option("editor")
  set_default(true)
  set_showmenu(true) -- Exposes the flag in `xmake f --help`
  set_description("Enable editor mode in the project")
  add_defines("EDITOR_ENABLED")
option_end()

-- adds the flag to the global scope of xmake
add_options("editor")

local is_editor = has_config("editor")

set_defaultmode(is_editor and "debug" or "release")
add_rules("mode.debug", "mode.release", "mode.releasedbg")


-- set flags that we can use
option("log_level")
  set_default(is_editor and "INFO" or "WARN")
  set_showmenu(true) 
  set_description("Set the minimum logging level we can log. {DEBUG, INFO, WARN, CRIT, ERROR}")
  set_values("DEBUG", "INFO", "WARN", "CRIT", "ERROR") -- Restricts valid CLI inputs
option_end()

-- set the build path to be split depending on if we are building for editor or game
if not is_editor then
  set_targetdir("build/game")
else 
  set_targetdir("build/editor")
end

local level_map = {DEBUG=0, INFO=1, WARN=2, CRIT=3, ERROR=4} -- this map should be the same values as the Log level enum
local selected = get_config("log_level") or (is_editor and "INFO" or "WARN")
add_defines("MIN_LOG_LEVEL=" .. (level_map[selected] or 1))

if is_editor and is_mode("debug") then
  add_defines("DEBUG")
  -- We can add more debug flags if we want to have any.
else 
  add_defines("NDEBUG")
end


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

  if is_editor then
    after_link(function (target)
      local targetfile = target:targetfile()

      if is_plat("windows") then 
        os.mv(targetfile, path.join(path.directory(targetfile), "LumiGame_Compiled.dll"))
      else 
        os.mv(targetfile, path.join(path.directory(targetfile), "libLumiGame_Compiled.so"))
      end
    end)
  end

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
    
    -- copy over the dll files
    import("core.project.project")
    for _, pkg in pairs(project.required_packages()) do
      local installdir = pkg:installdir()
      if installdir then
        if is_plat("windows") then
          local bindir = path.join(installdir, "bin")
          if os.isdir(bindir) then
            os.cp(path.join(bindir, "*.dll"), target:targetdir())
          end
        else
          local libdir = path.join(installdir, "lib")
          if os.isdir(libdir) then
            -- Use {symlink = true} so versioned symlinks (e.g., libassimp.so.6 -> libassimp.so.6.0.5) stay intact
            os.cp(path.join(libdir, "*.so*"), target:targetdir(), {symlink = true})
          end
        end
      end
    end

    -- symlink or copy assets for filder
    local src_assets = path.join(os.projectdir(), "assets")
    local dst_assets = path.join(target:targetdir(), "assets")

    local src_imgui_conf = path.join(os.projectdir(), "imgui_default.ini")
    local dst_imgui_conf = path.join(target:targetdir(), "imgui_default.ini")

    if not os.isdir(src_assets) then
      return
    end

    if is_editor then
      -- create symlink if there is non 
      if not os.exists(dst_assets) then -- assets folder 
        os.ln(src_assets, dst_assets) 
      end
      if not os.exists(dst_imgui_conf) then -- imgui config file 
        os.ln(src_imgui_conf, dst_imgui_conf) 
      end
    else 
      -- copy over if we are building in standalone mode (editor=n)
      os.cp("assets", target:targetdir()) -- assets folder
    end
  end)


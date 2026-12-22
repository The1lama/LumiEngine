#include "EngineUtility.h"

#include "HotReload/EcsSystemLib.h"
#include "Render/Shader/ShaderResource.h"
#include "ResourceManager.h"
#include "Utility/FileUtility.h"
#include "assets/Model.h"

namespace LumiCore::Utility
{

  void CheckDirtyFlags(LumiCore::Shaders::ShaderManager* shaderManager, LumiCore::LoadExtern::EcsSystemLib& lib,
                       LumiCore::Resources::AssetManagers& resources)
  {

    // Check if we have updated the dll file, i.e. recompiled it
    auto dllLastUpdatedTime = GetFileModifiedDateTime(lib.PathToResource + lib.FileName);
    if (lib.LastUpdated != dllLastUpdatedTime)
    {
      // replace the old dll file with the new one
      LOG_DEBUG("Player System dll file has been changed, updating it...");

      if (!LumiCore::LoadExtern::ReloadLibrary(lib))
      {
        throw std::runtime_error("Could not load in new functions from systemDll");
      }
      LOG_INFO("Reloaded systemDll file successfully");
    }

    // Checks if the shader files is dirty and if they are they are flagged swell's the programs that are using the
    // shader
    for (auto* shader : shaderManager->GetAllShaders())
    {
      auto lastTime = LumiCore::Utility::GetFileModifiedDateTime(shader->PathToResource + shader->FileName);
      shader->DirtyFlagg = shader->LastUpdated != lastTime;

      // Tag the shader program with dirty
      if (shader->DirtyFlagg)
      {
        for (auto* prog : shaderManager->GetShaderProgramsWithShader(shader->PathToResource + shader->FileName))
        {
          prog->DirtyFlagg = true;
        }
      }
    }

    // Get All resources that are loaded, check if we should tag them with dirty
    for (auto* model : resources.Models.GetAllResources())
    {
      if (!model->IsValid()) continue;

      auto modelLast =
          LumiCore::Utility::GetFileModifiedDateTime(model->GetData().PathToResource + model->GetData().FileName);
      model->GetData().DirtyFlagg = model->GetData().LastUpdated != modelLast;
    }

    // Get All resources that are loaded, check if we should tag them with dirty
    for (auto* texture : resources.Textures.GetAllResources())
    {
      auto texLast =
          LumiCore::Utility::GetFileModifiedDateTime(texture->GetData().PathToResource + texture->GetData().FileName);
      texture->GetData().DirtyFlagg = texture->GetData().LastUpdated != texLast;
    }
  }
} // namespace LumiCore::Utility

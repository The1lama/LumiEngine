#pragma once

#include "Utility.h"
#include "glm/ext/vector_float3.hpp"
#include <string>
#include "glm/gtc/type_ptr.hpp"
#include "imgui.h"
#include "imgui_stdlib.h"
#include <limits.h>
#include <limits>
#include <string>
#include <vector>

namespace LumiCore::Resources
{
  class AssetManagers;
} // namespace LumiCore::Resources

namespace LumiCore
{
  class BaseComponent
  {
  protected:
    static constexpr float sliderSpeed = 0.2f;

  public:
    ~BaseComponent() = default;


    virtual void DrawInspector() = 0;
  };

  class Transform : public BaseComponent
  {
  public:
    Transform(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, std::string name = "Default Name") :
        Position(position), Rotation(rotation), Scale(scale), Name(name) {};
    Transform() = default;

    glm::vec3 Position{0};
    glm::vec3 Rotation{0};
    glm::vec3 Scale{1};
    std::string Name = "Default Name";

    void DrawInspector() override
    {
      // Display Name
      ImGui::InputText("Name", &Name);
      ImGui::Separator();

      // Draw Transform editor window
      ImGui::DragFloat3("Location", glm::value_ptr(Position), sliderSpeed, 0.0f, 0.0f);
      ImGui::DragFloat3("Rotation", glm::value_ptr(Rotation), sliderSpeed, 0.0f, 0.0f);
      ImGui::DragFloat3("Scale", glm::value_ptr(Scale), sliderSpeed, 0.0f, 0.0f);
    }
  };

  class ModelComponent : public BaseComponent
  {
  private:
    inline static std::vector<std::string> mValidModels;
    inline static std::vector<std::string> mValidTextures;

    void SetValidModelPaths()
    {
      mValidModels.clear();
      mValidModels.emplace_back(std::string{"---"});

      auto files = Utility::GetAllItemsFromDirectory("assets/", {".obj"});
      mValidModels.insert(mValidModels.end(), files.begin(), files.end());
    };

    void SetValidTexturePaths()
    {
      mValidTextures.clear();
      mValidTextures.emplace_back(std::string{"---"});

      auto files = Utility::GetAllItemsFromDirectory("assets/", {".png", ".jpg"});
      mValidTextures.insert(mValidTextures.end(), files.begin(), files.end());
    };


  public:
    ModelComponent(std::string modelPath, std::string texturePath) : ModelPath(modelPath), TexturePath(texturePath)
    {
      SetValidModelPaths();
      SetValidTexturePaths();
    };
    ModelComponent() = default;

    std::string ModelPath;
    std::string TexturePath;

    void DrawInspector() override
    {
      ImGui::Text("Mesh");

      // Mesh/ Model
      if (ImGui::BeginCombo("MeshSelector", ModelPath.c_str()))
      {
        if (mValidModels.empty()) SetValidModelPaths();

        static ImGuiTextFilter filter;
        if (ImGui::IsWindowAppearing())
        {
          ImGui::SetKeyboardFocusHere();
          filter.Clear();
        }

        ImGui::SetNextItemShortcut(ImGuiMod_Ctrl | ImGuiKey_F);
        ImGui::SetNextItemWidth(255);
        filter.Draw();

        for (int i = 0; i < mValidModels.size(); ++i)
        {
          const std::string& file = mValidModels[i];
          if (!filter.PassFilter(file.c_str())) continue;

          const bool isSelected = file == ModelPath;

          ImGui::PushID(i);
          if (ImGui::Selectable(file.c_str(), isSelected))
          {
            ModelPath = file;
          }
          ImGui::PopID();

          if (isSelected) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
      }
      //

      // Texture
      if (ImGui::BeginCombo("Texture Override", TexturePath.c_str()))
      {
        if (mValidTextures.empty()) SetValidTexturePaths();

        static ImGuiTextFilter filter;
        if (ImGui::IsWindowAppearing())
        {
          ImGui::SetKeyboardFocusHere();
          filter.Clear();
        }

        ImGui::SetNextItemShortcut(ImGuiMod_Ctrl | ImGuiKey_F);
        ImGui::SetNextItemWidth(255);
        filter.Draw();

        for (int i = 0; i < mValidTextures.size(); ++i)
        {
          const std::string& file = mValidTextures[i];
          if (!filter.PassFilter(file.c_str())) continue;

          const bool isSelected = file == TexturePath;

          ImGui::PushID(i);
          if (ImGui::Selectable(file.c_str(), isSelected))
          {
            TexturePath = file;
          }
          ImGui::PopID();

          if (isSelected) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
      }
    }
  };

  class PlayerComponent : public BaseComponent
  {
  public:
    PlayerComponent(unsigned int playerIndex) : Id(playerIndex) {};
    PlayerComponent() = default;

    unsigned int Id = -1;
    void DrawInspector() override
    {
      ImGui::Text("Player Component");
      ImGui::Text("Player index: %i", Id);
    }
  };

  struct Texture
  {
    unsigned int Id = 0;
    std::string Type = "diffuse";
    std::string Path;

    Texture() = default;
    Texture(const std::string& filePath, Resources::AssetManagers& /*unused*/)
    {
      Path = filePath;
      if (!filePath.empty()) Id = Utility::GenerateTexture(filePath);
    }
  };

} // namespace LumiCore



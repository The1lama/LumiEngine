#pragma once

#include "ECS/EcsFacade.h"
#include "Utility/JsonUtility.h"
#include "Utility/Utility.h"
#include "glm/ext/vector_float3.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "imgui.h"
#include "imgui_stdlib.h"

#include "logger/Logger.h"
#include "nlohmann/json.hpp"

#include <limits.h>
#include <nlohmann/json_fwd.hpp>
#include <string>
#include <vector>

namespace LumiCore::Resources
{
  class AssetManagers;
} // namespace LumiCore::Resources

namespace LumiCore
{
  using json = nlohmann::json;

  class BaseComponent
  {
  protected:
    static constexpr float sliderSpeed = 0.2f;

  public:
    ~BaseComponent() = default;


    virtual void DrawInspector() = 0;

    virtual void DeSerializeJson(const json& json) = 0;
    virtual const json SerializeComponent() const = 0;
  };

  class Transform : public BaseComponent
  {
  public:
    Transform(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, std::string name = "Default Name") :
        Position(position), Rotation(rotation), Scale(scale), Name(name) {};
    Transform(const json& data)
    {
      DeSerializeJson(data);
    };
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

    void DeSerializeJson(const json& data) override
    {
      Name = data["entity_name"];
      if (data.contains("position") && data["position"].is_array())
      {
        Position = ParseJsonVec3(data["position"], "entity.Position");
      }
      if (data.contains("rotation") && data["rotation"].is_array())
      {
        Rotation = ParseJsonVec3(data["rotation"], "entity.Rotation");
      }
      if (data.contains("scale") && data["scale"].is_array())
      {
        Scale = ParseJsonVec3(data["scale"], "entity.Scale");
      }
    };

    const json SerializeComponent() const override
    {
      return json{
          {"entity_name", Name},
          {"position", {Position.x, Position.y, Position.z}},
          {"rotation", {Rotation.x, Rotation.y, Rotation.z}},
          {"scale", {Scale.x, Scale.y, Scale.z}},
      };
    }
  };
  LUMI_REGISTER_COMPONENT(Transform);

  class ModelComponent : public BaseComponent
  {
  private:
    inline static std::vector<std::string> mValidModels;
    inline static std::vector<std::string> mValidTextures;

    // This is used for the draw inspector to get all valid models
    void SetValidModelPaths()
    {
      mValidModels.clear();
      mValidModels.emplace_back(std::string{"---"});

      auto files = Utility::GetAllItemsFromDirectory("assets/", {".obj"});
      mValidModels.insert(mValidModels.end(), files.begin(), files.end());
    };

    // This is used for the draw inspector to get all valid textures
    void SetValidTexturePaths()
    {
      mValidTextures.clear();
      mValidTextures.emplace_back(std::string{"---"});

      auto files = Utility::GetAllItemsFromDirectory("assets/", {".png", ".jpg"});
      mValidTextures.insert(mValidTextures.end(), files.begin(), files.end());
    };


  public:
    ModelComponent(std::string modelPath, std::string texturePath) : ModelPath(modelPath), TexturePath(texturePath) {};
    ModelComponent() = default;
    ModelComponent(const json& data)
    {
      DeSerializeJson(data);
    };

    std::string ModelPath;
    std::string TexturePath;

    bool HasValidTexturePath() const
    {
      return !TexturePath.empty() && !(TexturePath == "---");
    };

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

    void DeSerializeJson(const json& data) override
    {
      std::string overrideTexture = "---";
      if (data.contains("texture_path") && !data["texture_path"].is_null())
        overrideTexture = data["texture_path"].get<std::string>();

      ModelPath = data.value("model_path", "");
      TexturePath = overrideTexture;
    }

    const json SerializeComponent() const override
    {
      return json{
          {"model_path", ModelPath},
          {"texture_path", HasValidTexturePath() ? json(TexturePath) : json(nullptr)},
      };
    }
  }; // namespace LumiCore
  LUMI_REGISTER_COMPONENT(ModelComponent);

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

    void DeSerializeJson(const json& data) override {}

    const json SerializeComponent() const override
    {
      return json{nullptr};
    }
  };
  LUMI_REGISTER_COMPONENT(PlayerComponent);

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

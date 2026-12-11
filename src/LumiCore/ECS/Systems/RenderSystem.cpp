#include "RenderSystem.h"

#include "../../ComponentTypes.h"
#include "../../Render/Shader/ShaderResource.h"
#include "../../ResourceManager.h"
#include "../../assets/Model.h"
#include "../../assets/Texture.h"
#include "../EcsFacade.h"

#include <glm/ext/matrix_transform.hpp>
#include <glm/trigonometric.hpp>


namespace LumiCore::ECS::Systems
{

  constexpr glm::vec3 forward(1.0f, 0.0f, 0.0f);
  constexpr glm::vec3 up(0.0f, 1.0f, 0.0f);
  constexpr glm::vec3 right(0.0f, 0.0f, 1.0f);

  void RenderSystem::Render(LumiCore::Shaders::ShaderManager& shaderManager, Resources::AssetManagers& resources)
  {
    using namespace Assets;

    auto* facade = ECSFacade::GetInstance();

    for (auto const& entity : Entities)
    {
      auto& modelComponent = facade->GetComponent<ModelComponent>(entity);
      auto& transformComponent = facade->GetComponent<Transform>(entity);

      Texture texture;
      if (!modelComponent.TexturePath.empty() && !(modelComponent.TexturePath == "---"))
      {
        // Do override the model texture somehow
        texture = resources.Textures.Get(modelComponent.TexturePath, resources);
      }

      glActiveTexture(GL_TEXTURE0);

      glm::mat4 modelMatrix = glm::mat4(1.0f);

      modelMatrix = glm::translate(modelMatrix, transformComponent.Position);
      modelMatrix = glm::rotate(modelMatrix, glm::radians(transformComponent.Rotation.x), up);
      modelMatrix = glm::rotate(modelMatrix, glm::radians(transformComponent.Rotation.y), right);
      modelMatrix = glm::rotate(modelMatrix, glm::radians(transformComponent.Rotation.z), forward);

      modelMatrix = glm::scale(modelMatrix, transformComponent.Scale);

      glm::mat3 normalMatrix = glm::mat3(glm::transpose(glm::inverse(glm::mat3(modelMatrix))));
      shaderManager.SetMat3Uniform("u_NormalMatrix", normalMatrix);
      shaderManager.SetMat4Uniform("u_Model", modelMatrix);

      // Get model from resource manager
      auto& model = resources.Models.Get(modelComponent.ModelPath, resources);

      model.Draw(shaderManager, texture, resources);
    }
  }


} // namespace LumiCore::ECS::Systems

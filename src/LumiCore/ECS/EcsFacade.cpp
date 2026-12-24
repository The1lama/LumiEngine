#include "EcsFacade.h"

#include "../ComponentTypes.h"
#include "ECSTypes.h"
#include "HotReload/HotReloadTypes.h"
#include "Utility/Classes/Singleton.h"
#include "nlohmann/json.hpp"
#include <memory>


namespace LumiCore::ECS
{
  ECSFacade::ECSFacade()
  {
    m_entityManager = std::make_unique<EntityManager>();
    m_componentManager = std::make_unique<ComponentManager>();
    m_systemsManager = std::make_unique<SystemsManager>();
  };

  ECSFacade::~ECSFacade() = default;

  void ECSFacade::Shutdown()
  {
    m_systemsManager.reset();
    m_componentManager.reset();
    m_entityManager.reset();
    GetAutoRegisterSystemSignatures().clear();
  }

  std::vector<AutoRegisterFn>& ECSFacade::GetAutoRegisterSystemSignatures()
  {
    static std::vector<AutoRegisterFn> map;
    return map;
  }


#pragma region Entity

  void ECSFacade::Initialize()
  {
    // Auto register all systems signatures
    for (const auto& sysSig : GetAutoRegisterSystemSignatures())
    {
      sysSig(*this);
    }
  }

  Entity ECSFacade::CreateEntity()
  {
    return m_entityManager->CreateEntity();
  }

  void ECSFacade::DestroyEntity(Entity entity)
  {
    m_entityManager->DestroyEntity(entity);
    m_componentManager->EntityDestoryed(entity);
    m_systemsManager->EntityDestoryed(entity);
  }
  const std::vector<Entity>& ECSFacade::GetAliveEntities() const
  {
    return m_entityManager->GetAliveEntities();
  }

  bool ECSFacade::IsValidEntity(Entity entity) const
  {
    return m_entityManager->IsValidEntity(entity);
  }

  void ECSFacade::AddComponent(Entity entity, std::string componentStringName)
  {
    auto type = m_componentManager->AddComponent(entity, componentStringName);

    auto signature = m_entityManager->GetSignature(entity);
    signature.set(type, true);

    m_entityManager->SetSignature(entity, signature);
    m_systemsManager->EntitySignatureChanged(entity, signature);
  }

  std::vector<std::string> ECSFacade::GetAllComponentByString() const
  {
    return m_componentManager->GetAllComponentNames();
  }

  bool ECSFacade::EntityHasComponent(Entity entity, const std::string& componentName)
  {
    assert(m_componentManager->HasComponentType(componentName) && "Component not registerd with component manager");
    return m_entityManager->GetSignature(entity).test(m_componentManager->GetComponentType(componentName));
  }

  void ECSFacade::DisplayEntityComponents(const Entity entity)
  {
    // This for loop we need to change out for a look up
    // that only loops through all components the entity owns
    Signature signature = m_entityManager->GetSignature(entity);
    for (const auto& [name, component] : m_componentManager->GetAllEntitiesComponents(entity, signature))
    {
      component->GetBaseComponent(entity)->DrawInspector();
    }
  }

  nlohmann::json ECSFacade::SerializeEntity(Entity entity)
  {
    nlohmann::json data;
    // This for loop we need to change out for a look up
    // that only loops through all components the entity owns
    Signature signature = m_entityManager->GetSignature(entity);
    for (const auto& [name, component] : m_componentManager->GetAllEntitiesComponents(entity, signature))
    {
      data[name] = component->GetBaseComponent(entity)->Serialize();
    }
    return data;
  }

  bool ECSFacade::DeserializeEntity(Entity entity, const nlohmann::json& data)
  {
    bool hasAddedComponent{false};
    for (const auto& [name, component] : data.items())
    {
      auto type = m_componentManager->DeserializeComponent(entity, name, component);
      auto signature = m_entityManager->GetSignature(entity);
      signature.set(type, true);

      m_entityManager->SetSignature(entity, signature);
      m_systemsManager->EntitySignatureChanged(entity, signature);

      hasAddedComponent = true;
    }
    return hasAddedComponent;
  }


#pragma endregion // entity


} // namespace LumiCore::ECS

template class LumiCore::Utility::Class::Singleton<LumiCore::ECS::ECSFacade>;



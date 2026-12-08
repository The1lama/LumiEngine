#include "EcsFacade.h"

#include <memory>


namespace LumiCore::ECS
{
  ECSFacade::ECSFacade()
  {
    Initialize();
  };

  ECSFacade::~ECSFacade() = default;

  void ECSFacade::Shutdown()
  {
    m_systemsManager.reset();
    m_componentManager.reset();
    m_entityManager.reset();
  }

#pragma region Entity

  void ECSFacade::Initialize()
  {
    m_entityManager = std::make_unique<EntityManager>();
    m_componentManager = std::make_unique<ComponentManager>();
    m_systemsManager = std::make_unique<SystemsManager>();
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


#pragma endregion // entity


} // namespace LumiCore::ECS

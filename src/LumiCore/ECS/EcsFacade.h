#pragma once

#include "../Utility/Classes/Singleton.h"
#include "Components.h"
#include "ECSTypes.h"
#include "Entity.h"
#include "System.h"

#include "nlohmann/json_fwd.hpp"

#include <memory>
#include <vector>

namespace LumiCore::ECS
{
  class EntityManager;
  // class ComponentManager;
  class SystemsManager;

  class ECSFacade : public Utility::Class::Singleton<ECSFacade>
  {
  private:
    std::unique_ptr<EntityManager> m_entityManager;
    std::unique_ptr<ComponentManager> m_componentManager;
    std::unique_ptr<SystemsManager> m_systemsManager;


    using AutoRegisterFn = std::function<void(ECSFacade&)>;

    static std::vector<AutoRegisterFn>& GetAutoRegisterSystemSignatures()
    {
      static std::vector<AutoRegisterFn> map;
      return map;
    }


  public:
    ECSFacade();
    ~ECSFacade();

    template <typename T, typename... ComponentTypes>
    bool AutoRegisterSystemSignature();

    /**
     * This function is run on construction of the class
     * Run only this function if we have manually run the
     * Shutdown Function and want to create new ECS Managers.
     */
    void Initialize();

    /**
     * Removes the ECS Managers and they become nullptr
     */
    void Shutdown();

    // Entity
    Entity CreateEntity();

    void DestroyEntity(Entity entity);

    const std::vector<Entity>& GetAliveEntities() const;

    /**
     * Checks if the entity is alive
     *
     * @ return bool: If the entity is alive
     */
    bool IsValidEntity(Entity entity) const;

    // Component
    template <typename T>
    bool RegisterComponent();

    template <typename T>
    void AddComponent(Entity entity, T component);

    void AddComponent(Entity entity, std::string componentStringName);

    template <typename T>
    inline ComponentType GetComponentType();

    std::vector<std::string> GetAllComponentByString() const;

    template <typename T>
    void RemoveComponent(Entity entity);

    template <typename T>
    T& GetComponent(Entity entity);

    template <typename T>
    bool EntityHasComponent(Entity entity);

    bool EntityHasComponent(Entity entity, const std::string& componentName);

    void DisplayEntityComponents(const Entity entity);

    nlohmann::json SerializeEntity(Entity entity);

    bool DeserializeEntity(Entity entity, const nlohmann::json& data);


    // Systems
    template <typename T>
    bool RegisterSystem();

    template <typename T>
    std::shared_ptr<T> GetSystem();

    template <typename T>
    void SetSystemSignature(Signature signature);
  };

  template <typename T, typename... ComponentTypes>
  inline bool ECSFacade::AutoRegisterSystemSignature()
  {
    GetAutoRegisterSystemSignatures().emplace_back(
        [](ECSFacade& ecs)
        {
          Signature signature;
          (signature.set(ecs.GetComponentType<ComponentTypes>()), ...);
          ecs.SetSystemSignature<T>(signature);
        });
    return true;
  }

  template <typename T>
  inline std::shared_ptr<T> ECSFacade::GetSystem()
  {
    return m_systemsManager->GetSystem<T>();
  }

  //// FUNCTIONS ////

  template <typename T>
  inline bool ECSFacade::EntityHasComponent(Entity entity)
  {
    return m_entityManager->GetSignature(entity).test(GetComponentType<T>());
  }

#pragma region Component

  template <typename T>
  inline bool LumiCore::ECS::ECSFacade::RegisterComponent()
  {
    m_componentManager->RegisterComponent<T>();
    return true;
  }

  template <typename T>
  inline void ECSFacade::AddComponent(Entity entity, T component)
  {
    m_componentManager->AddComponent(entity, component);

    auto signature = m_entityManager->GetSignature(entity);
    signature.set(m_componentManager->GetComponentType<T>(), true);

    m_entityManager->SetSignature(entity, signature);
    m_systemsManager->EntitySignatureChanged(entity, signature);
  }

  template <typename T>
  inline T& ECSFacade::GetComponent(Entity entity)
  {
    return m_componentManager->GetComponent<T>(entity);
  }

  template <typename T>
  inline ComponentType ECSFacade::GetComponentType()
  {
    return m_componentManager->GetComponentType<T>();
  }

  template <typename T>
  inline void ECSFacade::RemoveComponent(Entity entity)
  {
    m_componentManager->RemoveComponent<T>(entity);
    auto signature = m_entityManager->GetSignature(entity);
    signature.set(m_componentManager->GetComponentType<T>(), false);

    m_entityManager->SetSignature(entity, signature);
    m_systemsManager->EntitySignatureChanged(entity, signature);
  }


#pragma endregion // Component

#pragma region System

  template <typename T>
  inline bool ECSFacade::RegisterSystem()
  {
    return m_systemsManager->RegisterSystem<T>();
  }

  template <typename T>
  inline void ECSFacade::SetSystemSignature(Signature signature)
  {
    m_systemsManager->SetSignature<T>(signature);

    for (auto entity : m_entityManager->GetAliveEntities())
    {
      m_systemsManager->EntitySignatureChanged(entity, m_entityManager->GetSignature(entity));
    }
  }

#pragma endregion // System

} // namespace LumiCore::ECS

#define LUMI_CONCAT_IMPL(a, b) a##b
#define LUMI_CONCAT(a, b) LUMI_CONCAT_IMPL(a, b)

#define LUMI_REGISTER_COMPONENT(ComponentType)                                                                         \
  inline static bool LUMI_CONCAT(_auto_reg_sig_##ComponentType_, __LINE__) =                                           \
      LumiCore::ECS::ECSFacade::GetInstance() -> RegisterComponent<ComponentType>()

#define LUMI_REGISTER_SYSTEM(SystemType)                                                                               \
  inline static bool LUMI_CONCAT(_auto_reg_system##SystemType_, __LINE__) =                                            \
      LumiCore::ECS::ECSFacade::GetInstance() -> RegisterSystem<SystemType>()

#define LUMI_REGISTER_SYSTEM_SIGNATURE(SystemType, ...)                                                                \
  inline static bool LUMI_CONCAT(_auto_reg_sig_##SystemType_, __LINE__) =                                              \
      LumiCore::ECS::ECSFacade::GetInstance() -> AutoRegisterSystemSignature<SystemType, __VA_ARGS__>()


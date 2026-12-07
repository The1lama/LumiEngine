#pragma once

#include "../ComponentTypes.h"
#include "ECSTypes.h"

#include "../logger/Logger.h"
#include <array>
#include <cstddef>
#include <functional>
#include <memory>
#include <unordered_map>

namespace LumiCore::ECS
{

  class IComponentArray
  {
  public:
    virtual ~IComponentArray() = default;
    virtual void EntityDestroyed(Entity entity) = 0;
  };

  template <typename T>
  class ComponentArray : public IComponentArray
  {
  private:
    // This is a array of the Component type (Transform, Gravity, ...)
    // that holds all entities that are using this component in
    std::array<T, MaxEntities> m_componentArray;

    // the unordered maps can be changed out to arrays as they are giving a performace penalty as the map
    // elements are not in order.
    std::unordered_map<Entity, size_t> m_entityToIndexMap;
    std::unordered_map<size_t, Entity> m_indexToEntityMap;

    // The amount of entities that are in the component array
    size_t m_size{0};

    // Helper function to check if an entity is using his component
    bool EntityExistInEntityToIndexMap(const Entity entity);

  public:
    /**
     * Adds the entity to the component
     */
    void InsertData(Entity entity, T component);

    /**
     * Removes the entity from the component.
     * It will move the last avalible entity to the last position to the newly
     * freed position, so that the component still has a tightly packed array
     */
    void RemoveData(Entity entity);

    /**
     * basically an overload function for RemoveData()
     */
    void EntityDestroyed(Entity entity) override;

    /**
     * returns the data that the entity is owning.
     */
    T& GetData(Entity entity);
  };

  template <typename T>
  inline void ComponentArray<T>::InsertData(Entity entity, T component)
  {
    // assert(!EntityExistInEntityToIndexMap(entity));
    assert(m_size < MaxEntities);

    size_t newIndex = m_size;
    m_entityToIndexMap[entity] = newIndex;
    m_indexToEntityMap[newIndex] = entity;
    m_componentArray[newIndex] = component;
    ++m_size;
  }

  template <typename T>
  inline void ComponentArray<T>::RemoveData(Entity entity)
  {
    // When we remove an component from a entety, we copy over the last element in the component array so that
    // We still have a thightly packed array of components.
    size_t indexOfRemovedEntity = m_entityToIndexMap[entity];
    size_t indexOfLastElement = m_size - 1;
    m_componentArray[indexOfRemovedEntity] = m_componentArray[indexOfLastElement];

    // We then update the map values so that the copied values are correct with the map indexes
    Entity entityOfLastElement = m_indexToEntityMap[indexOfLastElement];
    m_entityToIndexMap[entityOfLastElement] = indexOfRemovedEntity;
    m_indexToEntityMap[indexOfRemovedEntity] = entityOfLastElement;

    // we can then remove the entity from the unorderdmap
    m_entityToIndexMap.erase(entity);
    m_indexToEntityMap.erase(indexOfLastElement);

    --m_size;
  }

  template <typename T>
  inline void ComponentArray<T>::EntityDestroyed(Entity entity) /* override */
  {
    if (EntityExistInEntityToIndexMap(entity))
    {
      RemoveData(entity);
    }
  }

  template <typename T>
  inline T& ComponentArray<T>::GetData(Entity entity)
  {
    assert(EntityExistInEntityToIndexMap(entity) && "Entity does not exits in entity to index map");
    return m_componentArray[m_entityToIndexMap.at(entity)];
  }

  template <typename T>
  inline bool ComponentArray<T>::EntityExistInEntityToIndexMap(const Entity entity)
  {
    return m_entityToIndexMap.contains(entity);
  }

  ////////////////////////

  class ComponentManager
  {
  private:
    std::unordered_map<std::string, ComponentType> m_componentTypes;
    std::unordered_map<std::string, std::shared_ptr<IComponentArray>> m_componentArrays;

    // Map a component type name to a function that adds a default T{} and return its component type.
    // We input the ComponentManager reference because if we where to move the component manager, all the functions
    // would then be left dangling. This way the functions will move with the component manager.
    std::unordered_map<std::string, std::function<ComponentType(ComponentManager&, Entity)>> m_componentToTypeMap;
    //
    // Helper for removing unnecessary prefixes from component type
    static std::string CleanTypeName(const char* rawName);

    // this starts at 0
    ComponentType m_nextComponentType{0};

    // Helper function for getting the component array
    template <typename T>
    std::shared_ptr<ComponentArray<T>> GetComponentArray();

  public:
    /**
     * Register new component, this is a must if we are creating a new compoent that we want to use.
     * This will add the component type to an unordered_map where the type name is the key.
     */
    template <typename T>
    void RegisterComponent();

    /**
     * Adds a component to the entity
     */
    template <typename T>
    void AddComponent(Entity entity, T component);

    ComponentType AddComponent(Entity entity, const std::string& componentByString);

    /**
     * Removes the component from the entity, usefull if we want to remove reset a
     * entity with other components
     */
    template <typename T>
    void RemoveComponent(Entity entity);

    /**
     * Get the requested component from the entity
     */
    template <typename T>
    T& GetComponent(Entity entity);

    bool HasComponentType(const std::string& componentName) const;

    ComponentType GetComponentType(const std::string& componentName) const;

    std::vector<std::string> GetAllComponentNames() const;

    /**
     * return the components type
     */
    template <typename T>
    ComponentType GetComponentType();

    /**
     * Will loopthrough all components that are avalible and remove the entity from them
     */
    void EntityDestoryed(Entity entity);
  };

  //////////
  //////////
  //////////

  template <typename T>
  inline std::shared_ptr<ComponentArray<T>> ComponentManager::GetComponentArray()
  {
    const std::string readableName = CleanTypeName(typeid(T).name());
    auto it = m_componentArrays.find(readableName);
    assert(it != m_componentArrays.end() && "Component type not registered.");
    assert(it->second != nullptr && "ComponentArray pointer is null.");
    return std::static_pointer_cast<ComponentArray<T>>(m_componentArrays[readableName]);
  }

  template <typename T>
  inline void ComponentManager::RegisterComponent()
  {
    const std::string readableName = CleanTypeName(typeid(T).name());

    // This will only add insert new components. I.e. if the component already exist
    // then it will ignore this add.
    const bool componentTypeSuccess = m_componentTypes.insert({readableName, m_nextComponentType}).second;
    const bool componentArraySuccsess =
        m_componentArrays.insert({readableName, std::make_shared<ComponentArray<T>>()}).second;

    // Only increment to next component type if we successfully added in a new component type
    if (componentTypeSuccess && componentArraySuccsess)
    {
      const ComponentType assignedType = m_nextComponentType;
      ++m_nextComponentType;

      m_componentToTypeMap[readableName] = [assignedType](ComponentManager& manager, Entity entity) -> ComponentType
      {
        manager.AddComponent(entity, T{});
        return assignedType;
      };
    }

    LOG_DEBUG("Add component: {} and was successfull {}", readableName, componentArraySuccsess && componentTypeSuccess);
  }

  template <typename T>
  inline void ComponentManager::AddComponent(Entity entity, T component)
  {
    // Tries to register the component we want to add. This is so we don't need to
    // explicitly register a component when we initialize the ecs facade.
    RegisterComponent<T>();
    // Then we add the entity to the component
    GetComponentArray<T>()->InsertData(entity, component);
  }

  template <typename T>
  inline T& ComponentManager::GetComponent(Entity entity)
  {
    return GetComponentArray<T>()->GetData(entity);
  }

  template <typename T>
  inline ComponentType ComponentManager::GetComponentType()
  {
    const std::string readableName = CleanTypeName(typeid(T).name());

    auto it = m_componentTypes.find(readableName);
    assert(it != m_componentTypes.end() && "Component not registered before use.");

    return it->second;
  }

  template <typename T>
  inline void ComponentManager::RemoveComponent(Entity entity)
  {
    GetComponentArray<T>()->RemoveData(entity);
  }

} // namespace LumiCore::ECS

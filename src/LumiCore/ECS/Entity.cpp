#include "Entity.h"
#include <cassert>

#include "../Utility/Utility.h"
#include "../logger/Logger.h"


namespace LumiCore::ECS
{

  EntityManager::EntityManager()
  {
    // Preallocate the memory addres
    for (Entity i = MaxEntities; i > 0; --i)
    {
      m_freeEntities.push(i);
    }
  }
  EntityManager::~EntityManager()
  {
    // destroy all the entities
    auto entities = m_aliveEntities;
    for (auto entity : entities)
    {
      DestroyEntity(entity);
    }
  }

  Entity ECS::EntityManager::CreateEntity()
  {
    assert(!m_freeEntities.empty() && m_livingEntityCount < MaxEntities);

    Entity entity = m_freeEntities.top();
    m_freeEntities.pop();
    ++m_livingEntityCount;
    m_aliveEntities.emplace_back(entity);
    return entity;
  }

  void EntityManager::DestroyEntity(Entity entity)
  {
    LOG_DEBUG("Destroying Entity {}", entity);

    // we reset the bit(make it become false) and push the entity id to avalible entites
    // that we can use for a new entity
    m_signatures[entity].reset();
    m_freeEntities.push(entity);
    std::erase(m_aliveEntities, entity);
    --m_livingEntityCount;
  }

  void EntityManager::SetSignature(Entity entity, Signature signature)
  {
    assert(entity < MaxEntities && "entity ID out of range");

    m_signatures[entity] = signature;
  }

  Signature EntityManager::GetSignature(Entity entity)
  {
    assert(entity < MaxEntities && "entity ID out of range");

    return m_signatures[entity];
  }

  const std::vector<Entity>& EntityManager::GetAliveEntities() const
  {
    return m_aliveEntities;
  }

  bool EntityManager::IsValidEntity(Entity entity) const
  {
    return Utility::ContainsInVector(m_aliveEntities, entity);
  }

} // namespace LumiCore::ECS

#include "Components.h"

#include <cassert>


namespace LumiCore::ECS
{

  std::string ComponentManager::CleanTypeName(const char* rawName)
  {
    std::string name(rawName);
    // remove struct/ class prefixes
    if (auto spacePos = name.find_last_of(' '); spacePos != std::string::npos)
    {
      name = name.substr(spacePos + 1);
    }
    // remove namespaces from name
    if (auto spacePos = name.find_last_of("::"); spacePos != std::string::npos)
    {
      name = name.substr(spacePos + 1);
    }
    return name;
  }

  ComponentType ComponentManager::AddComponent(Entity entity, const std::string& componentByString)
  {
    auto it = m_componentToTypeMap.find(componentByString);
    assert(it != m_componentToTypeMap.end() && "Component string not registered with system");
    return it->second(*this, entity);
  }

  bool ComponentManager::HasComponentType(const std::string& componentName) const
  {
    return m_componentTypes.contains(componentName);
  }

  ComponentType ComponentManager::GetComponentType(const std::string& componentName) const
  {
    auto it = m_componentTypes.find(componentName);
    assert(it != m_componentTypes.end() && "Component name not registered");
    return it->second;
  }

  std::vector<std::string> ComponentManager::GetAllComponentNames() const
  {
    std::vector<std::string> names;
    for (const auto& [key, value] : m_componentToTypeMap)
    {
      names.emplace_back(key);
    }
    return names;
  }

  void ComponentManager::EntityDestoryed(Entity entity)
  {
    for (auto const& pair : m_componentArrays)
    {
      auto const& component = pair.second;
      component->EntityDestroyed(entity);
    }
  }

} // namespace LumiCore::ECS

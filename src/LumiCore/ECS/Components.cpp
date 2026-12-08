#include "Components.h"

#include "../ComponentTypes.h"
#include <cassert>
#include <regex>


namespace LumiCore::ECS
{

  std::string ComponentManager::CleanTypeName(const char* rawName)
  {
    std::string name(rawName);
    // remove struct/ class prefixes from MSVC

#ifdef _MSC_VER
    if (auto spacePos = name.find_last_of(' '); spacePos != std::string::npos)
    {
      name = name.substr(spacePos + 1);
    }
    // remove namespaces from name
    if (auto spacePos = name.find_last_of("::"); spacePos != std::string::npos)
    {
      name = name.substr(spacePos + 1);
    }
#else
    // Clean up code for clang/gcc
    if (!name.empty() && name.front() == 'N' && name.back() == 'E')
    {
      name = name.substr(1, name.size() - 2);
    }
    std::regex numPrefixReg("[0-9]+");
    std::sregex_token_iterator iter(name.begin(), name.end(), numPrefixReg, -1);
    std::sregex_token_iterator end;

    std::string cleanName;
    for (; iter != end; ++iter)
    {
      if (iter->length() > 0)
      {
        cleanName = iter->str();
      }
    }
#endif

    return cleanName.empty() ? name : cleanName;
  }

  std::unordered_map<std::string, std::shared_ptr<IComponentArray>>
  ComponentManager::GetAllEntitiesComponents(const Entity entity, const Signature signature)
  {
    std::unordered_map<std::string, std::shared_ptr<IComponentArray>> components;

    for (const auto& item : m_componentTypes)
    {
      if (signature.test(item.second)) components.insert({item.first, m_componentArrays[item.first]});
    }

    return components;
  }

  ComponentType ComponentManager::DeserializeComponent(Entity entity, const std::string& name,
                                                       const nlohmann::json& component)
  {
    if (m_componentToTypeMap.contains(name))
    {
      return m_componentToTypeMap.at(name).AddFromJson(*this, entity, component);
    }
    return 0;
  }

  ComponentType ComponentManager::AddComponent(Entity entity, const std::string& componentByString)
  {
    auto it = m_componentToTypeMap.find(componentByString);
    assert(it != m_componentToTypeMap.end() && "Component string not registered with system");
    return it->second.AddDefault(*this, entity);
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

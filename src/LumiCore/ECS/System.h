#pragma once

#include "../Utility/StringUtility.h"
#include "ECSTypes.h"

#include <cassert>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>

namespace LumiCore::ECS
{
  class BaseSystem
  {
  public:
    std::set<Entity> Entities;
  };

  class SystemsManager
  {
  private:
    std::unordered_map<std::string, Signature> m_signatures;
    std::unordered_map<std::string, std::shared_ptr<BaseSystem>> m_systems;

  public:
    ~SystemsManager();

    template <typename T>
    bool RegisterSystem();

    template <typename T>
    std::shared_ptr<T> GetSystem();

    template <typename T>
    void SetSignature(Signature signature);

    void EntityDestoryed(Entity entity);

    void EntitySignatureChanged(Entity entity, Signature entitySignature);
  };

  template <typename T>
  inline std::shared_ptr<T> SystemsManager::GetSystem()
  {
    std::string cleanName = Utility::CleanTypeName(typeid(T).name());
    auto it = m_systems.find(cleanName);
    assert(it != m_systems.end() && "System is not implemented");
    return std::static_pointer_cast<T>(it->second);
  }

  template <typename T>
  inline bool SystemsManager::RegisterSystem()
  {
    m_systems.emplace(Utility::CleanTypeName(typeid(T).name()), std::make_shared<T>());
    return true;
  }

  template <typename T>
  inline void SystemsManager::SetSignature(Signature signature)
  {
    m_signatures[Utility::CleanTypeName(typeid(T).name())] = signature;
  }


} // namespace LumiCore::ECS

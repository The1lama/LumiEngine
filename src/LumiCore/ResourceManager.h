#pragma once

#include "LumiCore.fwd.h"

#include "assets/Model.h"
#include "assets/Texture.h"
#include "logger/Logger.h"

#include <format>
#include <string>
#include <unordered_map>

namespace LumiCore::Resources
{

  template <typename Resource>
  class ResourceManager
  {
  protected:
    std::unordered_map<std::string, Resource> m_resources;

    /**
     * Create new resource
     *
     * @ const std::string& resourcePath: The path to the resource we want to create
     */
    Resource CreateResource(const std::string& resourcePath);

  public:
    std::vector<Resource*> GetAllResources();


    /**
     * Get a resource from the resource manager
     *
     * @ const std::string& resourcePath: the path to the resource we want to use
     *
     * @ return: a reference of the resource
     */
    Resource& Get(std::string& resourcePath, AssetManagers& resources);

    /**
     * The resource will be moved to the resource manager. This will put the resource in a moved from state.
     * As we are moving the reference to the unsorted map
     *
     * @ std::string& resourcePath: The path name to the rescource, it it the key for accessing the resource later
     * @ Rescoure& ref: The type of resource we want to move to the unsorted map resource
     *
     * @ return bool: if it successfully moved the resource to the map
     */
    bool Create(std::string& resourcePath, Resource& ref);
    bool Create(std::string& resource, std::string& directory, Resource& ref);

    bool Contains(std::string& resourcePath) const;
  };

  template <typename Resource>
  inline bool ResourceManager<Resource>::Contains(std::string& resourcePath) const
  {
    return m_resources.contains(resourcePath);
  }

  template <typename Resource>
  inline bool ResourceManager<Resource>::Create(std::string& resourcePath, Resource& ref)
  {
    if (Contains(resourcePath)) return false;
    LOG_DEBUG("Make new Resouce: {}", resourcePath);
    m_resources.emplace(resourcePath, std::move(ref));
    return true;
  }
  template <typename Resource>
  inline bool ResourceManager<Resource>::Create(std::string& resource, std::string& directory, Resource& ref)
  {
    if (Contains(directory + resource)) return false;
    LOG_DEBUG("Moing Resouce to resource manager: {}", resource);
    m_resources.emplace(directory + resource, std::move(ref));
    return true;
  }

  template <typename Resource>
  inline std::vector<Resource*> ResourceManager<Resource>::GetAllResources()
  {
    std::vector<Resource*> vector;

    for (auto& [key, resource] : m_resources)
    {
      vector.emplace_back(&resource);
    }


    return vector;
  }
  template <typename Resource>
  inline Resource& ResourceManager<Resource>::Get(std::string& resourcePath, Resources::AssetManagers& resources)
  {
    if (!Contains(resourcePath))
    {
      // Generate new resource
      m_resources.emplace(resourcePath, Resource(resourcePath, resources));
    }

    return m_resources.at(resourcePath);
  }

  struct AssetManagers
  {
    Resources::ResourceManager<Assets::Texture> Textures;
    Resources::ResourceManager<Assets::Model> Models;
  };

} // namespace LumiCore::Resources

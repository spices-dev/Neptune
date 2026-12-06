/**
* @file DispatchTable.h.
* @brief The DispatchTable Class Definitions.
* @author Spices.
*/

#pragma once
#include "Core.h"

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

namespace Neptune::Vulkan {
    
#define DISPATCH(name)                                                                       \
    if (strcmp(pName, #name) == 0)                                                           \
    {                                                                                        \
        return reinterpret_cast<PFN_vkVoidFunction>(name);                                   \
    }
    
    /**
    * @brief DispatchTable
    */
    class DispatchTable
    {
    public:
        
        /**
        * @brief Constructor Function.
        */
        DispatchTable() = default;
        
        /**
        * @brief Destructor Function.
        */
        virtual ~DispatchTable() = default;
        
        NONE_COPY(DispatchTable)
        
        /**
        * @brief Hook of vk_icdGetInstanceProcAddr.
        * 
        * @param[in] instance VkInstance.
        * @param[in] pName Functor Name.
        * 
        * @return Returns PFN_vkVoidFunction.
        */
        static PFN_vkVoidFunction vk_icdGetInstanceProcAddr(VkInstance instance, const char* pName);
        
        /**
        * @brief Hook of vk_icdGetPhysicalDeviceProcAddr.
        * 
        * @param[in] instance VkInstance.
        * @param[in] pName Functor Name.
        * 
        * @return Returns PFN_vkVoidFunction.
        */
        static PFN_vkVoidFunction vk_icdGetPhysicalDeviceProcAddr(VkInstance instance, const char* pName);
        
        /**
        * @brief Hook of vk_icdNegotiateLoaderICDInterfaceVersion.
        * 
        * @param[out] supported Supported Version.
        * 
        * @return Returns VkResult.
        */
        static VkResult vk_icdNegotiateLoaderICDInterfaceVersion(uint32_t* supported);
        
    protected:
        
        
    };
    
    inline PFN_vkVoidFunction DispatchTable::vk_icdGetInstanceProcAddr(VkInstance instance, const char* pName)
    {
        DISPATCH(vk_icdNegotiateLoaderICDInterfaceVersion)
        
        DISPATCH(vk_icdGetPhysicalDeviceProcAddr)
        DISPATCH(vk_icdEnumerateAdapterPhysicalDevices)
        DISPATCH(vkCreateInstance)
        DISPATCH(vkEnumerateInstanceExtensionProperties)
        DISPATCH(vkEnumerateInstanceVersion)
        
        DISPATCH(vkDestroyInstance)
        DISPATCH(vkEnumeratePhysicalDevices)
        DISPATCH(vkGetPhysicalDeviceProperties)
        DISPATCH(vkGetPhysicalDeviceProperties2)
        DISPATCH(vkGetPhysicalDeviceFeatures)
        DISPATCH(vkGetPhysicalDeviceFeatures2)
        DISPATCH(vkGetPhysicalDeviceFormatProperties)
        DISPATCH(vkGetPhysicalDeviceFormatProperties2)
        DISPATCH(vkGetPhysicalDeviceMemoryProperties)
        DISPATCH(vkGetPhysicalDeviceMemoryProperties2)
        DISPATCH(vkGetPhysicalDeviceQueueFamilyProperties)
        DISPATCH(vkGetPhysicalDeviceQueueFamilyProperties2)
        DISPATCH(vkEnumerateDeviceExtensionProperties)
        DISPATCH(vkEnumerateDeviceLayerProperties)
        DISPATCH(vkGetPhysicalDeviceImageFormatProperties)
        DISPATCH(vkGetPhysicalDeviceImageFormatProperties2)
        DISPATCH(vkGetPhysicalDeviceSparseImageFormatProperties)
        DISPATCH(vkGetPhysicalDeviceSparseImageFormatProperties2)
        DISPATCH(vkCreateDevice)
        DISPATCH(vkGetDeviceProcAddr)
        
        if (!instance) return nullptr;
        
        return vk_icdGetPhysicalDeviceProcAddr(nullptr, pName);
    }
    
    inline PFN_vkVoidFunction DispatchTable::vk_icdGetPhysicalDeviceProcAddr(VkInstance instance, const char* pName)
    {
        assert(false);
        
        return nullptr;
    }
    
    inline VkResult DispatchTable::vk_icdNegotiateLoaderICDInterfaceVersion(uint32_t* supported)
    {
        static constexpr uint32_t Version = 7u;

        if (*supported > Version)
        {
            *supported = Version;
        }

        return VK_SUCCESS;
    }
}

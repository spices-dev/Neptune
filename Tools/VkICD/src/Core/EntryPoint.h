/**
* @file EntryPoint.h.
* @brief EntryPoint Definitions.
* @author Spices.
*/

#pragma once
#include "Vulkan/Core.h"

extern "C" {

    /**
    * @brief Export vk_icdGetInstanceProcAddr.
    * 
    * @param[in] instance VkInstance.
    * @param[in] pName Functor Name.
    * 
    * @return Returns PFN_vkVoidFunction.
    */
    DLL_EXPORT VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetInstanceProcAddr(VkInstance instance, const char* pName);

    /**
    * @brief Export vk_icdGetPhysicalDeviceProcAddr.
    * 
    * @param[in] instance VkInstance.
    * @param[in] pName Functor Name.
    * 
    * @return Returns PFN_vkVoidFunction.
    */
    DLL_EXPORT VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetPhysicalDeviceProcAddr(VkInstance instance, const char* pName);

    /**
    * @brief Export vk_icdNegotiateLoaderICDInterfaceVersion.
    * 
    * @param[out] supported Supported Version.
    * 
    * @return Returns VkResult.
    */
    DLL_EXPORT VKAPI_ATTR VkResult VKAPI_CALL vk_icdNegotiateLoaderICDInterfaceVersion(uint32_t* supported);

}
/**
* @file EntryPoint.cpp.
* @brief The EntryPoint Implementation.
* @author Spices.
*/

#include "Core/EntryPoint.h"
#include "DispatchTable.h"

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetInstanceProcAddr(VkInstance instance, const char* pName)
{
    return Neptune::DispatchTable::vk_icdGetInstanceProcAddr(instance, pName);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetPhysicalDeviceProcAddr(VkInstance instance, const char* pName)
{
    return Neptune::DispatchTable::vk_icdGetPhysicalDeviceProcAddr(instance, pName);
}

VKAPI_ATTR VkResult VKAPI_CALL vk_icdNegotiateLoaderICDInterfaceVersion(uint32_t* supported)
{
    return Neptune::DispatchTable::vk_icdNegotiateLoaderICDInterfaceVersion(supported);
}
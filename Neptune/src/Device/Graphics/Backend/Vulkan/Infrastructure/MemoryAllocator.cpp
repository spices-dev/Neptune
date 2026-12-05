/**
* @file MemoryAllocator.cpp.
* @brief The MemoryAllocator Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "Instance.h"

#define VMA_STATIC_VULKAN_FUNCTIONS 0
#define VMA_DYNAMIC_VULKAN_FUNCTIONS 1
#define VMA_IMPLEMENTATION

#include "MemoryAllocator.h"
#include "PhysicalDevice.h"
#include "Device.h"
#include "Functions.h"
#include "Extensions.h"
#include "Device/Graphics/Backend/Vulkan/Extension/BufferDeviceAddress.h"
#include "Device/Graphics/Backend/Vulkan/Extension/Maintenance4.h"
#include "Device/Graphics/Backend/Vulkan/Extension/Maintenance5.h"
#include "Device/Graphics/Backend/Vulkan/Extension/MemoryBudget.h"
#include "Core/Memory/Enum.h"

#include <vk_mem_alloc.h>

namespace Neptune::Vulkan {

	namespace {
		
		/**
		* @brief vmaAllocateDeviceMemoryFunction Callback on AllocMemory.
		* 
		* @param[in] allocator VmaAllocator.
		* @param[in] memoryType VkPhysicalDeviceMemoryProperties::memoryTypes
		* @param[in] memory VkDeviceMemory.
		* @param[in] size VkDeviceSize.
		* @param[in] pUserData MemoryAllocator.
		*/
		void vmaAllocateDeviceMemoryFunction(
			VmaAllocator      allocator,
			uint32_t          memoryType,
			VkDeviceMemory    memory,
			VkDeviceSize      size,
			void*             pUserData
		){
			auto self = static_cast<MemoryAllocator*>(pUserData);
			
			auto flags = self->GetProps().memoryTypes[memoryType].propertyFlags;
			
			auto type = EMemory::Other;
			
			if (flags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT) 
			{
				if (flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) 
				{
					type = EMemory::Shared;
				} 
				else 
				{
					type = EMemory::Device;
				}
			}
			else if (flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) 
			{
				type = EMemory::HostDevice;
			}
			else 
			{
				type = EMemory::Other;
			}
			
			NEPTUNE_PROFILE_ALLOC_N(memory, size, ToString(type))
		}
		
		/**
		* @brief vmaFreeDeviceMemoryFunction Callback on FreeMemory.
		* 
		* @param[in] allocator VmaAllocator.
		* @param[in] memoryType VkPhysicalDeviceMemoryProperties::memoryTypes
		* @param[in] memory VkDeviceMemory.
		* @param[in] size VkDeviceSize.
		* @param[in] pUserData MemoryAllocator.
		*/
		void vmaFreeDeviceMemoryFunction(
			VmaAllocator      allocator,
			uint32_t          memoryType,
			VkDeviceMemory    memory,
			VkDeviceSize      size,
			void*             pUserData
		){
			auto self = static_cast<MemoryAllocator*>(pUserData);
			
			auto flags = self->GetProps().memoryTypes[memoryType].propertyFlags;
			
			auto type = EMemory::Other;
			
			if (flags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT) 
			{
				if (flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) 
				{
					type = EMemory::Shared;
				} 
				else 
				{
					type = EMemory::Device;
				}
			}
			else if (flags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) 
			{
				type = EMemory::HostDevice;
			}
			else 
			{
				type = EMemory::Other;
			}
			
			NEPTUNE_PROFILE_FREE_N(memory, ToString(type))
		}
		
	}
	
	MemoryAllocator::MemoryAllocator(Context& context, EInfrastructure e)
		: Infrastructure(context, e)
	{
		NEPTUNE_PROFILE_ZONE

		Create();
	}

	MemoryAllocator::~MemoryAllocator()
	{
		NEPTUNE_PROFILE_ZONE

		VmaTotalStatistics stats{};

		vmaCalculateStatistics(Handle(), &stats);

		if (stats.total.statistics.allocationCount)
		{
			char* statsString = nullptr;

			vmaBuildStatsString(Handle(), &statsString, true);

			NEPTUNE_LOG_CORE(E) << "VMA Stats: \n" << statsString;

			vmaFreeStatsString(Handle(), statsString);
		}

		vmaDestroyAllocator(Handle());

		m_Handle = nullptr;
	}

	void MemoryAllocator::Create()
	{
		NEPTUNE_PROFILE_ZONE

		// see https://gpuopen-librariesandsdks.github.io/VulkanMemoryAllocator/html/quick_start.html
		VmaAllocatorCreateInfo                  createInfo {};
		createInfo.instance                   = GetContext().Get<IInstance>()->Handle();
		createInfo.physicalDevice             = GetContext().Get<IPhysicalDevice>()->Handle();
		createInfo.device                     = GetContext().Get<IDevice>()->Handle();
		createInfo.vulkanApiVersion           = GetContext().Get<IInstance>()->GetApiVersion();
		createInfo.flags                      = VMA_ALLOCATOR_CREATE_KHR_DEDICATED_ALLOCATION_BIT      | 
												VMA_ALLOCATOR_CREATE_KHR_BIND_MEMORY2_BIT              |
												VMA_ALLOCATOR_CREATE_EXT_MEMORY_PRIORITY_BIT           ;

		if (GetContext().Get<IExtensions>()->GetContext()->Has<Extension::IBufferDeviceAddress>())
		{
			createInfo.flags                 |= VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;
		}
		if (GetContext().Get<IExtensions>()->GetContext()->Has<Extension::IMaintenance4>())
		{
			createInfo.flags                 |= VMA_ALLOCATOR_CREATE_KHR_MAINTENANCE4_BIT;
		}
		if (GetContext().Get<IExtensions>()->GetContext()->Has<Extension::IMaintenance5>())
		{
			createInfo.flags                 |= VMA_ALLOCATOR_CREATE_KHR_MAINTENANCE5_BIT;
		}
		if (GetContext().Get<IExtensions>()->GetContext()->Has<Extension::IMemoryBudget>())
		{
			createInfo.flags                 |= VMA_ALLOCATOR_CREATE_EXT_MEMORY_BUDGET_BIT;
		}
		
		VmaVulkanFunctions                      functor{};
		functor.vkGetInstanceProcAddr         = vkGetInstanceProcAddr;
		functor.vkGetDeviceProcAddr           = vkGetDeviceProcAddr;
		
		if (GetContext().Has<IFunctions>())
		{
			createInfo.pVulkanFunctions       = &functor;
		}
		
#ifdef NEPTUNE_DEBUG
		
		VmaDeviceMemoryCallbacks                deviceMemoryCallbacks{};
		deviceMemoryCallbacks.pfnAllocate     = vmaAllocateDeviceMemoryFunction;
		deviceMemoryCallbacks.pfnFree         = vmaFreeDeviceMemoryFunction;
		deviceMemoryCallbacks.pUserData       = this;
		
		createInfo.pDeviceMemoryCallbacks     = &deviceMemoryCallbacks;
		createInfo.pAllocationCallbacks       = GetAllocator();
		
#endif
		
		VULKAN_CHECK(vmaCreateAllocator(&createInfo, &m_Handle))
		
		vkGetPhysicalDeviceMemoryProperties(GetContext().Get<IPhysicalDevice>()->Handle(), &m_MemProps);
	}
}

#endif
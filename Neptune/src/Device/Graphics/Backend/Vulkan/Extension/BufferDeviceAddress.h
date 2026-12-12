/**
* @file BufferDeviceAddress.h.
* @brief The BufferDeviceAddress Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using IBufferDeviceAddress = IExtension<class BufferDeviceAddress, EExtension::BufferDeviceAddress>;

    /**
    * @brief Used In:
    * RayTracing
    * Bindless
    */
    class BufferDeviceAddress : public Extension
    {
    public:
        
        static constexpr uint32_t CoreVersion = VK_MAKE_VERSION(1, 2, 0);
        
    public:

        /**
        * @brief Constructor Function.
        * 
        * @param[in] state EExtensionState.
        */
        explicit BufferDeviceAddress(EExtensionState state = EExtensionState::Core) : Extension(state) {}
        
        /**
        * @brief Destructor Function.
        */
        ~BufferDeviceAddress() override = default;
        
        /**
        * @brief Build Device Feature Chain.
        * 
        * @param[out] tail VkBaseOutStructure.
        * @param[in] filter Feature Filter.
        */
        void BuildFeatureChain(VkBaseOutStructure*& tail, const std::function<bool(VkStructureType)>& filter) override;

        /**
        * @brief Combine Device Features.
        * 
        * @return Returns true if satisfied.
        */
        bool IsFeaturesSatisfied() override;
        
    private:
        
        VkPhysicalDeviceVulkan12Features m_Vulkan12Features { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES };  // @brief Vulkan12Features.
    
    };
}

#endif
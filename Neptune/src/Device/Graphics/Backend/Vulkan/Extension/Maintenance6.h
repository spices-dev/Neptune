/**
* @file Maintenance6.h.
* @brief The Maintenance6 Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using IMaintenance6 = IExtension<class Maintenance6, EExtension::Maintenance6>;
    
    class Maintenance6 : public Extension
    {
    public:
        
        static constexpr uint32_t CoreVersion = VK_MAKE_VERSION(1, 4, 0);
        
    public:

        /**
        * @brief Constructor Function.
        * 
        * @param[in] state EExtensionState.
        */
        explicit Maintenance6(EExtensionState state = EExtensionState::Core);
        
        /**
        * @brief Destructor Function.
        */
        ~Maintenance6() override = default;
        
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
        
        VkPhysicalDeviceVulkan14Features m_Vulkan14Features { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES };  // @brief Vulkan14Features.
    };
}

#endif
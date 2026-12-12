/**
* @file DeviceFault.h.
* @brief The DeviceFault Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using IDeviceFault = IExtension<class DeviceFault, EExtension::DeviceFault>;
    
    /**
    * @brief Used In:
    * Device Lost Error Collection
    */
    class DeviceFault : public Extension
    {
    public:

        /**
        * @brief Constructor Function.
        * 
        * @param[in] state EExtensionState.
        */
        explicit DeviceFault(EExtensionState state = EExtensionState::Core);
        
        /**
        * @brief Destructor Function.
        */
        ~DeviceFault() override = default;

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

        VkPhysicalDeviceFaultFeaturesKHR m_FaultFeatureKHRs { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_KHR };    // @brief FaultFeatures.
        VkPhysicalDeviceFaultFeaturesEXT m_FaultFeatureEXTs { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_EXT };    // @brief FaultFeatures.
    };
}

#endif
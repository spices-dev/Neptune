/**
* @file SamplerYcbcrConversion.h.
* @brief The SamplerYcbcrConversion Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using ISamplerYcbcrConversion = IExtension<class SamplerYcbcrConversion, EExtension::SamplerYcbcrConversion>;
    
    /**
    * @brief Used In:
    * Sample YUV Image
    */
    class SamplerYcbcrConversion : public Extension
    {
    public:
        
        static constexpr uint32_t CoreVersion = VK_MAKE_VERSION(1, 1, 0);
        
    public:

        /**
        * @brief Constructor Function.
        * 
        * @param[in] state EExtensionState.
        */
        explicit SamplerYcbcrConversion(EExtensionState state = EExtensionState::Core);
        
        /**
        * @brief Destructor Function.
        */
        ~SamplerYcbcrConversion() override = default;
                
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
        
        VkPhysicalDeviceVulkan11Features m_Vulkan11Features { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES };  // @brief Vulkan11Features.
    };
}

#endif
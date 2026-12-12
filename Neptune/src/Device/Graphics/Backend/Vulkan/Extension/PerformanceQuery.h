/**
* @file PerformanceQuery.h.
* @brief The PerformanceQuery Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using IPerformanceQuery = IExtension<class PerformanceQuery, EExtension::PerformanceQuery>;
    
    class PerformanceQuery : public Extension
    {
    public:

        /**
        * @brief Constructor Function.
        * 
        * @param[in] state EExtensionState.
        */
        explicit PerformanceQuery(EExtensionState state = EExtensionState::Core);
        
        /**
        * @brief Destructor Function.
        */
        ~PerformanceQuery() override = default;
        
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

        VkPhysicalDevicePerformanceQueryFeaturesKHR m_PerformanceQueryFeatures{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PERFORMANCE_QUERY_FEATURES_KHR }; // @brief PerformanceQueryFeatures.
    };
}

#endif
/**
* @file PerformanceQuery.cpp.
* @brief The PerformanceQuery Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "PerformanceQuery.h"

namespace Neptune::Vulkan::Extension {
    
    PerformanceQuery::PerformanceQuery(EExtensionState state)
        : Extension(state)
    {
        NEPTUNE_PROFILE_ZONE
        
        if (IsCoreExtension<decltype(*this)>()) return;

        AddDeviceExtensions(VK_KHR_PERFORMANCE_QUERY_EXTENSION_NAME);
    }
    
    void PerformanceQuery::BuildFeatureChain(VkBaseOutStructure*& tail, const std::function<bool(VkStructureType)>& filter)
    {
        NEPTUNE_PROFILE_ZONE

        LinkToChain(tail, filter, m_PerformanceQueryFeatures);
    }
    
    bool PerformanceQuery::IsFeaturesSatisfied()
    {
        NEPTUNE_PROFILE_ZONE
        
        NEPTUNE_LOG_CORE(I) << "PerformanceQuery [ performanceCounterQueryPools ] : " << m_PerformanceQueryFeatures.performanceCounterQueryPools;
        
        if (!m_PerformanceQueryFeatures.performanceCounterQueryPools)
        {
            return false;
        }

        return true;
    }
    
}

#endif
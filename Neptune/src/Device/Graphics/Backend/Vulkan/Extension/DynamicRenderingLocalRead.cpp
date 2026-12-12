/**
* @file DynamicRenderingLocalRead.cpp.
* @brief The DynamicRenderingLocalRead Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "DynamicRenderingLocalRead.h"

namespace Neptune::Vulkan::Extension {

    DynamicRenderingLocalRead::DynamicRenderingLocalRead(EExtensionState state)
        : Extension(state)
    {
        NEPTUNE_PROFILE_ZONE

        if (IsCoreExtension<decltype(*this)>()) return;

        AddDeviceExtensions(VK_KHR_DYNAMIC_RENDERING_LOCAL_READ_EXTENSION_NAME);
    }

    void DynamicRenderingLocalRead::BuildFeatureChain(VkBaseOutStructure*& tail, const std::function<bool(VkStructureType)>& filter)
    {
        NEPTUNE_PROFILE_ZONE

        LinkToChain(tail, filter, m_Vulkan14Features);
    }
    
    bool DynamicRenderingLocalRead::IsFeaturesSatisfied()
    {
        NEPTUNE_PROFILE_ZONE
        
        NEPTUNE_LOG_CORE(I) << "DynamicRenderingLocalRead [ dynamicRenderingLocalRead ] : " << m_Vulkan14Features.dynamicRenderingLocalRead;
        
        if (!m_Vulkan14Features.dynamicRenderingLocalRead)
        {
            return false;
        }

        return true;
    }

}

#endif
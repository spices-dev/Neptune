/**
* @file ImageTilingControl.cpp.
* @brief The ImageTilingControl Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "ImageTilingControl.h"

namespace Neptune::Vulkan::Extension {

    ImageTilingControl::ImageTilingControl(EExtensionState state)
        : Extension(state)
    {
        NEPTUNE_PROFILE_ZONE

        if (IsCoreExtension<decltype(*this)>()) return;

        AddDeviceExtensions(VK_EXT_IMAGE_TILING_CONTROL_EXTENSION_NAME);
    }
    
    void ImageTilingControl::BuildFeatureChain(VkBaseOutStructure*& tail, const std::function<bool(VkStructureType)>& filter)
    {
        NEPTUNE_PROFILE_ZONE

        LinkToChain(tail, filter, m_ImageTilingControlFeatures);
    }
    
    bool ImageTilingControl::IsFeaturesSatisfied()
    {
        NEPTUNE_PROFILE_ZONE
        
        NEPTUNE_LOG_CORE(I) << "ImageTilingControl [ imageTilingControl ] : " << m_ImageTilingControlFeatures.imageTilingControl;

        if (!m_ImageTilingControlFeatures.imageTilingControl)
        {
            return false;
        }
        
        return true;
    }
}

#endif
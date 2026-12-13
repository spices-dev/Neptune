/**
* @file SharedPresentableImage.cpp.
* @brief The SharedPresentableImage Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "SharedPresentableImage.h"

namespace Neptune::Vulkan::Extension {
    
    SharedPresentableImage::SharedPresentableImage(EExtensionState state)
        : Extension(state)
    {
        NEPTUNE_PROFILE_ZONE
        
        if (IsCoreExtension<decltype(*this)>()) return;
        
        AddDeviceExtensions(VK_KHR_SHARED_PRESENTABLE_IMAGE_EXTENSION_NAME);
    }
    
}

#endif
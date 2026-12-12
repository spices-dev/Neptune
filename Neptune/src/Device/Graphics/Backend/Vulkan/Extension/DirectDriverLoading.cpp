/**
* @file DirectDriverLoading.cpp.
* @brief The DirectDriverLoading Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "DirectDriverLoading.h"

namespace Neptune::Vulkan::Extension {

    DirectDriverLoading::DirectDriverLoading(EExtensionState state)
        : Extension(state)
    {
        NEPTUNE_PROFILE_ZONE

        if (IsCoreExtension<decltype(*this)>()) return;

        AddInstanceExtensions(VK_LUNARG_DIRECT_DRIVER_LOADING_EXTENSION_NAME);
    }

}

#endif
/**
* @file CooperativeMatrixMaintenance1.cpp.
* @brief The CooperativeMatrixMaintenance1 Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "CooperativeMatrixMaintenance1.h"

namespace Neptune::Vulkan::Extension {

    CooperativeMatrixMaintenance1::CooperativeMatrixMaintenance1(EExtensionState state)
        : Extension(state)
    {
        NEPTUNE_PROFILE_ZONE

        if (IsCoreExtension<decltype(*this)>()) return;

        AddDeviceExtensions(VK_EXT_COOPERATIVE_MATRIX_MAINTENANCE_1_EXTENSION_NAME);
    }

}

#endif
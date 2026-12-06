/**
* @file CooperativeMatrix.cpp.
* @brief The CooperativeMatrix Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "CooperativeMatrix.h"

namespace Neptune::Vulkan::Extension {

    CooperativeMatrix::CooperativeMatrix(EExtensionState state)
        : Extension(state)
    {
        NEPTUNE_PROFILE_ZONE

        if (IsCoreExtension<decltype(*this)>()) return;

        AddDeviceExtensions(VK_KHR_COOPERATIVE_MATRIX_EXTENSION_NAME);
    }

}

#endif
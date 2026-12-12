/**
* @file DirectDriverLoading.h.
* @brief The DirectDriverLoading Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using IDirectDriverLoading = IExtension<class DirectDriverLoading, EExtension::DirectDriverLoading>;
    
    class DirectDriverLoading : public Extension
    {
    public:

        /**
        * @brief Constructor Function.
        *
        * @param[in] state EExtensionState.
        */
        explicit DirectDriverLoading(EExtensionState state = EExtensionState::Core);

        /**
        * @brief Destructor Function.
        */
        ~DirectDriverLoading() override = default;
    };
}

#endif
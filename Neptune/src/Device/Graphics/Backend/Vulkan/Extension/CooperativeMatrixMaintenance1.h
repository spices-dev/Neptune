/**
* @file CooperativeMatrixMaintenance1.h.
* @brief The CooperativeMatrixMaintenance1 Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using ICooperativeMatrixMaintenance1 = IExtension<class CooperativeMatrixMaintenance1, EExtension::CooperativeMatrixMaintenance1>;
    
    class CooperativeMatrixMaintenance1 : public Extension
    {
    public:

        /**
        * @brief Constructor Function.
        *
        * @param[in] state EExtensionState.
        */
        explicit CooperativeMatrixMaintenance1(EExtensionState state = EExtensionState::Core);

        /**
        * @brief Destructor Function.
        */
        ~CooperativeMatrixMaintenance1() override = default;
    };
}

#endif
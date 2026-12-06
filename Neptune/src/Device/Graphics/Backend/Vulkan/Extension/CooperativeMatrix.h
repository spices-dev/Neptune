/**
* @file CooperativeMatrix.h.
* @brief The CooperativeMatrix Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using ICooperativeMatrix = IExtension<class CooperativeMatrix, EExtension::CooperativeMatrix>;
    
    class CooperativeMatrix : public Extension
    {
    public:

        /**
        * @brief Constructor Function.
        *
        * @param[in] state EExtensionState.
        */
        explicit CooperativeMatrix(EExtensionState state = EExtensionState::Core);

        /**
        * @brief Destructor Function.
        */
        ~CooperativeMatrix() override = default;
    };
}

#endif
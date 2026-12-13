/**
* @file SharedPresentableImage.h.
* @brief The SharedPresentableImage Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using ISharedPresentableImage = IExtension<class SharedPresentableImage, EExtension::SharedPresentableImage>;
    
    class SharedPresentableImage : public Extension
    {
    public:

        /**
        * @brief Constructor Function.
        * 
        * @param[in] state EExtensionState.
        */
        explicit SharedPresentableImage(EExtensionState state = EExtensionState::Core);
        
        /**
        * @brief Destructor Function.
        */
        ~SharedPresentableImage() override = default;
        
    };
}

#endif
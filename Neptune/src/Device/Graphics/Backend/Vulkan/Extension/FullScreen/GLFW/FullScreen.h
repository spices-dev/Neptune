/**
* @file FullScreen.h.
* @brief The FullScreen Class Definitions.
* @author Spices.
*/

#pragma once

#if defined(NP_GRAPHICS_VULKAN) && defined(NP_WINDOW_GLFW) && defined(NP_PLATFORM_WINDOWS)

#include "Core/Core.h"
#include "Device/Graphics/Backend/Vulkan/Extension/FullScreen.h"

namespace Neptune::Vulkan::Extension::GLFW {

    /**
    * @brief Vulkan::Extension::GLFW::FullScreen Class.
    * This class defines the Vulkan::Extension::GLFW::FullScreen behaves.
    */
    class FullScreen : public Vulkan::Extension::FullScreen
    {
    public:

        /**
        * @brief Constructor Function.
        *
        * @param[in] state EExtensionState.
        * @param[in] window Native Window.
        */
        explicit FullScreen(EExtensionState state, void* window);

        /**
        * @brief Destructor Function.
        */
        ~FullScreen() override = default;

    private:

        /**
        * @brief Create Surface.
        *
        * @param[in] window Native window.
        */
        void Create(void* window);

    };
	
}

#endif
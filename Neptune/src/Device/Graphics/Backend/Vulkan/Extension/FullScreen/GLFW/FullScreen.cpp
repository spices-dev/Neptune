/**
* @file FullScreen.cpp.
* @brief The FullScreen Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#if defined(NP_GRAPHICS_VULKAN) && defined(NP_WINDOW_GLFW) && defined(NP_PLATFORM_WINDOWS)

#include "FullScreen.h"

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

namespace Neptune::Vulkan::Extension::GLFW {

    FullScreen::FullScreen(EExtensionState state, void* window)
        : Vulkan::Extension::FullScreen(state)
    {
        NEPTUNE_PROFILE_ZONE

        Create(window);
    }

    void FullScreen::Create(void* window)
    {
        NEPTUNE_PROFILE_ZONE
        
        m_SurfaceExclusiveWin32Info.hmonitor = MonitorFromWindow(glfwGetWin32Window(static_cast<GLFWwindow*>(window)), MONITOR_DEFAULTTONEAREST);
    }

}

#endif
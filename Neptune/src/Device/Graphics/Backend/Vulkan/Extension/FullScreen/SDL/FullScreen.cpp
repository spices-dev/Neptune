/**
* @file FullScreen.cpp.
* @brief The FullScreen Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#if defined(NP_GRAPHICS_VULKAN) && defined(NP_WINDOW_SDL) && defined(NP_PLATFORM_WINDOWS)

#include "FullScreen.h"

#include <SDL3/SDL.h>
#include <windows.h>

namespace Neptune::Vulkan::Extension::SDL {

    FullScreen::FullScreen(EExtensionState state, void* window)
        : Vulkan::Extension::FullScreen(state)
    {
        NEPTUNE_PROFILE_ZONE

        Create(window);
    }

    void FullScreen::Create(void* window)
    {
        NEPTUNE_PROFILE_ZONE
        
        m_SurfaceExclusiveWin32Info.hmonitor = MonitorFromWindow(static_cast<HWND>(SDL_GetPointerProperty(SDL_GetWindowProperties(static_cast<SDL_Window*>(window)), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr)));
    }

}

#endif
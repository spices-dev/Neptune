/**
* @file FullScreen.cpp.
* @brief The FullScreen Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#if defined(NP_GRAPHICS_VULKAN) && defined(NP_PLATFORM_WINDOWS)

#include "FullScreen.h"
#include "FullScreen/GLFW/FullScreen.h"
#include "FullScreen/SDL/FullScreen.h"

namespace Neptune::Vulkan::Extension {

    UP<FullScreen> FullScreen::Create(EExtensionState state, WindowImplement implement, void* window)
    {
        NEPTUNE_PROFILE_ZONE

        switch (implement)
        {
            
#ifdef NP_WINDOW_GLFW
        case WindowImplement::GLFW: return CreateUP<GLFW::FullScreen>(state, window);
#endif
            
#ifdef NP_WINDOW_SDL
        case WindowImplement::SDL: return CreateUP<SDL::FullScreen>(state, window);
#endif
        
        default:
            {
                NEPTUNE_LOG_CORE(E) << "FullScreen Create with WindowImplement that not supported.";
                return nullptr;
            }
        }
    }
    
    FullScreen::FullScreen(EExtensionState state)
        : Extension(state)
    {
        NEPTUNE_PROFILE_ZONE

        if (IsCoreExtension<decltype(*this)>()) return;
        
        AddDeviceExtensions(VK_EXT_FULL_SCREEN_EXCLUSIVE_EXTENSION_NAME);
    }

    void FullScreen::BuildSurfaceCapabilitiesChain(VkBaseOutStructure*& surfaceTail, VkBaseOutStructure*& capabilitiesTail, const std::function<bool(VkStructureType)>& filter)
    {
        NEPTUNE_PROFILE_ZONE
        
        if (!std::invoke(filter, m_FullScreenExclusiveCapabilities.sType)) return;
        
        m_SurfaceExclusiveInfo.fullScreenExclusive = VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT;
        
        LinkToChain(surfaceTail, nullptr, m_SurfaceExclusiveWin32Info);
        LinkToChain(surfaceTail, nullptr, m_SurfaceExclusiveInfo);
        
        LinkToChain(capabilitiesTail, nullptr, m_FullScreenExclusiveCapabilities);
    }
    
    bool FullScreen::IsSurfaceCapabilitiesSatisfied()
    {
        NEPTUNE_PROFILE_ZONE
        
        NEPTUNE_LOG_CORE(I) << "FullScreenExclusive [ fullScreenExclusiveSupported ] : " << m_FullScreenExclusiveCapabilities.fullScreenExclusiveSupported;
        NEPTUNE_LOG_CORE(I) << "FullScreenExclusiveInfo [ fullScreenExclusive ] : " << m_SurfaceExclusiveInfo.fullScreenExclusive;
        
        if (!m_FullScreenExclusiveCapabilities.fullScreenExclusiveSupported)
        {
            return false;
        }
        
        if (m_SurfaceExclusiveInfo.fullScreenExclusive == VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT)
        {
            return false;
        }
        
        return true;
    }
    
}

#endif

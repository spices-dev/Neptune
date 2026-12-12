/**
* @file FullScreen.cpp.
* @brief The FullScreen Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "FullScreen.h"

namespace Neptune::Vulkan::Extension {

    FullScreen::FullScreen(EExtensionState state)
        : Extension(state)
    {
        NEPTUNE_PROFILE_ZONE

        if (IsCoreExtension<decltype(*this)>()) return;
        
        AddDeviceExtensions("VK_EXT_full_screen_exclusive");
    }

    void FullScreen::BuildSurfaceCapabilitiesChain(VkBaseOutStructure*& surfaceTail, VkBaseOutStructure*& capabilitiesTail, const std::function<bool(VkStructureType)>& filter)
    {
        NEPTUNE_PROFILE_ZONE
        
        if (!std::invoke(filter, m_FullScreenExclusiveCapabilities.sType)) return;

        //m_SurfaceExclusiveWin32Info.hmonitor       = monitor;
        m_SurfaceExclusiveInfo.fullScreenExclusive = VK_FULL_SCREEN_EXCLUSIVE_APPLICATION_CONTROLLED_EXT;
        
        LinkToChain(surfaceTail, nullptr, m_SurfaceExclusiveInfo);
        LinkToChain(surfaceTail, nullptr, m_SurfaceExclusiveWin32Info);
        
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

/**
* @file FullScreen.h.
* @brief The FullScreen Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using IFullScreen = IExtension<class FullScreen, EExtension::FullScreen>;
    
    class FullScreen : public Extension
    {
    public:

        /**
        * @brief Constructor Function.
        *
        * @param[in] state EExtensionState.
        */
        explicit FullScreen(EExtensionState state = EExtensionState::Core);

        /**
        * @brief Destructor Function.
        */
        ~FullScreen() override = default;
        
        /**
        * @brief Build Device Surface Capabilities Chain.
        * 
        * @param[out] surfaceTail VkBaseOutStructure.
        * @param[out] capabilitiesTail VkBaseOutStructure.
        * @param[in] filter SurfaceCapabilities Filter.
        */
        void BuildSurfaceCapabilitiesChain(VkBaseOutStructure*& surfaceTail, VkBaseOutStructure*& capabilitiesTail, const std::function<bool(VkStructureType)>& filter) override;

        /**
        * @brief Is Device Surface Capabilities satisfied.
        * 
        * @return Returns true if satisfied.
        */
        bool IsSurfaceCapabilitiesSatisfied() override;
        
    private:
        
#ifdef NP_PLATFORM_WINDOWS
        
        VkSurfaceFullScreenExclusiveWin32InfoEXT    m_SurfaceExclusiveWin32Info { VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_WIN32_INFO_EXT };
        VkSurfaceFullScreenExclusiveInfoEXT         m_SurfaceExclusiveInfo { VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_INFO_EXT };
        VkSurfaceCapabilitiesFullScreenExclusiveEXT m_FullScreenExclusiveCapabilities { VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_FULL_SCREEN_EXCLUSIVE_EXT }; // @brief FullScreenExclusiveCapabilities;
        
#endif
        
    };
}

#endif

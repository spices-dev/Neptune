/**
* @file FullScreen.h.
* @brief The FullScreen Class Definitions.
* @author Spices.
*/

#pragma once

#if defined(NP_GRAPHICS_VULKAN) && defined(NP_PLATFORM_WINDOWS)

#include "Core/Core.h"
#include "Context.h"
#include "Window/Enum.h"

namespace Neptune::Vulkan::Extension {

    using IFullScreen = IExtension<class FullScreen, EExtension::FullScreen>;
    
    class FullScreen : public Extension
    {
    public:

        /**
        * @brief Factory of Create FullScreen with specific implement.
        * 
        * @param[in] state EExtensionState.
        * @param[in] implement WindowImplement.
        * @param[in] window Native Window.
        */
        static UP<FullScreen> Create(EExtensionState state, WindowImplement implement, void* window);
        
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
        
    protected:
        
        VkSurfaceFullScreenExclusiveWin32InfoEXT    m_SurfaceExclusiveWin32Info { VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_WIN32_INFO_EXT };
        VkSurfaceFullScreenExclusiveInfoEXT         m_SurfaceExclusiveInfo { VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_INFO_EXT };
        VkSurfaceCapabilitiesFullScreenExclusiveEXT m_FullScreenExclusiveCapabilities { VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_FULL_SCREEN_EXCLUSIVE_EXT }; // @brief FullScreenExclusiveCapabilities;
        
    };
}

#endif

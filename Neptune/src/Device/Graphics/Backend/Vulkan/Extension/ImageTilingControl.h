/**
* @file ImageTilingControl.h.
* @brief The ImageTilingControl Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

#include "Core/Core.h"
#include "Context.h"

namespace Neptune::Vulkan::Extension {

    using IImageTilingControl = IExtension<class ImageTilingControl, EExtension::ImageTilingControl>;
    
    class ImageTilingControl : public Extension
    {
    public:

        /**
        * @brief Constructor Function.
        *
        * @param[in] state EExtensionState.
        */
        explicit ImageTilingControl(EExtensionState state = EExtensionState::Core);

        /**
        * @brief Destructor Function.
        */
        ~ImageTilingControl() override = default;
        
        /**
        * @brief Build Device Feature Chain.
        * 
        * @param[in,out] pNext pNext Chain.
        * @param[in] filter Feature Filter.
        */
        void BuildFeatureChain(void**& pNext, const std::function<bool(VkStructureType)>& filter) override;

        /**
        * @brief Combine Device Features.
        * 
        * @return Returns true if satisfied.
        */
        bool IsFeaturesSatisfied() override;
        
    private:
        
        VkPhysicalDeviceImageTilingControlFeaturesEXT m_ImageTilingControlFeatures { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_TILING_CONTROL_FEATURES_EXT };  // @brief ImageTilingControlFeatures.
    };
}

#endif
/**
* @file Enum.h.
* @brief The Enum Class Definitions.
* @author Spices.
*/

#pragma once

#ifdef NP_GRAPHICS_VULKAN

namespace Neptune::Vulkan {

    /**
    * @brief Enum of Extension.
    */
    enum class EExtension : uint8_t
    {
        DescriptorBuffer = 0,                       // @brief DescriptorBuffer.
        DescriptorHeap,                             // @brief DescriptorHeap.
        DeviceFault,                                // @brief DeviceFault.
        MemoryBudget,                               // @brief MemoryBudget.
        HDR,                                        // @brief HDR.
        OpticalFlow,                                // @brief OpticalFlow.
        RayTracing,                                 // @brief RayTracing.
        SwapChain,                                  // @brief SwapChain.
        SwapChainMaintenance1,                      // @brief SwapChainMaintenance1.
        VideoDecode,                                // @brief VideoDecode.
        VideoEncode,                                // @brief VideoEncode.
        SamplerYcbcrConversion,                     // @brief SamplerYcbcrConversion.
        Maintenance1,                               // @brief Maintenance1.
        Maintenance4,                               // @brief Maintenance4.
        Maintenance5,                               // @brief Maintenance5.
        Maintenance6,                               // @brief Maintenance6.
        DebugUtils,                                 // @brief DebugUtils.
        BufferDeviceAddress,                        // @brief BufferDeviceAddress.
        DescriptorIndexing,                         // @brief DescriptorIndexing.
        Vulkan11,                                   // @brief Vulkan11.
        Vulkan12,                                   // @brief Vulkan12.
        Vulkan13,                                   // @brief Vulkan13.
        Vulkan14,                                   // @brief Vulkan14.
        Portability,                                // @brief Portability.
        Queue,                                      // @brief Queue.
        LayerSetting,                               // @brief LayerSetting.
        DynamicRendering,                           // @brief DynamicRendering.
        ExternalMemoryHost,                         // @brief ExternalMemoryHost.
        CopyMemoryIndirect,                         // @brief CopyMemoryIndirect.
        DeviceGeneratedCommands,                    // @brief DeviceGeneratedCommands.
        GetPhysicalDeviceProperties2,               // @brief GetPhysicalDeviceProperties2.
        PageableDeviceLocalMemory,                  // @brief PageableDeviceLocalMemory.
        GetSurfaceCapabilities2,                    // @brief GetSurfaceCapabilities2.
        CreateRenderPass2,                          // @brief CreateRenderPass2.
        DynamicRenderingLocalRead,                  // @brief DynamicRenderingLocalRead.
        ScalarBlockLayout,                          // @brief ScalarBlockLayout.
        TimelineSemaphore,                          // @brief TimelineSemaphore.
        Synchronization2,                           // @brief Synchronization2.
        PresentTiming,                              // @brief PresentTiming.
        UnifiedImageLayouts,                        // @brief UnifiedImageLayouts.
        MeshShader,                                 // @brief MeshShader.
        DeviceAddressCommands,                      // @brief DeviceAddressCommands.
        Subgroup,                                   // @brief Subgroup.
        SubgroupSizeControl,                        // @brief SubgroupSizeControl.
        SubgroupPartitioned,                        // @brief SubgroupPartitioned.
        SubgroupRotate,                             // @brief SubgroupRotate.
        DeviceGroup,                                // @brief DeviceGroup.
        DeviceAddressBindingReport,                 // @brief DeviceAddressBindingReport.
        HostImageCopy,                              // @brief HostImageCopy.
        PushDescriptor,                             // @brief PushDescriptor.
        Display,                                    // @brief Display.
        DisplayControl,                             // @brief DisplayControl.
        FullScreen,                                 // @brief FullScreen.
        HeadlessSurface,                            // @brief HeadlessSurface.
        ToolingInfo,                                // @brief ToolingInfo.
        FrameBoundary,                              // @brief FrameBoundary.
        IncrementalPresent,                         // @brief IncrementalPresent.
        CooperativeMatrix,                          // @brief CooperativeMatrix.
        CooperativeMatrixMaintenance1,              // @brief CooperativeMatrixMaintenance1.
        ImageTilingControl,                         // @brief ImageTilingControl.
        PerformanceQuery,                           // @brief PerformanceQuery.
        DirectDriverLoading,                        // @brief DirectDriverLoading.
        SharedPresentableImage,                     // @brief SharedPresentableImage.

        Count
    };
    
    inline std::string ToString(EExtension e)
    {
        NEPTUNE_PROFILE_ZONE
        
        using enum EExtension;
        
        switch (e)
        {
            case DescriptorBuffer:                return "DescriptorBuffer";
            case DescriptorHeap:                  return "DescriptorHeap";
            case DeviceFault:                     return "DeviceFault";
            case MemoryBudget:                    return "MemoryBudget";
            case HDR:                             return "HDR";
            case OpticalFlow:                     return "OpticalFlow";
            case RayTracing:                      return "RayTracing";
            case SwapChain:                       return "SwapChain";
            case SwapChainMaintenance1:           return "SwapChainMaintenance1";
            case VideoDecode:                     return "VideoDecode";
            case VideoEncode:                     return "VideoEncode";
            case SamplerYcbcrConversion:          return "SamplerYcbcrConversion";
            case Maintenance1:                    return "Maintenance1";
            case Maintenance4:                    return "Maintenance4";
            case Maintenance5:                    return "Maintenance5";
            case Maintenance6:                    return "Maintenance6";
            case DebugUtils:                      return "DebugUtils";
            case BufferDeviceAddress:             return "BufferDeviceAddress";
            case DescriptorIndexing:              return "DescriptorIndexing";
            case Vulkan11:                        return "Vulkan11";
            case Vulkan12:                        return "Vulkan12";
            case Vulkan13:                        return "Vulkan13";
            case Vulkan14:                        return "Vulkan14";
            case Portability:                     return "Portability";
            case Queue:                           return "Queue";
            case LayerSetting:                    return "LayerSetting";
            case DynamicRendering:                return "DynamicRendering";
            case ExternalMemoryHost:              return "ExternalMemoryHost";
            case CopyMemoryIndirect:              return "CopyMemoryIndirect";
            case DeviceGeneratedCommands:         return "DeviceGeneratedCommands";
            case GetPhysicalDeviceProperties2:    return "GetPhysicalDeviceProperties2";
            case PageableDeviceLocalMemory:       return "PageableDeviceLocalMemory";
            case GetSurfaceCapabilities2:         return "GetSurfaceCapabilities2";
            case CreateRenderPass2:               return "CreateRenderPass2";
            case DynamicRenderingLocalRead:       return "DynamicRenderingLocalRead";
            case ScalarBlockLayout:               return "ScalarBlockLayout";
            case TimelineSemaphore:               return "TimelineSemaphore";
            case Synchronization2:                return "Synchronization2";
            case PresentTiming:                   return "PresentTiming";
            case UnifiedImageLayouts:             return "UnifiedImageLayouts";
            case MeshShader:                      return "MeshShader";
            case DeviceAddressCommands:           return "DeviceAddressCommands";
            case Subgroup:                        return "Subgroup";
            case SubgroupSizeControl:             return "SubgroupSizeControl";
            case SubgroupPartitioned:             return "SubgroupPartitioned";
            case SubgroupRotate:                  return "SubgroupRotate";
            case DeviceGroup:                     return "DeviceGroup";
            case DeviceAddressBindingReport:      return "DeviceAddressBindingReport";
            case HostImageCopy:                   return "HostImageCopy";
            case PushDescriptor:                  return "PushDescriptor";
            case Display:                         return "Display";
            case DisplayControl:                  return "DisplayControl";
            case FullScreen:                      return "FullScreen";
            case HeadlessSurface:                 return "HeadlessSurface";
            case ToolingInfo:                     return "ToolingInfo";
            case FrameBoundary:                   return "FrameBoundary";
            case IncrementalPresent:              return "IncrementalPresent";
            case CooperativeMatrix:               return "CooperativeMatrix";
            case CooperativeMatrixMaintenance1:   return "CooperativeMatrixMaintenance1";
            case ImageTilingControl:              return "ImageTilingControl";
            case PerformanceQuery:                return "PerformanceQuery";
            case DirectDriverLoading:             return "DirectDriverLoading";
            case SharedPresentableImage:          return "SharedPresentableImage";
            default:                              return "NonNamed";
        }
    }

}

#endif
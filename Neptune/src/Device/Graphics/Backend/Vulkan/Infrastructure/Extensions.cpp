/**
* @file Extensions.cpp.
* @brief The Extension Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "Extensions.h"
#include "Device/Graphics/Backend/Vulkan/Extension/ExtensionHeader.h"
#include "Window/Window.h"

namespace Neptune::Vulkan {

	Extensions::Extensions(Context& context, EInfrastructure e, const Window* window)
		: Infrastructure(context, e)
		, m_Window(window)
	{
		NEPTUNE_PROFILE_ZONE

		Create();
	}

	void Extensions::Create()
	{
		NEPTUNE_PROFILE_ZONE
		
		uint32_t apiVersion  = VK_API_VERSION_1_0;
		
		VULKAN_CHECK(vkEnumerateInstanceVersion(&apiVersion))
		
		apiVersion = std::min(apiVersion, VK_DEV_VERSION);
		
		Extension::Extension::SetApiVersion(apiVersion);
		
		m_Context = CreateSP<Extension::EContext<EExtension>>();
		
		if (m_Window)
		{
			m_Context->Registry<Extension::ISwapChain>                    (Extension::EExtensionState::Core, m_Window->Extension());           // @brief Done.
			
#ifdef NP_PLATFORM_WINDOWS
			
			m_Context->Registry<Extension::IFullScreen>                   (Extension::EExtensionState::Extent, m_Window->Implement(), m_Window->NativeWindow());
			
#endif
			
		}
		else
		{
			m_Context->Registry<Extension::ISwapChain>                    (Extension::EExtensionState::Extent, std::vector{ VK_KHR_SURFACE_EXTENSION_NAME });
		}
		
#ifdef NEPTUNE_DEBUG
		
		m_Context->Registry<Extension::IDebugUtils>                       (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IDeviceAddressBindingReport>       (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ILayerSetting>                     (Extension::EExtensionState::Extent);          // @brief Done.
		
#endif
		
		m_Context->Registry<Extension::IDescriptorBuffer>                 (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IDescriptorHeap>                   (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IDeviceFault>                      (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IMemoryBudget>                     (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IHDR>                              (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IOpticalFlow>                      (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IRayTracing>                       (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ISwapChainMaintenance1>            (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IVideoDecode>                      (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IVideoEncode>                      (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ISamplerYcbcrConversion>           (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IMaintenance1>                     (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IMaintenance4>                     (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IMaintenance5>                     (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IMaintenance6>                     (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IBufferDeviceAddress>              (Extension::EExtensionState::Core);
		m_Context->Registry<Extension::IDescriptorIndexing>               (Extension::EExtensionState::Core);
		m_Context->Registry<Extension::IVulkan11>                         (Extension::EExtensionState::Core);
		m_Context->Registry<Extension::IVulkan12>                         (Extension::EExtensionState::Core);
		m_Context->Registry<Extension::IVulkan13>                         (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IVulkan14>                         (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IPortability>                      (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IQueue>                            (Extension::EExtensionState::Core);            // @brief Done.
		m_Context->Registry<Extension::IDynamicRendering>                 (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IExternalMemoryHost>               (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ICopyMemoryIndirect>               (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IDeviceGeneratedCommands>          (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IGetPhysicalDeviceProperties2>     (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IPageableDeviceLocalMemory>        (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IGetSurfaceCapabilities2>          (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::ICreateRenderPass2>                (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IDynamicRenderingLocalRead>        (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IScalarBlockLayout>                (Extension::EExtensionState::Core);
		m_Context->Registry<Extension::ITimelineSemaphore>                (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::ISynchronization2>                 (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IPresentTiming>                    (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IUnifiedImageLayouts>              (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IMeshShader>                       (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IDeviceAddressCommands>            (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ISubgroup>                         (Extension::EExtensionState::Core);
		m_Context->Registry<Extension::ISubgroupSizeControl>              (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ISubgroupPartitioned>              (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ISubgroupRotate>                   (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IDeviceGroup>                      (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IHostImageCopy>                    (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IPushDescriptor>                   (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IDisplay>                          (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IDisplayControl>                   (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IHeadlessSurface>                  (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IToolingInfo>                      (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IFrameBoundary>                    (Extension::EExtensionState::Extent);          // @brief Done.
		m_Context->Registry<Extension::IIncrementalPresent>               (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ICooperativeMatrix>                (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ICooperativeMatrixMaintenance1>    (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IImageTilingControl>               (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IPerformanceQuery>                 (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::IDirectDriverLoading>              (Extension::EExtensionState::Extent);
		m_Context->Registry<Extension::ISharedPresentableImage>           (Extension::EExtensionState::Extent);
	}
	
	SP<Extensions> Extensions::Copy() const
	{
		NEPTUNE_PROFILE_ZONE
		
		auto extensions = CreateSP<Extensions>(ContextAccessor::GetContext(), GetEInfrastructure(), m_Window);
		
		for (int i = 0; i < static_cast<int>(EExtension::Count); ++i)
		{
			if (!m_Context->Has(static_cast<EExtension>(i)))
			{
				extensions->GetContext()->UnRegistry(static_cast<EExtension>(i)); 
			}
		}
		
		return extensions;
	}

	void Extensions::CopyFrom(const SP<Extensions>& extensions)
	{
		NEPTUNE_PROFILE_ZONE
		
		m_Context = extensions->GetContext();
	}
	
	void Extensions::BuildFeatureChain(VkBaseOutStructure* tail)
	{
		NEPTUNE_PROFILE_ZONE
		
		auto filter = [](VkStructureType){ return true; };
		
		m_Context->View([&](const auto e, const auto& extension) {

			auto last = tail->pNext;
			
			extension->BuildFeatureChain(tail, filter);

			tail->pNext = tail->pNext ? tail->pNext : last;
		});
	}
	
	void Extensions::BuildFeatureChainWithoutRepeat(VkBaseOutStructure* tail)
	{
		NEPTUNE_PROFILE_ZONE
		
		std::unordered_set<VkStructureType> linked;
		
		auto filter = [&](VkStructureType type) {
			
			if (linked.contains(type)) return false;
			
			linked.insert(type);
			
			return true;
		};
		
		m_Context->View([&](const auto e, const auto& extension) {

			auto last = tail->pNext;
			
			extension->BuildFeatureChain(tail, filter);

			tail->pNext = tail->pNext ? tail->pNext : last;
		});
	}

	void Extensions::BuildPropertyChain(VkBaseOutStructure* tail)
	{
		NEPTUNE_PROFILE_ZONE
		
		auto filter = [](VkStructureType){ return true; };
		
		m_Context->View([&](const auto e, const auto& extension) {

			auto last = tail->pNext;
			
			extension->BuildPropertyChain(tail, filter);

			tail->pNext = tail->pNext ? tail->pNext : last;
		});
	}
	
	void Extensions::BuildSurfaceCapabilityChain(VkBaseOutStructure* surfaceTail, VkBaseOutStructure* capabilitiesTail)
	{
		NEPTUNE_PROFILE_ZONE
		
		auto filter = [](VkStructureType){ return true; };
		
		m_Context->View([&](const auto e, const auto& extension) {

			auto surfaceLast = surfaceTail->pNext;
			auto capabilitiesLast = capabilitiesTail->pNext;
			
			extension->BuildSurfaceCapabilitiesChain(surfaceTail, capabilitiesTail, filter);

			surfaceTail->pNext = surfaceTail->pNext ? surfaceTail->pNext : surfaceLast;
			capabilitiesTail->pNext = capabilitiesTail->pNext ? capabilitiesTail->pNext : capabilitiesLast;
		});
	}
	
	std::unordered_set<VkQueueFlagBits> Extensions::BuildQueueChain(const VkPhysicalDevice& device, const VkSurfaceKHR& surface) const
	{
		NEPTUNE_PROFILE_ZONE
		
		const auto& queue = m_Context->Get<Extension::IQueue>();
		
		return queue->Query(device, surface);
	}
}

#endif

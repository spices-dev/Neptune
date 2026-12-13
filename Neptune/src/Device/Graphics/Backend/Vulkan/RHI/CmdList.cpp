/**
* @file CmdList.cpp.
* @brief The CmdList Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "CmdList.h"
#include "Device/Graphics/Backend/Vulkan/Infrastructure/CommandBuffer.h"
#include "Device/Graphics/Backend/Vulkan/Infrastructure/Extensions.h"
#include "Device/Graphics/Backend/Vulkan/Extension/Queue.h"
#include "Device/Graphics/Backend/Vulkan/RHI/RenderPass.h"
#include "Device/Graphics/Backend/Vulkan/RHI/Pipeline.h"
#include "Device/Graphics/Backend/Vulkan/RHI/DescriptorList.h"
#include "Device/Graphics/Backend/Vulkan/RHI/IndexBuffer.h"
#include "Device/Graphics/Backend/Vulkan/RHI/Buffer.h"
#include "Device/Graphics/Backend/Vulkan/RHI/RenderTarget.h"
#include "Device/Graphics/Backend/Vulkan/Resource/QueryPool.h"
#include "Device/Graphics/Frontend/RHI/RenderPass.h"
#include "Data/Clock.h"
#include "Device/Graphics/Backend/Vulkan/Converter.h"
#include "Device/Graphics/Frontend/RHI/Buffer.h"
#include "Device/Graphics/Backend/Vulkan/Infrastructure/Middlewares.h"
#include "Device/Graphics/Backend/Vulkan/Infrastructure/PhysicalDevice.h"
#include "Device/Graphics/Backend/Vulkan/Infrastructure/Presenter.h"
#include "Device/Graphics/Backend/Vulkan/Middleware/IImageLayout.h"
#include "Device/Graphics/Backend/Vulkan/Middleware/IIndirect.h"
#include "Device/Graphics/Backend/Vulkan/Middleware/ISynchronization.h"

namespace Neptune::Vulkan {
	
	CmdList::CmdList(Context& context)
		: ContextAccessor(context)
		, m_Synchronization(context.Get<IMiddlewares>()->GetContext()->Get<Middleware::IISynchronization>())
		, m_Indirect(context.Get<IMiddlewares>()->GetContext()->Get<Middleware::IIIndirect>())
		, m_ImageLayout(context.Get<IMiddlewares>()->GetContext()->Get<Middleware::IIImageLayout>())
	{}

	void CmdList::SetGraphicCmdList(const Data::Clock& clock)
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer = GetContext().Get<IGraphicCommandBuffer>()->IHandle(clock.m_FrameId);

		m_BindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	}
	
	void CmdList::SetComputeCmdList(const Data::Clock& clock)
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer = GetContext().Get<IComputeCommandBuffer>()->IHandle(clock.m_FrameId);

		m_BindPoint = VK_PIPELINE_BIND_POINT_COMPUTE;
	}

	void* CmdList::GetCommandList() const
	{
		NEPTUNE_PROFILE_ZONE

		return m_CommandBuffer->GetHandle();
	}

	void CmdList::CmdBeginRenderPass() const
	{
		NEPTUNE_PROFILE_ZONE

		m_RenderPass->BeginRenderPass(m_CommandBuffer.get());
	}

	void CmdList::CmdEndRenderPass() const
	{
		NEPTUNE_PROFILE_ZONE

		m_RenderPass->EndRenderPass(m_CommandBuffer.get());
	}

	void CmdList::CmdBindDescriptor(const SP<RHI::DescriptorList>& descriptorList) const
	{
		NEPTUNE_PROFILE_ZONE

        auto sharedRhi = static_cast<const DescriptorList*>(descriptorList->GetSharedImpl());

		auto rhi = descriptorList->GetRHIImpl<DescriptorList>();

		for (const auto& [fst, snd] : sharedRhi->GetSets())
		{
			m_CommandBuffer->BindDescriptorSet(m_BindPoint, m_PipelineLayout, fst, snd->Handle());
		}

		for (const auto& [fst, snd] : rhi->GetSets())
		{
			if (snd->GetOffset())
			{
				m_CommandBuffer->BindDescriptorSet(m_BindPoint, m_PipelineLayout, fst, snd->Handle(), *snd->GetOffset());
			}
			else
			{
				m_CommandBuffer->BindDescriptorSet(m_BindPoint, m_PipelineLayout, fst, snd->Handle());
			}
		}
	}

	void CmdList::CmdBindPipeline(const SP<RHI::Pipeline>& pipeline)
	{
		NEPTUNE_PROFILE_ZONE

		auto rhi = pipeline->GetRHIImpl<Pipeline>();

		assert(rhi->GetBindPoint() == m_BindPoint);

		m_PipelineLayout = rhi->GetPipelineLayout();

		m_CommandBuffer->BindPipeline(rhi->GetBindPoint(), rhi->Handle());
	}

	void CmdList::CmdBindIndexBuffer(const SP<RHI::IndexBuffer>& buffer) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandBuffer->BindIndexBuffer(buffer->GetRHIImpl<IndexBuffer>()->Handle(), 0, VK_INDEX_TYPE_UINT32);
	}
	
	void CmdList::CmdUpdateShaderConstant(const void* data, uint32_t size, uint32_t offset) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandBuffer->PushConstants(m_PipelineLayout, data, size, offset);
	}
	
	void CmdList::CmdFillBuffer(const SP<RHI::Buffer>& buffer, uint64_t dstOffset, uint64_t size, uint32_t data) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandBuffer->FillBuffer(buffer->GetRHIImpl<Buffer>()->Handle(), dstOffset, size, data);
	}

	void CmdList::CmdDraw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) const
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer->Draw(vertexCount, instanceCount, firstVertex, firstInstance);
	}

	void CmdList::CmdDrawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandBuffer->DrawIndexed(indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
	}
	
	void CmdList::CmdDrawIndexedIndirect(const SP<RHI::Buffer>& buffer, uint64_t offset, uint32_t drawCount, uint32_t stride) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandBuffer->DrawIndexedIndirect(buffer->GetRHIImpl<Buffer>()->Handle(), offset, drawCount, stride);
	}

	void CmdList::CmdDrawIndirect(const SP<RHI::Buffer>& buffer, uint64_t offset, uint32_t drawCount, uint32_t stride) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandBuffer->DrawIndirect(buffer->GetRHIImpl<Buffer>()->Handle(), offset, drawCount, stride);
	}
	
	void CmdList::CmdDispatch(uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandBuffer->Dispatch(groupCountX, groupCountY, groupCountZ);
	}
	
	void CmdList::CmdDispatchIndirect(const SP<RHI::Buffer>& buffer, uint64_t offset) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_Indirect->CmdDispatchIndirect(m_CommandBuffer, buffer->GetRHIImpl<Buffer>(), offset);
	}
	
	void CmdList::CmdInsertBarrier(const Graphic::ImageBarrierDesc& desc) const
	{
		NEPTUNE_PROFILE_ZONE
		
		CmdInsertBarrier(desc.renderTarget->GetRHIImpl<RenderTarget>()->Handle(), desc);
	}
	
	void CmdList::CmdInsertBarrier(const Graphic::MemoryBarrierDesc& desc) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_Synchronization->InsertBarrier(m_CommandBuffer.get(), ToVkMemoryBarrier2(desc));
	}

	void CmdList::CmdInsertBarrier(const std::vector<Graphic::MemoryBarrierDesc>& memoryBatch, const std::vector<Graphic::ImageBarrierDesc>& imageBatch) const
	{
		NEPTUNE_PROFILE_ZONE
		
		std::vector<VkMemoryBarrier2>       memoryBatch2;
		std::vector<VkImageMemoryBarrier2>  imageBatch2;
		std::vector<VkBufferMemoryBarrier2> bufferBatch2;
		
		memoryBatch2.reserve(memoryBatch.size());
		imageBatch2.reserve(imageBatch.size());
		
		for (const auto& desc : memoryBatch)
		{
			memoryBatch2.emplace_back(ToVkMemoryBarrier2(desc));
		}
		
		for (const auto& desc : imageBatch)
		{
			auto barrier2                             = ToVkImageMemoryBarrier2(desc);
		
			barrier2.oldLayout                        = m_ImageLayout->From(barrier2.oldLayout);
			barrier2.newLayout                        = m_ImageLayout->From(barrier2.newLayout);
			barrier2.srcQueueFamilyIndex              = GetContext().Get<IExtensions>()->GetContext()->Get<Extension::IQueue>()->GetQueueFamily(VK_QUEUE_GRAPHICS_BIT);
			barrier2.dstQueueFamilyIndex              = GetContext().Get<IExtensions>()->GetContext()->Get<Extension::IQueue>()->GetQueueFamily(VK_QUEUE_GRAPHICS_BIT);
			
			imageBatch2.emplace_back(barrier2);
		}
		
		m_Synchronization->InsertBarrier(m_CommandBuffer.get(), memoryBatch2, imageBatch2, bufferBatch2);
	}

	void CmdList::CmdSetViewport(const glm::uvec2& viewPortSize) const
	{
		NEPTUNE_PROFILE_ZONE

		VkViewport                     viewport{};
		viewport.x                  =  0.0f;
		viewport.y                  =  static_cast<float>(viewPortSize.y);
		viewport.width              =  static_cast<float>(viewPortSize.x);
		viewport.height             = -static_cast<float>(viewPortSize.y);
		viewport.minDepth           =  0.0f;
		viewport.maxDepth           =  1.0f;

		VkExtent2D                    extent;
		extent.width                = viewPortSize.x;
		extent.height               = viewPortSize.y;

		VkRect2D                      scissor{};
		scissor.offset              = { 0, 0 };
		scissor.extent              = extent;
			
		m_CommandBuffer->SetViewport(viewport);

		m_CommandBuffer->SetScissor(scissor);
	}

	void CmdList::CmdBlitImageToSwapChain(const SP<RHI::RenderTarget>& renderTarget) const
	{
		NEPTUNE_PROFILE_ZONE
		
		using namespace Graphic;
		
		auto swapChainImage  = GetContext().Get<IPresenter>()->GetImage(EPresenter::P0);
		auto swapChainExtent = GetContext().Get<IPhysicalDevice>()->QuerySwapChainProperty().surfaceSize;
		
		{
            ImageBarrierDesc                             barrier{};
            barrier.memoryDesc.srcAccess               = EPipelineAccess::ColorAttachmentWrite;
            barrier.memoryDesc.dstAccess               = EPipelineAccess::TransferRead;
            barrier.memoryDesc.srcStage                = EPipelineStage::ColorAttachmentOutput;
            barrier.memoryDesc.dstStage                = EPipelineStage::Transfer;
            barrier.renderTarget                       = renderTarget;
            barrier.srcLayout                          = EImageLayout::Attachment;
            barrier.dstLayout                          = EImageLayout::TransferSrc;
            
            CmdInsertBarrier(barrier);
        }
        
        {
            ImageBarrierDesc                             barrier{};
            barrier.memoryDesc.srcAccess               = EPipelineAccess::None;
            barrier.memoryDesc.dstAccess               = EPipelineAccess::TransferWrite;
            barrier.memoryDesc.srcStage                = EPipelineStage::Transfer;
            barrier.memoryDesc.dstStage                = EPipelineStage::Transfer;
            barrier.srcLayout                          = EImageLayout::Undefined;
            barrier.dstLayout                          = EImageLayout::TransferDst;
        
            CmdInsertBarrier(swapChainImage, barrier);
        }
        
		{
			VkImageBlit                                  region{};
			region.srcSubresource.aspectMask           = VK_IMAGE_ASPECT_COLOR_BIT;
			region.srcSubresource.baseArrayLayer       = 0;
			region.srcSubresource.layerCount           = 1;
			region.srcSubresource.mipLevel             = 0;
			region.srcOffsets[0]                       = {0, 0, 0};
			region.srcOffsets[1]                       = { static_cast<int32_t>(renderTarget->GetWidth()), static_cast<int32_t>(renderTarget->GetHeight()), 1 };
			
			region.dstSubresource.aspectMask           = VK_IMAGE_ASPECT_COLOR_BIT;
			region.dstSubresource.baseArrayLayer       = 0;
			region.dstSubresource.layerCount           = 1;
			region.dstSubresource.mipLevel             = 0;
			region.dstOffsets[0]                       = {0, 0, 0};
			region.dstOffsets[1]                       = { static_cast<int32_t>(swapChainExtent.width), static_cast<int32_t>(swapChainExtent.height), 1 };
			
			m_CommandBuffer->BlitImage(renderTarget->GetRHIImpl<RenderTarget>()->Handle(), m_ImageLayout->From(VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL), swapChainImage, m_ImageLayout->From(VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL), region, VK_FILTER_LINEAR);
		}
		
        {
            ImageBarrierDesc                             barrier{};
            barrier.memoryDesc.srcAccess               = EPipelineAccess::None;
            barrier.memoryDesc.dstAccess               = EPipelineAccess::ColorAttachmentWrite;
            barrier.memoryDesc.srcStage                = EPipelineStage::Transfer;
            barrier.memoryDesc.dstStage                = EPipelineStage::ColorAttachmentOutput;
            barrier.renderTarget                       = renderTarget;
            barrier.srcLayout                          = EImageLayout::TransferSrc;
            barrier.dstLayout                          = EImageLayout::Attachment;
            
            CmdInsertBarrier(barrier);
        }
        
        {
            ImageBarrierDesc                             barrier{};
            barrier.memoryDesc.srcAccess               = EPipelineAccess::TransferWrite;
            barrier.memoryDesc.dstAccess               = EPipelineAccess::None;
            barrier.memoryDesc.srcStage                = EPipelineStage::Transfer;
            barrier.memoryDesc.dstStage                = EPipelineStage::BottomPipeline;
            barrier.srcLayout                          = EImageLayout::TransferDst;
            barrier.dstLayout                          = EImageLayout::Present;
        
            CmdInsertBarrier(swapChainImage, barrier);
        }
	}
	
	void CmdList::SetRenderPass(const SP<RHI::RenderPass>& renderPass)
	{
		NEPTUNE_PROFILE_ZONE

		m_RenderPass = renderPass->GetRHIImpl<RenderPass>();
	}

	void CmdList::SetQueryPool(const SP<Resource::QueryPool>& queryPool)
	{
		NEPTUNE_PROFILE_ZONE

		m_QueryPool = queryPool.get();
	}

	void CmdList::CmdCopyImage(VkImage src, VkImage dst, const VkImageCopy& region) const
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer->CopyImage(src, m_ImageLayout->From(VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL), dst, m_ImageLayout->From(VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL), region);
	}
	
	void CmdList::CmdCopyBuffer(VkBuffer src, VkBuffer dst, const VkBufferCopy& region) const
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer->CopyBuffer(src, dst, region);
	}
	
	void CmdList::CopyBufferToImage(VkBuffer src, VkImage dst, VkImageLayout dstImageLayout, const VkBufferImageCopy& region) const
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer->CopyBufferToImage(src, dst, dstImageLayout, region);
	}

	void CmdList::CmdInsertBarrier(VkImage image, const Graphic::ImageBarrierDesc& desc) const
	{
		NEPTUNE_PROFILE_ZONE
		
		auto barrier2                             = ToVkImageMemoryBarrier2(desc);

		barrier2.image                            = image;
		barrier2.oldLayout                        = m_ImageLayout->From(barrier2.oldLayout);
		barrier2.newLayout                        = m_ImageLayout->From(barrier2.newLayout);
		barrier2.srcQueueFamilyIndex              = GetContext().Get<IExtensions>()->GetContext()->Get<Extension::IQueue>()->GetQueueFamily(VK_QUEUE_GRAPHICS_BIT);
		barrier2.dstQueueFamilyIndex              = GetContext().Get<IExtensions>()->GetContext()->Get<Extension::IQueue>()->GetQueueFamily(VK_QUEUE_GRAPHICS_BIT);

		m_Synchronization->InsertBarrier(m_CommandBuffer.get(), barrier2);
	}

	void CmdList::CmdBeginQuery(uint32_t index) const
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer->BeginQuery(m_QueryPool->Handle(), index, m_QueryPool->Flag());
	}

	void CmdList::CmdEndQuery(uint32_t index) const
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer->EndQuery(m_QueryPool->Handle(), index);
	}

	void CmdList::CmdWriteTimeStamp(uint32_t index) const
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer->WriteTimeStamp(m_QueryPool->Handle(), index);
	}

	void CmdList::CmdResetQueryPool() const
	{
		NEPTUNE_PROFILE_ZONE

		m_CommandBuffer->ResetQueryPool(m_QueryPool->Handle(), m_QueryPool->Count());
	}
}

#endif

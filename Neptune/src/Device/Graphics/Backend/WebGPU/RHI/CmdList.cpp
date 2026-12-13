/**
* @file CmdList.cpp.
* @brief The CmdList Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_WEBGPU

#include "CmdList.h"
#include "Device/Graphics/Backend/WebGPU/RHI/RenderPass.h"
#include "Device/Graphics/Backend/WebGPU/Infrastructure/CommandEncoder.h"
#include "Device/Graphics/Backend/WebGPU/Infrastructure/Surface.h"
#include "Device/Graphics/Backend/WebGPU/RHI/Buffer.h"
#include "Device/Graphics/Backend/WebGPU/RHI/DescriptorList.h"

namespace Neptune::WebGPU {

	void CmdList::SetGraphicCmdList(const Data::Clock& clock)
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandEncoder = GetContext().Get<IGraphicCommandEncoder>()->IHandle();
		
		m_RenderBindPoint = true;
	}

	void CmdList::SetComputeCmdList(const Data::Clock& clock)
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandEncoder = GetContext().Get<IComputeCommandEncoder>()->IHandle();
		
		m_RenderBindPoint = false;
	}
	
	void* CmdList::GetCommandList() const
	{
		NEPTUNE_PROFILE_ZONE
		
		return m_RenderPass->Handle<Unit::RenderPassEncoder>();
	}

	void CmdList::CmdBeginRenderPass() const
	{
		NEPTUNE_PROFILE_ZONE
		
		if (m_RenderBindPoint)
		{
			m_RenderPass->BeginRenderPass(m_CommandEncoder.get());
		}
		else
		{
			m_RenderPass->BeginComputePass(m_CommandEncoder.get());
		}
	}

	void CmdList::CmdEndRenderPass() const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->EndPass();
	}

	void CmdList::CmdBindDescriptor(const SP<RHI::DescriptorList>& descriptorList) const
	{
		NEPTUNE_PROFILE_ZONE
		
		auto sharedRhi = dynamic_cast<const DescriptorList*>(descriptorList->GetSharedImpl());

		auto rhi = descriptorList->GetRHIImpl<DescriptorList>();

		m_RenderPass->BindDescriptorList(sharedRhi);
		
		m_RenderPass->BindDescriptorList(rhi);
	}

	void CmdList::CmdBindPipeline(const SP<RHI::Pipeline>& pipeline)
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->BindPipeline(pipeline);
	}

	void CmdList::CmdBindIndexBuffer(const SP<RHI::IndexBuffer>& buffer) const
	{
		NEPTUNE_PROFILE_ZONE
		
	}
	
	void CmdList::CmdUpdateShaderConstant(const void* data, uint32_t size, uint32_t offset) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->UpdateShaderConstant(data, size, offset);
	}
	
	void CmdList::CmdFillBuffer(const SP<RHI::Buffer>& buffer, uint64_t dstOffset, uint64_t size, uint32_t data) const
	{
		NEPTUNE_PROFILE_ZONE
	}
	
	void CmdList::CmdDraw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->IHandle<Unit::RenderPassEncoder>()->Draw(vertexCount, instanceCount, firstVertex, firstInstance);
	}
	
	void CmdList::CmdDrawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->IHandle<Unit::RenderPassEncoder>()->DrawIndexed(indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
	}
	
	void CmdList::CmdDrawIndexedIndirect(const SP<RHI::Buffer>& buffer, uint64_t offset, uint32_t drawCount, uint32_t stride) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->IHandle<Unit::RenderPassEncoder>()->DrawIndexedIndirect(buffer->GetRHIImpl<Buffer>()->Handle(), offset);
	}
	
	void CmdList::CmdDrawIndirect(const SP<RHI::Buffer>& buffer, uint64_t offset, uint32_t drawCount, uint32_t stride) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->IHandle<Unit::RenderPassEncoder>()->DrawIndirect(buffer->GetRHIImpl<Buffer>()->Handle(), offset);
	}
	
	void CmdList::CmdDispatch(uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->IHandle<Unit::ComputePassEncoder>()->DispatchWorkgroups(groupCountX, groupCountY, groupCountZ);
	}
	
	void CmdList::CmdDispatchIndirect(const SP<RHI::Buffer>& buffer, uint64_t offset) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->IHandle<Unit::ComputePassEncoder>()->DispatchWorkgroupsIndirect(buffer->GetRHIImpl<Buffer>()->Handle(), offset);
	}
	
	void CmdList::CmdSetViewport(const glm::uvec2& viewPortSize) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass->IHandle<Unit::RenderPassEncoder>()->SetViewport(0, 0, viewPortSize.x, viewPortSize.y, 0.0f, 1.0f);
		
		m_RenderPass->IHandle<Unit::RenderPassEncoder>()->SetScissor(0, 0, viewPortSize.x, viewPortSize.y);
	}

	void CmdList::CmdBlitImageToSwapChain(const SP<RHI::RenderTarget>& renderTarget) const
	{
		NEPTUNE_PROFILE_ZONE
	}
	
	void CmdList::SetRenderPass(const SP<RHI::RenderPass>& renderPass)
	{
		NEPTUNE_PROFILE_ZONE
		
		m_RenderPass = renderPass->GetRHIImpl<RenderPass>();
	}

	void CmdList::CmdCopyImage(const WGPUTexelCopyTextureInfo& source, const WGPUTexelCopyTextureInfo& destination, const WGPUExtent3D& copySize) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandEncoder->CopyTextureToTexture(source, destination, copySize);
	}
	
	void CmdList::CmdCopyBuffer(WGPUBuffer source, uint64_t sourceOffset, WGPUBuffer destination, uint64_t destinationOffset, uint64_t size) const
	{
		NEPTUNE_PROFILE_ZONE
		
		m_CommandEncoder->CopyBufferToBuffer(source, sourceOffset, destination, destinationOffset, size);
	}

}

#endif
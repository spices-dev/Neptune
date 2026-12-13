/**
* @file SlatePass.cpp.
* @brief The SlatePass Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"
#include "SlatePass.h"
#include "Device/Graphics/Frontend/RHI/Pipeline.h"
#include "Device/Graphics/Frontend/RHI/RenderPass.h"
#include "Device/Graphics/Frontend/RHI/DescriptorList.h"
#include "Device/Graphics/Frontend/RHI/Capability.h"
#include "Device/Graphics/Frontend/RHI/CmdList.h"
#include "World/Scene/Scene.h"
#include "World/Component/Component.h"
#include "Data/Clock.h"
#include "Resource/ResourcePool/ResourcePool.h"

namespace Neptune::Render {

	void SlatePass::OnConstruct()
	{
		NEPTUNE_PROFILE_ZONE

		auto& resourcePool = ResourcePool<RenderTarget>::Instance();
		
		{
			RenderTargetCreateInfo    info{};
			info.format             = TextureFormat::RGBA16_SFLOAT;
			info.domain             = TextureDomain::Texture2D;
			info.width              = m_RTSize.x;
			info.height             = m_RTSize.y;
			info.usage.Set(Graphic::EImageUsage::ColorAttachment);
			info.usage.Set(Graphic::EImageUsage::Sampler);
			info.usage.Set(Graphic::EImageUsage::TransferSrc);

			auto slate = CreateSP<RenderTarget>(info);

			resourcePool.Registry("Slate", slate);
			
			slate->SetName("Slate");
		}
		
		RenderTargetAttachmentInfo                  info{};
		info.loadOp                               = AttachmentOP::Clear;
		info.enableBlend                          = false;
		info.inLayout                             = Graphic::EImageLayout::Undefined;
		info.outLayout                            = Graphic::EImageLayout::Attachment;
		
		m_RenderPass = CreateSP<RHI::RenderPass>();
		m_RenderPass->AddColorAttachment(ResourcePool<RenderTarget>::Instance().Access("Slate")->GetRHIResource(), info);
		m_RenderPass->Build();
	}

	void SlatePass::OnRecord(Scene* scene, RHI::CmdList& cmdList)
	{
		NEPTUNE_PROFILE_ZONE

		auto slateRT = ResourcePool<RenderTarget>::Instance().Access("Slate")->GetRHIResource();
		
		const auto& clock = scene->GetComponent<Component<Data::Clock>>(scene->GetRoot()).GetModel();

		cmdList.SetGraphicCmdList(clock);

		cmdList.SetRenderPass(m_RenderPass);

		cmdList.CmdBeginRenderPass();

		cmdList.CmdExecuteNative([this](void* commandList){ m_OnDelegateDrawSlate.Broadcast(commandList); });

		cmdList.CmdEndRenderPass();
		
		cmdList.CmdBlitImageToSwapChain(slateRT);
	}
}

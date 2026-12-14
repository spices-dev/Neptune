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
		info.outLayout                            = Graphic::EImageLayout::ShaderRead;
		
		m_SlateRenderPass = CreateSP<RHI::RenderPass>();
		m_SlateRenderPass->AddColorAttachment(ResourcePool<RenderTarget>::Instance().Access("Slate")->GetRHIResource(), info);
		m_SlateRenderPass->Build();
		
		m_SurfaceRenderPass = CreateSP<RHI::RenderPass>();
		m_SurfaceRenderPass->AddSwapChainAttachment();
		m_SurfaceRenderPass->Build();
		
		m_SurfaceDescriptorList = CreateSP<RHI::DescriptorList>();
		m_SurfaceDescriptorList->AddShaderConstant(sizeof(uint32_t));
		m_SurfaceDescriptorList->AddUniformTexture(1, 0, ResourcePool<RenderTarget>::Instance().Access("Slate")->GetRHIResource());
		m_SurfaceDescriptorList->CombineSharedLayout();
		m_SurfaceDescriptorList->Build();
		
		m_SurfacePipeline = CreateSP<RHI::Pipeline>();
		m_SurfacePipeline->SetDefault();
		m_SurfacePipeline->SetRenderPass(m_SurfaceRenderPass);
		m_SurfacePipeline->SetDescriptorList(m_SurfaceDescriptorList);
		m_SurfacePipeline->SetCullMode(ECullMode::None);
		
		{
			auto& resourcePool = ResourcePool<Shader>::Instance();

			if (!resourcePool.Has("SlatePassVert"))
			{
				auto s = resourcePool.Load<Shader>("SlatePassVert");

				s->SetStage(ShaderStage::Vertex);
				s->SetSource("Shaders/spv/SlatePass.vert.slang.spv");
			}

			auto shader = resourcePool.Access("SlatePassVert");

			m_SurfacePipeline->AddShader(shader->GetStage(), shader->GetRHIResource());
		}

		{
			auto& resourcePool = ResourcePool<Shader>::Instance();

			if (!resourcePool.Has("SlatePassFrag"))
			{
				auto s = resourcePool.Load<Shader>("SlatePassFrag");

				s->SetStage(ShaderStage::Fragment);
				s->SetSource("Shaders/spv/SlatePass.frag.slang.spv");
			}

			auto shader = resourcePool.Access("SlatePassFrag");

			m_SurfacePipeline->AddShader(shader->GetStage(), shader->GetRHIResource());
		}

		m_SurfacePipeline->BuildGraphicPipeline();
	}

	void SlatePass::OnRecord(Scene* scene, RHI::CmdList& cmdList)
	{
		NEPTUNE_PROFILE_ZONE
		
		const auto& clock = scene->GetComponent<Component<Data::Clock>>(scene->GetRoot()).GetModel();

		{
			cmdList.SetGraphicCmdList(clock);

			cmdList.SetRenderPass(m_SlateRenderPass);

			cmdList.CmdBeginRenderPass();

			cmdList.CmdExecuteNative([this](void* commandList){ m_OnDelegateDrawSlate.Broadcast(commandList); });

			cmdList.CmdEndRenderPass();
		}
		
		{
			m_SurfaceDescriptorList->UpdateUniformTexture(1, 0, ResourcePool<RenderTarget>::Instance().Access("Slate")->GetRHIResource());

			cmdList.SetRenderPass(m_SurfaceRenderPass);

			cmdList.CmdBeginRenderPass();

			cmdList.CmdSetViewport(m_RTSize);

			cmdList.CmdBindPipeline(m_SurfacePipeline);

			cmdList.CmdBindDescriptor(m_SurfaceDescriptorList);

			uint32_t transfer = RHI::Capability().IsSupport(Graphic::EExtension::HDR) ? 1u : 0u;
			
			cmdList.CmdUpdateShaderConstant(&transfer, sizeof(uint32_t), 0);
			
			cmdList.CmdDraw(3, 1, 0, 0);

			cmdList.CmdEndRenderPass();
		}
	}
}

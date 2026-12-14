/**
* @file SlatePass.h.
* @brief The SlatePass Class Definitions.
* @author Spices.
*/

#pragma once
#include "Core/Core.h"
#include "Render/Frontend/RenderDelegate.h"
#include "Pass.h"
#include <glm/vec2.hpp>

namespace Neptune::RHI {

	class RenderPass;
	class Pipeline;
	class DescriptorList;
}

namespace Neptune::Render {

	/**
	* @brief Slate Pass.
	*/
	class SlatePass : public Pass
	{
	public:

		/**
		* @brief Constructor Function.
		*/
		SlatePass() : Pass() {}

		/**
		* @brief Destructor Function.
		*/
		~SlatePass() override = default;

		/**
		* @brief Interface of Construct.
		*/
		void OnConstruct() override;

		/**
		* @brief Interface of Record RHI.
		* 
		* @param[in] scene Scene.
		* @param[in] cmdList RHI::CmdList.
		*/
		void OnRecord(Scene* scene, RHI::CmdList& cmdList) override;

		/**
		* @brief Get RenderPass.
		*
		* @return Returns RenderPass.
		*/
		SP<RHI::RenderPass> GetRenderPass() { return m_SlateRenderPass; }

		/**
		* @brief Set DelegateDrawSlate.
		*
		* @param[in] delegate DelegateDrawSlate.
		*/
		void SetDelegateDrawSlate(const DelegateDrawSlate& delegate) { m_OnDelegateDrawSlate = delegate; }
		
		/**
		* @brief Set this Pass FrameBuffer Attachment Size.
		*
		* @param[in] rtSize FrameBuffer Attachment Size.
		*/
		void SetRTSize(const glm::vec2& rtSize) { m_RTSize = rtSize; }
		
	private:

		SP<RHI::RenderPass>      m_SlateRenderPass;                    // @brief Slate RenderPass
		SP<RHI::RenderPass>      m_SurfaceRenderPass;                  // @brief Surface RenderPass
		SP<RHI::DescriptorList>  m_SurfaceDescriptorList;              // @brief Surface DescriptorList
		SP<RHI::Pipeline>        m_SurfacePipeline;                    // @brief Surface Pipeline
		glm::vec2                m_RTSize{ 100.0f, 100.0f };       // @brief FrameBuffer Attachment Size
		DelegateDrawSlate        m_OnDelegateDrawSlate;                // @brief DelegateDrawSlate
	};
}
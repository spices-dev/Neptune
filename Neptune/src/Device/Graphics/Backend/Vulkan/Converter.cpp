/**
* @file Converter.cpp.
* @brief The Converter Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "Converter.h"
#include "Device/Graphics/Backend/Vulkan/RHI/RenderTarget.h"

namespace Neptune::Vulkan {

	VkFormat ToVkFormat(TextureFormat f)
	{
		NEPTUNE_PROFILE_ZONE

		switch (f)
		{
			case TextureFormat::RGBA8_UNORM:               return VkFormat::VK_FORMAT_R8G8B8A8_UNORM;
			case TextureFormat::RGBA8_UINT:                return VkFormat::VK_FORMAT_R8G8B8A8_UINT;
			case TextureFormat::RGBA16_SFLOAT:             return VkFormat::VK_FORMAT_R16G16B16A16_SFLOAT;
			case TextureFormat::R8_G8B8_2PLANE_420_UNORM:  return VkFormat::VK_FORMAT_G8_B8R8_2PLANE_420_UNORM;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported Texture Format To VkFormat.";
				return VK_FORMAT_R8G8B8A8_UNORM;
			}
		}
	}

	VkImageUsageFlags ToVkImageUsageFlags(const Container::BitSet<Graphic::EImageUsage>& set)
	{
		NEPTUNE_PROFILE_ZONE
		
		using enum Graphic::EImageUsage;
		
		VkImageUsageFlags flag = 0;
		
		if (set.Test(ColorAttachment)) flag |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
		if (set.Test(Sampler))         flag |= VK_IMAGE_USAGE_SAMPLED_BIT;
		if (set.Test(Storage))         flag |= VK_IMAGE_USAGE_STORAGE_BIT;
		if (set.Test(TransferSrc))     flag |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
		if (set.Test(TransferDst))     flag |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
		
		return flag;
	}
	
	VkImageType ToVkImageType(TextureDomain d)
	{
		NEPTUNE_PROFILE_ZONE

		switch (d)
		{
			case TextureDomain::Texture1D:      return VkImageType::VK_IMAGE_TYPE_1D;
			case TextureDomain::Texture1DArray: return VkImageType::VK_IMAGE_TYPE_1D;
			case TextureDomain::Texture2D:      return VkImageType::VK_IMAGE_TYPE_2D;
			case TextureDomain::Texture2DArray: return VkImageType::VK_IMAGE_TYPE_2D;
			case TextureDomain::Texture3D:      return VkImageType::VK_IMAGE_TYPE_3D;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported Texture Domain To VkImageType.";
				return VK_IMAGE_TYPE_1D;
			}
		}
	}

	VkImageViewType ToVkImageViewType(TextureDomain d)
	{
		NEPTUNE_PROFILE_ZONE

		switch (d)
		{
			case TextureDomain::Texture1D:      return VkImageViewType::VK_IMAGE_VIEW_TYPE_1D;
			case TextureDomain::Texture1DArray: return VkImageViewType::VK_IMAGE_VIEW_TYPE_1D_ARRAY;
			case TextureDomain::Texture2D:      return VkImageViewType::VK_IMAGE_VIEW_TYPE_2D;
			case TextureDomain::Texture2DArray: return VkImageViewType::VK_IMAGE_VIEW_TYPE_2D_ARRAY;
			case TextureDomain::Texture3D:      return VkImageViewType::VK_IMAGE_VIEW_TYPE_3D;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported Texture Domain To VkImageViewType.";
				return VK_IMAGE_VIEW_TYPE_2D;
			}
		}
	}

	VkMemoryPropertyFlags ToVkMemoryPropertyFlags(EMemory m)
	{
		NEPTUNE_PROFILE_ZONE

		switch (m)
		{
			case EMemory::Device:    return VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
			case EMemory::Host:      return VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
			case EMemory::Shared:    return VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
			case EMemory::Other:     return VK_MEMORY_PROPERTY_PROTECTED_BIT;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported EMemory To VkMemoryPropertyFlags.";
				return VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
			}
		}
	}

	VmaMemoryUsage ToVmaMemoryUsage(EMemory m)
	{
		NEPTUNE_PROFILE_ZONE

		switch (m)
		{
			case EMemory::Device:    return VMA_MEMORY_USAGE_GPU_ONLY;
			case EMemory::Host:      return VMA_MEMORY_USAGE_CPU_ONLY;
			case EMemory::Shared:    return VMA_MEMORY_USAGE_CPU_TO_GPU;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported EMemory To VmaMemoryUsage.";
				return VMA_MEMORY_USAGE_GPU_ONLY;
			}
		}
	}

	VkCullModeFlags ToVkCullModeFlags(ECullMode c)
	{
		NEPTUNE_PROFILE_ZONE

		switch (c)
		{
			case ECullMode::None:    return VK_CULL_MODE_NONE;
			case ECullMode::Front:   return VK_CULL_MODE_FRONT_BIT;
			case ECullMode::Back:    return VK_CULL_MODE_BACK_BIT;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported ECullMode To VkCullModeFlags.";
				return VK_CULL_MODE_NONE;
			}
		}
	}
	
	VkPrimitiveTopology ToVkPrimitiveTopology(ETopology t)
	{
		NEPTUNE_PROFILE_ZONE

		switch (t)
		{
			case ETopology::TriangleList:     return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
			case ETopology::TriangleStrip:    return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported ETopology To VkCullModeFlags.";
				return VK_PRIMITIVE_TOPOLOGY_MAX_ENUM;
			}
		}
	}

	VkShaderStageFlagBits ToVkShaderStageFlagBits(ShaderStage s)
	{
		NEPTUNE_PROFILE_ZONE

		switch (s)
		{
			case ShaderStage::Vertex:    return VK_SHADER_STAGE_VERTEX_BIT;
			case ShaderStage::Fragment:  return VK_SHADER_STAGE_FRAGMENT_BIT;
			case ShaderStage::Compute:   return VK_SHADER_STAGE_COMPUTE_BIT;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported ShaderStage To VkShaderStageFlagBits.";
				return VK_SHADER_STAGE_VERTEX_BIT;
			}
		}
	}

	VkAttachmentLoadOp ToVkAttachmentLoadOp(AttachmentOP op)
	{
		NEPTUNE_PROFILE_ZONE

		switch (op)
		{
			case AttachmentOP::Clear:    return VK_ATTACHMENT_LOAD_OP_CLEAR;
			case AttachmentOP::Load:     return VK_ATTACHMENT_LOAD_OP_LOAD;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported AttachmentOP To VkAttachmentLoadOp.";
				return VK_ATTACHMENT_LOAD_OP_CLEAR;
			}
		}
	}

	VkImageLayout ToVkImageLayout(Graphic::EImageLayout l)
	{
		NEPTUNE_PROFILE_ZONE

		switch (l)
		{
			case Graphic::EImageLayout::Undefined:           return VK_IMAGE_LAYOUT_UNDEFINED;
			case Graphic::EImageLayout::General:             return VK_IMAGE_LAYOUT_GENERAL;
			case Graphic::EImageLayout::Attachment:          return VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL;
			case Graphic::EImageLayout::ShaderRead:          return VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
			case Graphic::EImageLayout::TransferSrc:         return VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
			case Graphic::EImageLayout::TransferDst:         return VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
			case Graphic::EImageLayout::Present:             return VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported EImageLayout To VkImageLayout.";
				return VK_IMAGE_LAYOUT_UNDEFINED;
			}
		}
	}
	
	VkImageAspectFlags ToVkImageAspectFlags(Graphic::EImageAspect a)
	{
		NEPTUNE_PROFILE_ZONE

		switch (a)
		{
			case Graphic::EImageAspect::Color:          return VK_IMAGE_ASPECT_COLOR_BIT;
			case Graphic::EImageAspect::Depth:          return VK_IMAGE_ASPECT_DEPTH_BIT;
			case Graphic::EImageAspect::Stencil:        return VK_IMAGE_ASPECT_STENCIL_BIT;
			case Graphic::EImageAspect::Plane0:         return VK_IMAGE_ASPECT_PLANE_0_BIT;
			case Graphic::EImageAspect::Plane1:         return VK_IMAGE_ASPECT_PLANE_1_BIT;
			case Graphic::EImageAspect::Plane2:         return VK_IMAGE_ASPECT_PLANE_2_BIT;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported EImageAspect To VkImageAspectFlags.";
				return VK_IMAGE_LAYOUT_UNDEFINED;
			}
		}
	}
	
	VkAccessFlags2 ToVkAccessFlags(const Container::BitSet<Graphic::EPipelineAccess>& set)
	{
		NEPTUNE_PROFILE_ZONE

		using namespace Graphic;

		using enum EPipelineAccess;

		VkAccessFlags2 flag = 0;
		
		if (set.Test(None))                    flag |= VK_ACCESS_2_NONE;
		if (set.Test(ShaderRead))              flag |= VK_ACCESS_2_SHADER_READ_BIT;
		if (set.Test(ShaderWrite))             flag |= VK_ACCESS_2_SHADER_WRITE_BIT;
		if (set.Test(TransferRead))            flag |= VK_ACCESS_2_TRANSFER_READ_BIT;
		if (set.Test(TransferWrite))           flag |= VK_ACCESS_2_TRANSFER_WRITE_BIT;
		if (set.Test(IndirectCommandRead))     flag |= VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;
		if (set.Test(ColorAttachmentWrite))    flag |= VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
		
		return flag;
	}
	
	VkPipelineStageFlags2 ToVkPipelineStageFlags(const Container::BitSet<Graphic::EPipelineStage>& set)
	{
		NEPTUNE_PROFILE_ZONE

		using namespace Graphic;

		using enum EPipelineStage;

		VkPipelineStageFlags2 flag = 0;
		
		if (set.Test(VertexShader))           flag |= VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT;
		if (set.Test(FragmentShader))         flag |= VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
		if (set.Test(ComputeShader))          flag |= VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
		if (set.Test(TopPipeline))            flag |= VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT;
		if (set.Test(BottomPipeline))         flag |= VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
		if (set.Test(Transfer))               flag |= VK_PIPELINE_STAGE_2_TRANSFER_BIT;
		if (set.Test(DrawIndirect))           flag |= VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
		if (set.Test(ColorAttachmentOutput))  flag |= VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
		if (set.Test(Graphic))                flag |= VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
		
		return flag;
	}
	
	VkAccessFlags ToVkAccessFlags(VkAccessFlags2 f)
	{
		NEPTUNE_PROFILE_ZONE

		VkAccessFlags flag = 0;
		
		if (f & VK_ACCESS_2_NONE)                           flag |= VK_ACCESS_NONE;
		if (f & VK_ACCESS_2_SHADER_READ_BIT)                flag |= VK_ACCESS_SHADER_READ_BIT;
		if (f & VK_ACCESS_2_SHADER_WRITE_BIT)               flag |= VK_ACCESS_SHADER_WRITE_BIT;
		if (f & VK_ACCESS_2_TRANSFER_READ_BIT)              flag |= VK_ACCESS_TRANSFER_READ_BIT;
		if (f & VK_ACCESS_2_TRANSFER_WRITE_BIT)             flag |= VK_ACCESS_TRANSFER_WRITE_BIT;
		if (f & VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT)      flag |= VK_ACCESS_INDIRECT_COMMAND_READ_BIT;
		if (f & VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT)     flag |= VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
		
		return flag;
	}
	
	VkPipelineStageFlags ToVkPipelineStageFlags(VkPipelineStageFlags2 f)
	{
		NEPTUNE_PROFILE_ZONE

		VkPipelineStageFlags flag = 0;
		
		if (f & VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT)               flag |= VK_PIPELINE_STAGE_VERTEX_SHADER_BIT;
		if (f & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT)             flag |= VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
		if (f & VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT)              flag |= VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
		if (f & VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT)                 flag |= VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		if (f & VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT)              flag |= VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
		if (f & VK_PIPELINE_STAGE_2_TRANSFER_BIT)                    flag |= VK_PIPELINE_STAGE_TRANSFER_BIT;
		if (f & VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT)               flag |= VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT;
		if (f & VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT)     flag |= VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
		if (f & VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT)                flag |= VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
		
		return flag;
	}

	TextureFormat ToTextureFormat(VkFormat f)
	{
		NEPTUNE_PROFILE_ZONE

		switch (f)
		{
			case VkFormat::VK_FORMAT_R8G8B8A8_UNORM:                  return TextureFormat::RGBA8_UNORM;
			case VkFormat::VK_FORMAT_R8G8B8A8_UINT:                   return TextureFormat::RGBA8_UINT;
			case VkFormat::VK_FORMAT_R16G16B16A16_SFLOAT:             return TextureFormat::RGBA16_SFLOAT;
			case VkFormat::VK_FORMAT_G8_B8R8_2PLANE_420_UNORM:        return TextureFormat::R8_G8B8_2PLANE_420_UNORM;
			default:
			{
				NEPTUNE_LOG_CORE(E) << "Unsupported VkFormat To Texture Format.";
				return TextureFormat::RGBA8_UNORM;
			}
		}
	}
	
	VkBufferUsageFlags ToVkBufferUsageFlags(const Container::BitSet<Graphic::EBufferUsage>& set)
	{
		NEPTUNE_PROFILE_ZONE
		
		using enum Graphic::EBufferUsage;
		
		VkBufferUsageFlags flag = 0;
		
		if (set.Test(None))              flag |= 0;
		if (set.Test(Vertex))            flag |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
		if (set.Test(Index))             flag |= VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
		if (set.Test(Indirect))          flag |= VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT;
		if (set.Test(TransferSrc))       flag |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
		if (set.Test(TransferDst))       flag |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;
		
		return flag;
	}

	VkImageMemoryBarrier2 ToVkImageMemoryBarrier2(const Graphic::ImageBarrierDesc& desc)
	{
		NEPTUNE_PROFILE_ZONE
		
		VkImageMemoryBarrier2                       barrier{};
		barrier.sType                             = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
		barrier.srcAccessMask                     = ToVkAccessFlags(desc.memoryDesc.srcAccess);
		barrier.dstAccessMask                     = ToVkAccessFlags(desc.memoryDesc.dstAccess);
		barrier.srcStageMask                      = ToVkPipelineStageFlags(desc.memoryDesc.srcStage);
		barrier.dstStageMask                      = ToVkPipelineStageFlags(desc.memoryDesc.dstStage);
		barrier.oldLayout                         = ToVkImageLayout(desc.srcLayout);
		barrier.newLayout                         = ToVkImageLayout(desc.dstLayout);
		barrier.image                             = desc.renderTarget ? desc.renderTarget->GetRHIImpl<RenderTarget>()->Handle() : nullptr;
		barrier.subresourceRange.aspectMask       = ToVkImageAspectFlags(desc.aspect);
		barrier.subresourceRange.baseMipLevel     = desc.baseMipLevel;
		barrier.subresourceRange.levelCount       = desc.levelCount;
		barrier.subresourceRange.baseArrayLayer   = desc.baseArrayLayer;
		barrier.subresourceRange.layerCount       = desc.layerCount;
		
		return barrier;
	}

	VkMemoryBarrier2 ToVkMemoryBarrier2(const Graphic::MemoryBarrierDesc& desc)
	{
		NEPTUNE_PROFILE_ZONE
		
		VkMemoryBarrier2                  barrier{};
		barrier.sType                   = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
		barrier.srcAccessMask           = ToVkAccessFlags(desc.srcAccess);
		barrier.dstAccessMask           = ToVkAccessFlags(desc.dstAccess);
		barrier.srcStageMask            = ToVkPipelineStageFlags(desc.srcStage);
		barrier.dstStageMask            = ToVkPipelineStageFlags(desc.dstStage);
		
		return barrier;
	}

	VkImageMemoryBarrier ToVkImageMemoryBarrier(const VkImageMemoryBarrier2& barrier2)
	{
		NEPTUNE_PROFILE_ZONE
		
		VkImageMemoryBarrier              barrier{};
		barrier.sType                   = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
		barrier.srcAccessMask           = ToVkAccessFlags(barrier2.srcAccessMask);
		barrier.dstAccessMask           = ToVkAccessFlags(barrier2.dstAccessMask);
		barrier.srcQueueFamilyIndex     = barrier2.srcQueueFamilyIndex;
		barrier.dstQueueFamilyIndex     = barrier2.dstQueueFamilyIndex;
		barrier.image                   = barrier2.image;
		barrier.subresourceRange        = barrier2.subresourceRange;
		barrier.oldLayout               = barrier2.oldLayout;
		barrier.newLayout               = barrier2.newLayout;
		
		return barrier;
	}

	VkBufferMemoryBarrier ToVkBufferMemoryBarrier(const VkBufferMemoryBarrier2& barrier2)
	{
		NEPTUNE_PROFILE_ZONE
		
		VkBufferMemoryBarrier             barrier{};
		barrier.sType                   = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
		barrier.srcAccessMask           = ToVkAccessFlags(barrier2.srcAccessMask);
		barrier.dstAccessMask           = ToVkAccessFlags(barrier2.dstAccessMask);
		barrier.srcQueueFamilyIndex     = barrier2.srcQueueFamilyIndex;
		barrier.dstQueueFamilyIndex     = barrier2.dstQueueFamilyIndex;
		barrier.buffer                  = barrier2.buffer;
		barrier.offset                  = barrier2.offset;
		barrier.size                    = barrier2.size;
		
		return barrier;
	}

	VkMemoryBarrier ToVkMemoryBarrier(const VkMemoryBarrier2& barrier2)
	{
		NEPTUNE_PROFILE_ZONE
		
		VkMemoryBarrier                   barrier{};
		barrier.sType                   = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
		barrier.srcAccessMask           = ToVkAccessFlags(barrier2.srcAccessMask);
		barrier.dstAccessMask           = ToVkAccessFlags(barrier2.dstAccessMask);
		
		return barrier;
	}
	
	std::string ToString(VkMemoryHeapFlags flag)
	{
		NEPTUNE_PROFILE_ZONE

		switch (flag)
		{
		case VK_MEMORY_HEAP_DEVICE_LOCAL_BIT:
			return "Device Local";
		case VK_MEMORY_HEAP_MULTI_INSTANCE_BIT:        // NOTICE THAT: enum value also represents "VK_MEMORY_HEAP_MULTI_INSTANCE_BIT_KHR"
			return "Multiple Instance";
		default:
			// In case that it does NOT correspond to device local memory
			return "Host Local";
		}
	}
	
	std::string ToString(VkQueueFlagBits bit)
	{
		NEPTUNE_PROFILE_ZONE
		
		switch (bit)
		{
			case VK_QUEUE_GRAPHICS_BIT:                 return "Graphic Queue";
			case VK_QUEUE_COMPUTE_BIT:                  return "Compute Queue";
			case VK_QUEUE_TRANSFER_BIT:                 return "Transfer Queue";
			case VK_QUEUE_SPARSE_BINDING_BIT:           return "Sparse Binding Queue";
			case VK_QUEUE_PROTECTED_BIT:                return "Protected Queue";
			case VK_QUEUE_VIDEO_DECODE_BIT_KHR:         return "Video Decode Queue";
			case VK_QUEUE_VIDEO_ENCODE_BIT_KHR:         return "Video Encode Queue";
			case VK_QUEUE_OPTICAL_FLOW_BIT_NV:          return "Optical Flow Queue";
			case VK_QUEUE_DATA_GRAPH_BIT_ARM:           return "Data Graph Queue";
			default:                                    return "NonNamed";
		}
	}

	std::string ToString(VkPhysicalDeviceType type)
	{
		NEPTUNE_PROFILE_ZONE
		
		switch (type)
		{
			case VK_PHYSICAL_DEVICE_TYPE_OTHER:             return "Other";
			case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:    return "Integrated";
			case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:      return "Discrete";
			case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:       return "Virtual";
			case VK_PHYSICAL_DEVICE_TYPE_CPU:               return "CPU";
			default:                                        return "NonNamed";
		}
	}
}

#endif
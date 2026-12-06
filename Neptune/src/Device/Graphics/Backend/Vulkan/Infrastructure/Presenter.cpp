/**
* @file Presenter.cpp.
* @brief The Presenter Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"

#ifdef NP_GRAPHICS_VULKAN

#include "Presenter.h"
#include "Device.h"
#include "DebugUtilsObject.h"

namespace Neptune::Vulkan {
    
    Presenter::Presenter(Context& context, EInfrastructure e)
        : Infrastructure(context, e)
    {}

    const Unit::ImageView::Handle& Presenter::GetView(EPresenter position) const
    {
        NEPTUNE_PROFILE_ZONE
        
        auto& item = m_SwapChains[static_cast<uint8_t>(position)];
        
        return item->GetView(item->GetImageIndex());
    }

    const Unit::Image::Handle& Presenter::GetImage(EPresenter position) const
    {
        NEPTUNE_PROFILE_ZONE
        
        auto& item = m_SwapChains[static_cast<uint8_t>(position)];
        
        return item->GetImage(item->GetImageIndex());
    }

    void Presenter::Create(EPresenter position, uint32_t count, Unit::SwapChain::Handle handle)
    {
        NEPTUNE_PROFILE_ZONE

        auto item = CreateUP<Resource::SwapChain>(GetContext(), count, handle);

        m_SwapChains[static_cast<uint8_t>(position)] = std::move(item);
    }

    void Presenter::View(const std::function<void(EPresenter position, Resource::SwapChain* item)>& iter) const
    {
        NEPTUNE_PROFILE_ZONE
        
        for (uint8_t i = 0 ; i < m_SwapChains.size(); ++i)
        {
            if (!m_SwapChains[i]) continue;
            
            std::invoke(iter, static_cast<EPresenter>(i), m_SwapChains[i].get());
        }
    }
    
    std::set<EPresenter> Presenter::GetNextImage(uint64_t frameId) const
    {
        NEPTUNE_PROFILE_ZONE
        
        std::set<EPresenter> result;
        
        for (uint8_t i = 0 ; i < m_SwapChains.size(); ++i)
        {
            if (!m_SwapChains[i]) continue;
            
            auto& item = m_SwapChains[i];
            
            if (!item->GetNextImage(item->GetImageSemaphore(frameId % MaxFrameInFlight), item->GetImageIndex()))
            {
                result.insert(static_cast<EPresenter>(i));
            }
        }
        
        return result;
    }

    std::vector<VkSemaphoreSubmitInfo> Presenter::GetWaitInfo(uint64_t frameId) const
    {
        NEPTUNE_PROFILE_ZONE
        
        std::vector<VkSemaphoreSubmitInfo> infos;
        
        for (const auto& item : m_SwapChains)
        {
            if (!item) continue;
            
            VkSemaphoreSubmitInfo                 waitInfo{};
            waitInfo.sType                      = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
            waitInfo.stageMask                  = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT;
            waitInfo.semaphore                  = item->GetImageSemaphore(frameId % MaxFrameInFlight);
			
            infos.emplace_back(waitInfo);
        }
        
        return infos;
    }

    std::vector<VkSemaphoreSubmitInfo> Presenter::GetSignalInfo(uint64_t frameId) const
    {
        NEPTUNE_PROFILE_ZONE
        
        std::vector<VkSemaphoreSubmitInfo> infos;
        
        for (const auto& item : m_SwapChains)
        {
            if (!item) continue;
			
            VkSemaphoreSubmitInfo                  signalInfo{};
            signalInfo.sType                    = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
            signalInfo.stageMask                = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
            signalInfo.semaphore                = item->GetQueueSemaphore(item->GetImageIndex());
            
            infos.emplace_back(signalInfo);
        }
        
        return infos;
    }
    
    std::set<EPresenter> Presenter::Present(VkPresentInfoKHR& info, uint64_t frameId) const
    {
        NEPTUNE_PROFILE_ZONE
        
        std::set<EPresenter> result;
        
        for (uint8_t i = 0 ; i < m_SwapChains.size(); ++i)
        {
            if (!m_SwapChains[i]) continue;
            
            auto& item = m_SwapChains[i];
            
            info.swapchainCount           = 1;
            info.pImageIndices            = &item->GetImageIndex();
            info.waitSemaphoreCount       = 1;
            info.pWaitSemaphores          = &item->GetQueueSemaphore(item->GetImageIndex());
            
            if (!item->Present(info, frameId))
            {
                result.insert(static_cast<EPresenter>(i));
            }
        }
        
        return result;
    }
}

#endif

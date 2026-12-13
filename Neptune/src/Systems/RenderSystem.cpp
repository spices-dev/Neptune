/**
* @file RenderSystem.cpp.
* @brief The RenderSystem Class Implementation.
* @author Spices.
*/

#include "Pchheader.h"
#include "RenderSystem.h"
#include "Render/Frontend/RenderFrontend.h"
#include "World/World/World.h"
#include "Core/Event/EngineEvent.h"
#include "Core/Event/ViewEvent.h"
#include "Core/Event/WindowEvent.h"

namespace Neptune {

    RenderSystem::RenderSystem(SystemManager* manager)
        : System(ESystem::Render, manager)
        , EventListener(EventType::Count)
    {}

    RenderSystem::~RenderSystem() = default;

    void RenderSystem::OnSystemInitialize()
    {
        NEPTUNE_PROFILE_ZONE

#ifdef NP_PLATFORM_ANDROID
        m_RenderFrontend = RenderFrontend::Create(RenderBackendEnum::Vulkan);
#elif defined(NP_PLATFORM_EMSCRIPTEN)
        m_RenderFrontend = RenderFrontend::Create(RenderBackendEnum::WebGPU);
#else
        m_RenderFrontend = RenderFrontend::Create(RenderBackendEnum::Vulkan);
#endif
        
    }

    void RenderSystem::OnSystemShutDown()
    {
        NEPTUNE_PROFILE_ZONE

        m_RenderFrontend->OnShutDown();
    }

    void RenderSystem::Tick()
    {
        NEPTUNE_PROFILE_ZONE

        auto scene = World::Instance().GetScenes().at("main_level").get();

        m_RenderFrontend->BeginFrame(scene);

        m_RenderFrontend->RenderFrame(scene);

        m_RenderFrontend->EndFrame(scene);
    }

    void RenderSystem::OnEvent(Event& event)
    {
        NEPTUNE_PROFILE_ZONE

        EventDispatcher dispatcher(event);

        dispatcher.Dispatch<EngineEvent>(BIND_EVENT_FN(RenderSystem::OnEngineEvent));

        dispatcher.Dispatch<ViewResizeEvent>(BIND_EVENT_FN(RenderSystem::OnViewResizeEvent));

        dispatcher.Dispatch<WindowResizeOverEvent>(BIND_EVENT_FN(RenderSystem::OnWindowResizeOverEvent));
    }

    bool RenderSystem::OnEngineEvent(EngineEvent& e) const
    {
        NEPTUNE_PROFILE_ZONE

        if (e.Has(EngineEventBit::StopTheEngine))
        {
            m_RenderFrontend->Wait();
        }

        return false;
    }

    bool RenderSystem::OnViewResizeEvent(ViewResizeEvent& e) const
    {
        NEPTUNE_PROFILE_ZONE

        m_RenderFrontend->ConstructDefaultPasses({ e.GetWidth(), e.GetHeight() });

        return false;
    }

    bool RenderSystem::OnWindowResizeOverEvent(WindowResizeOverEvent& e) const
    {
        NEPTUNE_PROFILE_ZONE

        m_RenderFrontend->ConstructSlatePass({ e.GetWidth(), e.GetHeight() });

        return false;
    }
}
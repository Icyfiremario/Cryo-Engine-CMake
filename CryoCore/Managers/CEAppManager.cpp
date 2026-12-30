#include "CEAppManager.h"

CryoEngine::Managers::CEAppManager* CryoEngine::Managers::CEAppManager::instance = nullptr;
std::mutex CryoEngine::Managers::CEAppManager::mtx;

CryoEngine::Managers::CEAppManager* CryoEngine::Managers::CEAppManager::getInstance()
{
    if (instance == nullptr)
    {
        std::lock_guard lock(mtx);
        if (instance == nullptr)
        {
            instance = new CEAppManager();
        }
    }

    return instance;
}

CEApp* CryoEngine::Managers::CEAppManager::createApp()
{
    app = std::make_unique<CVKApp>(800, 600, "Vulkan App");
    PLOGI << "Created Vulkan app.";
    return app.get();
}

CEApp* CryoEngine::Managers::CEAppManager::createApp(const API api)
{
    switch (api)
    {
    case VULKAN:
        {
            app = std::make_unique<CVKApp>();
            currentAPI = VULKAN;
            PLOGI << "Created Vulkan app.";
            break;
        }
    case OPENGL:
        {
            app = std::make_unique<CGLApp>();
            currentAPI = OPENGL;
            PLOGI << "Created OpenGL app.";
            break;
        }
#ifdef DIRECTX_AVAILABLE
    case DIRECTX:
        {
            app = std::make_unique<CDXApp>();
            currentAPI = DIRECTX;
            PLOGI << "Created DirectX app.";
            break;
        }
#endif
    default:
        PLOGF << "Invalid API!";
        throw std::invalid_argument("Invalid API!");
    }

    return app.get();
}

CEApp* CryoEngine::Managers::CEAppManager::createApp(int w, int h, const std::string& title)
{
    app = std::make_unique<CVKApp>(w, h, title.c_str());
    currentAPI = VULKAN;
    PLOGI << "Created Vulkan app.";
    return app.get();
}

CEApp* CryoEngine::Managers::CEAppManager::createApp(int w, int h, const std::string& title, const API api)
{
    switch (api)
    {
    case VULKAN:
        {
            app = std::make_unique<CVKApp>(w, h, title.c_str());
            currentAPI = VULKAN;
            PLOGI << "Created vulkan app.";
            break;
        }
    case OPENGL:
        {
            app = std::make_unique<CGLApp>(w, h, title.c_str());
            currentAPI = OPENGL;
            PLOGI << "Created OpenGL app.";
            break;
        }
#ifdef DIRECTX_AVAILABLE
    case DIRECTX:
        {
            app = std::make_unique<CDXApp>(w, h, title.c_str());
            currentAPI = DIRECTX;
            PLOGI << "Created DirectX app.";
            break;
        }
#endif
    default:
        PLOGF << "Invalid API!";
        throw std::invalid_argument("Invalid API!");
    }

    return app.get();
}

CryoEngine::Managers::CEAppManager::~CEAppManager()
{
    app.reset();
}

#ifndef BEAPPMANAGER_H
#define BEAPPMANAGER_H

// STD
#include <mutex>
#include <string>
#include <stdexcept>
#include <memory>

// CryoCore
#include "../CEUtils.h"
#include "../Common/CEApp.h"

// CryoVK
#include "../../CryoVK/CVKApp.h"

// CryoGL
#include "../../CryoGL/CGLApp.h"

#ifdef DIRECTX_AVAILABLE
// CryoDX
#include "../../CryoDX/CDXApp.h"
#endif


namespace CryoEngine::Managers
{
    class CEAppManager
    {

    public:

        CEAppManager(const CEAppManager&) = delete;

        static CEAppManager* getInstance();


        CEApp* createApp();
        /// @brief Creates a Cryo Engine app with the specified API using the default window width, height, and title.
        CEApp* createApp(API api);
        /// @brief Creates a Vulkan Cryo Engine app with the specified width, height, and title.
        CEApp* createApp(int w, int h, const std::string& title);
        ///// @brief Creates a Cryo Engine app using the specified values.
        CEApp* createApp(int w, int h, const std::string& title, API api);

        [[nodiscard]] CEApp* getApp() const { return app.get(); }

    private:

        static CEAppManager* instance;
        static std::mutex mtx;

        std::unique_ptr<CEApp> app;

        CEAppManager() = default;
        ~CEAppManager();
    };
}

#endif // BEAPPMANAGER_H
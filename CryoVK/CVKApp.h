#ifndef BVKAPP_H
#define BVKAPP_H

// STD
#include <chrono>

// CryoCore
#include "../CryoCore/Common/CEApp.h"
#include "../CryoCore/Common/CECamera.h"

// CryoVK
#include "CVKDeviceManager.h"
#include "CVKRenderer.h"
#include "CVKDescriptors.h"
#include "CVKBuffer.h"
#include "CVKFrameInfo.h"
#include "CVKRenderSystem.h"

class CVKApp : public CEApp
{
public:

    CVKApp();
    CVKApp(int width, int height, const char* title);
    ~CVKApp() override;

    void run() override;

private:

    std::unique_ptr<CVKWindow> appWindow = nullptr;
    std::unique_ptr<CVKDeviceManager> deviceManager = nullptr;
    std::unique_ptr<CVKRenderer> appRenderer = nullptr;

    std::unique_ptr<BVKDescriptorPool> globalPool;

    CVKObject::Map appObjects;

    void resetDeviceRenderer();

    void createAppResources();
};


#endif // BVKAPP_H
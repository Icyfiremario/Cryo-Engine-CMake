#ifndef BDXAPP_H
#define BDXAPP_H

// STD
#include <memory>

// CryoCore
#include "../CryoCore/Common/CEApp.h"

// CryoDX
#include "CDXWindow.h"


class CDXApp : public CEApp
{
public:
    CDXApp();
    CDXApp(int width, int height, const char* title);
    ~CDXApp() override;

    void run() override;

private:

    std::unique_ptr<CDXWindow> appWindow = nullptr;
};


#endif // BDXAPP_H

#ifndef BGLAPP_H
#define BGLAPP_H

// STD
#include <memory>

// CryoCore
#include "../CryoCore/Common/CEApp.h"

// CryoGL
#include "CGLWindow.h"
#include "CGLShader.h"

class CGLApp : public CEApp
{
public:

    CGLApp();
    CGLApp(int w, int h, const char* title);
    ~CGLApp() override;

    void run() override;

private:

    std::unique_ptr<CGLWindow> appWindow;
};


#endif //BGLAPP_H

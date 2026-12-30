#include "CDXApp.h"

CDXApp::CDXApp()
{
    appWindow = std::make_unique<CDXWindow>(800, 600, "Cryo DirectX");
}

CDXApp::CDXApp(int width, int height, const char* title)
{
    appWindow = std::make_unique<CDXWindow>(width, height, title);
}

CDXApp::~CDXApp()
{
    appWindow.reset();
}

void CDXApp::run()
{
    while (!appWindow->shouldClose())
    {
        if (glfwGetKey(appWindow->getWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            PLOGI << "Escape key pressed. Closing app...";
            glfwSetWindowShouldClose(appWindow->getWindow(), true);
        }

        glfwPollEvents();
    }
}

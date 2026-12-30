#ifndef BDXWINDOW_H
#define BDXWINDOW_H

// CryoCore
#include "../CryoCore/Common/CEWindow.h"

// CryoDX
#include "stdafx.h"
#include "CDXPipeline.h"

class CDXWindow final : CryoEngine::Common::CEWindow
{
public:

    CDXWindow();
    CDXWindow(int w, int h, const std::string &title);

    [[nodiscard]] bool shouldClose() const override { return glfwWindowShouldClose(m_glfwWindow); }

    [[nodiscard]] GLFWwindow* getWindow() const override { return m_glfwWindow; };

    [[nodiscard]] HWND getHWND() const { return m_hWnd; }
private:

    HWND m_hWnd;
    GLFWwindow* m_glfwWindow = nullptr;

    int width = 600, height = 600;

    std::string title = "DirectX App";

    std::unique_ptr<CDXPipeline> m_pipeline;

    void initWindow() override;
};


#endif // BDXWINDOW_H
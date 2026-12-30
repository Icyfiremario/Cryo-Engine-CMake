#include "CDXWindow.h"

CDXWindow::CDXWindow()
{
    initWindow();
    m_pipeline = std::make_unique<CDXPipeline>();
}

CDXWindow::CDXWindow(const int w, const int h, const std::string& title) : CEWindow(w, h, title), width(w), height(h), title(title)
{
    initWindow();
    m_pipeline = std::make_unique<CDXPipeline>();
}

void CDXWindow::initWindow()
{
    if (!glfwInit())
    {
        PLOGF << "Failed to initialize GLFW.";
        throw std::runtime_error("Failed to initialize GLFW!");
    }

    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    m_glfwWindow = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    glfwSetWindowUserPointer(m_glfwWindow, this);

    m_hWnd = glfwGetWin32Window(m_glfwWindow);

    PLOGI << "Window created.";
}

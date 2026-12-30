#include "CEWindow.h"


CryoEngine::Common::CEWindow::CEWindow() : width(600), height(600)
{
}

CryoEngine::Common::CEWindow::CEWindow(const int w, const int h, std::string title) : width(w), height(h), m_title(std::move(title))
{
}

CryoEngine::Common::CEWindow::~CEWindow()
{
    glfwDestroyWindow(m_window);
    glfwTerminate();

    PLOGI << "Window destroyed.";
}

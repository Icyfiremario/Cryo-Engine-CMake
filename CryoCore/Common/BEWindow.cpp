#include "BEWindow.h"


CryoEngine::Common::BEWindow::BEWindow() : width(600), height(600)
{
}

CryoEngine::Common::BEWindow::BEWindow(const int w, const int h, std::string title) : width(w), height(h), m_title(std::move(title))
{
}

CryoEngine::Common::BEWindow::~BEWindow()
{
    glfwDestroyWindow(m_window);
    glfwTerminate();

    PLOGI << "Window destroyed.";
}

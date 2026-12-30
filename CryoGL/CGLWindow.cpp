#include "CGLWindow.h"

CGLWindow::CGLWindow()
{
    CGLWindow::initWindow();
}

CGLWindow::CGLWindow(const int w, const int h, const char* title) : CEWindow(w, h, title), width(w), height(h), title(title)
{
    CGLWindow::initWindow();
}

void CGLWindow::initWindow()
{
    glfwInit();
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef APPLE
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    m_window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    glfwMakeContextCurrent(m_window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        PLOGI << "Failed to initialize GLAD.";
        throw std::runtime_error("Failed to initialize GLAD!");
    }

    glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(m_window, frameBufferResizedCallBack);

}

void CGLWindow::frameBufferResizedCallBack(GLFWwindow* window, const int width, const int height)
{
    glViewport(0, 0, width, height);
}

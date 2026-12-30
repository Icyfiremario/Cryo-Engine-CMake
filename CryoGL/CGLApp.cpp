#include "CGLApp.h"

CGLApp::CGLApp()
{
    appWindow = std::make_unique<CGLWindow>(800, 600, "OpenGL App");
}

CGLApp::CGLApp(int w, int h, const char* title)
{
    appWindow = std::make_unique<CGLWindow>(w, h, title);
}

CGLApp::~CGLApp()
{
    appWindow.reset();
}

void CGLApp::run()
{
    const CGLShader shader("./shaders/OpenGL/gl_shader.vs", "./shaders/OpenGL/gl_shader.fs");

    while (!appWindow->shouldClose())
    {
        if (glfwGetKey(appWindow->getWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            PLOGI << "Escape key pressed. Closing app...";
            glfwSetWindowShouldClose(appWindow->getWindow(), GLFW_TRUE);
        }

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();

        glfwPollEvents();
        glfwSwapBuffers(appWindow->getWindow());
    }
}

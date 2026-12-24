#include <iostream>
#include <GLFW/glfw3.h>

int main() {
    // 初始化 GLFW；失败时无法创建窗口或使用其窗口管理功能。
    if(!glfwInit()) {
        std::cerr << "glfwInit failed\n";
        return -1;
    }

    // 指定使用 OpenGL 3.3 Core Profile。
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // macOS 要求启用向前兼容模式。
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    // 创建一个 800 x 600 的窗口。
    GLFWwindow* window = glfwCreateWindow(800, 600, "GL Player", nullptr, nullptr);
    if(!window) {
        std::cerr << "glfwCreateWindow failed\n";
        glfwTerminate();
        return -1;
    }

    // 将新窗口设为当前线程的 OpenGL 上下文。
    glfwMakeContextCurrent(window);

    // 输出当前驱动使用的 OpenGL 版本。
    std::cout << "GpenGL:" << glGetString(GL_VERSION) << std::endl;

    // 主循环：持续渲染，直到窗口收到关闭请求。
    while(!glfwWindowShouldClose(window)) {
        // 使用深色背景清除默认帧缓冲区。
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 交换前后缓冲区，并处理窗口、输入等事件。
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 关闭窗口并释放 GLFW 占用的资源。
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

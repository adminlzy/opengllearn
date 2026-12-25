#define GLFW_INCLUDE_GLCOREARB
#include <GLFW/glfw3.h>
#include <OpenGL/gl3.h>
#include <iostream>

const char *vertSrc = R"(
#version 330 core
layout (location = 0) in vec2 aPos;
void main() {
    gl_Position = vec4(aPos, 0.0, 1.0);
}
)";

const char *fragSrc = R"(
#version 330 core
out vec4 FragColor;
void main() {
    FragColor = vec4(1.0, 0.5, 0.2, 1.0);
}
)";

static GLuint compileShader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(s, 512, nullptr, log);
        std::cerr << "Shader compile error:\n" << log << "\n";
    }
    return s;
}

int main()
{
    // 初始化 GLFW；失败时无法创建窗口或使用其窗口管理功能。
    if (!glfwInit())
    {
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
    GLFWwindow *window = glfwCreateWindow(800, 600, "GL Player", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "glfwCreateWindow failed\n";
        glfwTerminate();
        return -1;
    }

    // 将新窗口设为当前线程的 OpenGL 上下文。
    glfwMakeContextCurrent(window);

    // 1. 顶点数据（三个点，共 6 个 float）
    float vertices[] = {
        0.0f, 0.5f,  // 上
        0.5f, -0.5f, // 右下
        -0.5f, -0.5f // 左下
    };

    GLuint VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // 绑定顶点数组对象（VAO）。
    glBindVertexArray(VAO);

    // 绑定顶点缓冲对象（VBO）并将顶点数据复制到缓冲区。
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // 设置顶点属性指针。
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    // 解绑（好习惯）
    glBindVertexArray(0);

    // 输出当前驱动使用的 OpenGL 版本。
    std::cout << "OpenGL:" << glGetString(GL_VERSION) << std::endl;
    std::cout << "VAO/VBO ready, glError=" << glGetError() << "\n";

    GLuint vs = compileShader(GL_VERTEX_SHADER, vertSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragSrc);

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    GLint linked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[512];
        glGetProgramInfoLog(program, 512, nullptr, log);
        std::cerr << "Program link error:\n" << log << "\n";
    }
    glDeleteShader(vs);
    glDeleteShader(fs);

    std::cout << "Shader program ready, glError=" << glGetError() << "\n";

    // 主循环：持续渲染，直到窗口收到关闭请求。
    while (!glfwWindowShouldClose(window))
    {
        // 使用深色背景清除默认帧缓冲区。
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);       // 用哪个 shader
        glBindVertexArray(VAO);      // 用哪份顶点数据
        glDrawArrays(GL_TRIANGLES, 0, 3);  // 画 3 个顶点，组成三角形

        // 交换前后缓冲区，并处理窗口、输入等事件。
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 关闭窗口并释放 GLFW 占用的资源。
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

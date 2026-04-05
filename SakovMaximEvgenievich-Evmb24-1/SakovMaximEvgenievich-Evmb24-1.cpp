#define GLEW_DLL
#define GLFW_DLL

#include <iostream>
#include <fstream>
#include <sstream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Shader {
public:
    GLuint ID;

    Shader(const char* vertexPath, const char* fragmentPath) {

        std::string vertexCode, fragmentCode;
        std::ifstream vFile, fFile;
        vFile.open(vertexPath);
        fFile.open(fragmentPath);

        std::stringstream vStream, fStream;
        vStream << vFile.rdbuf();
        fStream << fFile.rdbuf();

        vFile.close();
        fFile.close();

        vertexCode = vStream.str();
        fragmentCode = fStream.str();
        const char* vCode = vertexCode.c_str();
        const char* fCode = fragmentCode.c_str();

        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs, 1, &vCode, NULL);
        glCompileShader(vs);

        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs, 1, &fCode, NULL);
        glCompileShader(fs);

        ID = glCreateProgram();
        glAttachShader(ID, vs);
        glAttachShader(ID, fs);
        glLinkProgram(ID);
        glDeleteShader(vs);
        glDeleteShader(fs);

    }

    void use() {
        glUseProgram(ID);
    }
    void setVec4(const char* name, float x, float y, float z, float w) {
        glUniform4f(glGetUniformLocation(ID, name), x, y, z, w);
    }
};


int main() {
    GLFWwindow* window;
    if (!glfwInit()) {
        fprintf(stderr, "error: не работает glfw3.\n");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);

    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);


    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(800, 800, "Lab 2- zad 2", NULL, NULL);

    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glViewport(0, 0, 800, 800);
    glewExperimental = GL_TRUE;
    GLenum ret = glewInit();
    if (GLEW_OK != ret) {
        fprintf(stderr, "error: %s\n", glewGetErrorString(ret));
        return 1;
    }
    std::cout << glGetString(GL_VERSION) << std::endl;
    float points[] = {
         0.8f,  0.0f, 0.0f,
         0.7f,  0.25f, 0.0f,
         0.56f, 0.43f, 0.0f,
         0.28f, 0.49f, 0.0f,
         0.0f,  0.5f, 0.0f,
        -0.28f, 0.49f, 0.0f,
        -0.56f, 0.43f, 0.0f,
        -0.7f,  0.25f, 0.0f,
        -0.8f,  0.0f, 0.0f,
        -0.7f, -0.25f, 0.0f,
        -0.56f,-0.43f, 0.0f,
        -0.28f,-0.49f, 0.0f,
         0.0f, -0.5f, 0.0f,
         0.28f,-0.49f, 0.0f,
         0.56f,-0.43f, 0.0f,
         0.7f, -0.25f, 0.0f
    };

    unsigned int indices[] = {
        0, 1, 2,3,4,5,6,7,8,9,10,11,12,13,14,15
    };

    GLuint VAO, VBO, EBO;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    Shader shader("../vertex.glsl", "../fragment.glsl");

    while (!glfwWindowShouldClose(window)) {
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        float timeValue = (float)glfwGetTime();
        float red = (sin(timeValue) + 1.0f) / 2.0f;
        float green = (sin(timeValue + 2.4f) + 1.0f) / 2.0f;
        float blue = (sin(timeValue + 3.0f) + 1.0f) / 2.0f;

        shader.use();
        shader.setVec4("ourColor", red, green, blue, 1.0f);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLE_FAN, 16, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
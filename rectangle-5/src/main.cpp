#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <shader.h>
#include <iostream>
#include <cmath>

using namespace std;

// Function Definitions
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void changeUniform(GLuint shaderProgram, float pulseFactor, int vertexColorLocation);

// Settings
const unsigned int WIDTH = 800;
const unsigned int HEIGHT = 600;
const float PI = 3.14159265358979323846f;
const char* vShader = "assets/vShader.glsl";
const char* fShader = "assets/fShader.glsl";

/*
    0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, 0.0f, 1.27f, 0.0f, 1.0f,
    0.5f,  -0.5f, 0.0f, 1.61f, 1.0f, 0.0f,
    -0.5f,  -0.5f, 0.0f, 2.03f, 0.0f, 0.0f
*/

// Structure: X, Y, Z, Frequency, TextureX, TextureY
GLfloat vertices[] = {
    // Rectangle
    0.5f, 0.5f, 0.0f, 1.0f,
    -0.5f, 0.5f, 0.0f, 1.27f,
    0.5f,  -0.5f, 0.0f, 1.61f,
    -0.5f,  -0.5f, 0.0f, 2.03f
};

GLuint indices[] = {
    0, 2, 3,
    1, 0, 3
};

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "OpenGL Rectangle 2", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        return -1;
    }

    Shader shaderProgram(vShader, fShader);

    // Create the Vertex Buffer Object that stores the vertex data.
    // Create the Vertex Array Object that stores pointers to VBOs.
    // Create the Element Buffer Object that stores the indices to the vertices.
    GLuint VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Tell OpenGL how the vertex data should be interpreted, per attribute. This applies to the currently bound VBO.
    // An attribute can either be position, color, texture coordinantes, etc.. Attributes need to be specified within the shaders.
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0); // Attribute 0 reads positions.
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(3 * sizeof(float))); // Attribute 1 reads frequencies;
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    // Unbind buffers
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        shaderProgram.use();
        shaderProgram.setFloat("uTime", glfwGetTime());
        shaderProgram.setFloat("uOffset", sin(glfwGetTime()));
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    shaderProgram.destroy();

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}

void changeUniform(GLuint shaderProgram, float pulseFactor, int vertexColorLocation) {
    float timeValue = glfwGetTime();
    float color1Value = 0.5f * (cos(timeValue * pulseFactor + 0.0f) + 1.0f);
    float color2Value = 0.5f * (cos(timeValue * pulseFactor + 2.0f * PI / 3.0f) + 1.0f);
    float color3Value = 0.5f * (cos(timeValue * pulseFactor + 4.0f * PI / 3.0f) + 1.0f);
    glUniform4f(vertexColorLocation, color1Value, color2Value, color3Value, 1.0f);
}   
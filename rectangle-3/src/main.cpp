#include <glad/glad.h>
#include <GLFW/glfw3.h>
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

// Structure: X, Y, Z, Frequency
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

// Shaders
const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "layout (location = 1) in float aFreq;\n"
    "uniform float uTime;\n"
    "out vec4 vColor;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos, 1.0);\n"
    "   float p = aFreq;\n"
    "   float c1 = 0.5 * (cos(uTime * p + 0.0) + 1.0);\n"
    "   float c2 = 0.5 * (cos(uTime * p + 2.0 * 3.14159265 / 3.0) + 1.0);\n"
    "   float c3 = 0.5 * (cos(uTime * p + 4.0 * 3.14159265 / 3.0) + 1.0);\n"
    "   vColor = vec4(c1, c2, c3, 1.0);\n"
    "}\n\0";

const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec4 vColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vColor;\n"
    "}\n\0";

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

    // Create the Vertex Shader.
    GLuint vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL); // Attach the shader source code to the created vertex shader.
    glCompileShader(vertexShader); // Compile the shader at run-time.

    // Error-check
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog;
    }

    // Create the Fragment Shader.
    GLuint fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL); // Attach the shader source code to the created fragment shader.
    glCompileShader(fragmentShader); // Compile the shader at run-time.

    // Error-check
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog;
    }

    // Create the Shader Program.
    GLuint shaderProgram;
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Error-check
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog;
    }
    
    // Delete the shaders after they've been linked.
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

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

    // Get the location of the uniform in the vertex shader
    GLuint uTimeLocation = glGetUniformLocation(shaderProgram, "uTime");

    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(shaderProgram);
        glUniform1f(uTimeLocation, glfwGetTime());
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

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

// Time-driven phase-shifted sinusoidal waves RGB color channels modulation
// The phase-shift is done by offsetting each sine by 120 degrees
// C1 Sine = sin(xp)
// C2 Sine = sin(xp + 120 degrees)
// C3 Sine = sin(xp + 240 degrees)
// where x = time value
// where p = pulse factor
void changeUniform(GLuint shaderProgram, float pulseFactor, int vertexColorLocation) {
    float timeValue = glfwGetTime();
    float color1Value = 0.5f * (cos(timeValue * pulseFactor + 0.0f) + 1.0f);
    float color2Value = 0.5f * (cos(timeValue * pulseFactor + 2.0f * PI / 3.0f) + 1.0f);
    float color3Value = 0.5f * (cos(timeValue * pulseFactor + 4.0f * PI / 3.0f) + 1.0f);
    glUniform4f(vertexColorLocation, color1Value, color2Value, color3Value, 1.0f);
}   
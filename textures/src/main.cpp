#include <iostream>
#include <assert.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h> 
#include <shader.hpp>
#include <texture.hpp>
#include <math.h>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window, Shader &shader);

// Settings
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define SCREEN_TITLE "OpenGL 3.3"
#define VERTEX_SHADER_RELATIVE_PATH "shaders/shader.vs"
#define FRAGMENT_SHADER_RELATIVE_PATH "shaders/shader.fs"
#define TEXTURE1_RELATIVE_PATH "assets/container.jpg"
#define TEXTURE2_RELATIVE_PATH "assets/awesomeface.png"

// Structure: Position (Vec3) + Color (Vec3) + Texture Coords (Vec2)
float vertices[] = {
    0.5f, 0.5f, 0.0f,   1.0f, 0.0f, 0.0f,  5.0f, 5.0f, // Top Right
    0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,  5.0f, 0.0f, // Bottom Right
    -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  0.0f, 0.0f, // Bottom Left
    -0.5f, 0.5f, 0.0f,  1.0f, 1.0f, 0.0f,  0.0f, 5.0f  // Top Left
};

GLuint indices[] = {
    0, 1, 3,
    1, 2, 3
};

int main()
{
    // Initialize GLFW
    if (!glfwInit())
    {
        std::cout << "Failed to initialize GLFW..." << std::endl;
        return EXIT_FAILURE;
    }

    // Configure GLFW according to the version of OpenGL we want to use and the profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create a pointer to a GLFWwindow object and name it window
    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_TITLE, NULL, NULL);

    // Error check if the window failed to be properly created (the pointer doesn't store the object)
    if (window == NULL)
    {
        std::cout << "Failed to open GLFW window..." << std::endl;
        return EXIT_FAILURE;
    }

    // Tell GLFW that we're manipulating the window object.
    glfwMakeContextCurrent(window);

    // Whenever the size of the frame buffer is changed, this function will be called.
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Initialize GLAD, loads all OpenGL function pointers.
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD..." << std::endl;
        return EXIT_FAILURE;
    }

    // 0. Copy vertices array into a buffer for OpenGL to utilize. This buffer is called a VBO, how the data inside it is arranged is subsequently described by a VAO.
    // 0.5. Furthermore, the EBO specifies the order in which the vertices should be rendered. The EBO binding is automatically stored inside the VAO.
    GLuint VBO, VAO, EBO;       
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO); 
    glGenBuffers(1, &EBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO); 
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); 
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // 1. Set the vertex attribute pointers for the currently bound buffer. This describes the structure of the data we passed in. These vertex attribute pointers are stored inside the VAO.
    // Position attribute (location = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Color attribute (location = 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    // Texture coordinate attribute (location = 2)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2);

    // 1.5. Unbinds the VAO buffer. The attribute pointers remain stored. It must be rebound at the rendering step.
    glBindVertexArray(0);

    // 2. Construct a shader object.
    Shader shader(VERTEX_SHADER_RELATIVE_PATH, FRAGMENT_SHADER_RELATIVE_PATH);

    // 3. Construct texture objects.
    Texture texture1(TEXTURE1_RELATIVE_PATH, TextureFormat::JPG, false);
    Texture texture2(TEXTURE2_RELATIVE_PATH, TextureFormat::PNG, true);

    // 3.5. Assign texture units to shader samplers.
    shader.use();
    shader.setInt("texture1", 0);
    shader.setInt("texture2", 1);

    // This runs while the window is open, every iteration is called a frame.
    while(!glfwWindowShouldClose(window))
    {
        // Runs the created input function.
        processInput(window, shader);

        // Render.
        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Use the shader program.
        shader.use();

        // Change transparency factor.
        //shader.setFloat("transparencyFactor", (sin(glfwGetTime()) + 1) / 2);

        // Binding a texture before calling glDrawElements will automatically assign the texture to the texture sampler in the fragment shader.
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1.ID);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2.ID);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
        
        // Swap buffers and poll events.
        glfwSwapBuffers(window);
        glfwPollEvents();    
    }

    // Clears all previously allocated GLFW resources.
    glfwTerminate();
    return EXIT_SUCCESS;
}

// Query GLFW whether relevant keys are pressed/released this frame.
void processInput(GLFWwindow* window, Shader& shader) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    } 
    else if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        shader.setFloat("transparencyFactor", shader.getFloat("transparencyFactor") + 0.01);
        if (shader.getFloat("transparencyFactor") > 1.0f) shader.setFloat("transparencyFactor", 1.0f);
    }
    else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        shader.setFloat("transparencyFactor", shader.getFloat("transparencyFactor") - 0.01);
        if (shader.getFloat("transparencyFactor") < 0.0f) shader.setFloat("transparencyFactor", 0.0f);
    }
}

// Make sure the viewport matches the dimensions of the window when it is resized.
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

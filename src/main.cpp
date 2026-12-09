#include "StateMachine.hpp"
#include <iostream>


void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true); 
    }
}

void drawTriangle(unsigned int shaderProgram, unsigned int VAO,
                  size_t nVertices) {
    
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, nVertices);
}

int main(void) {
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
       
    GLFWwindow* window = glfwCreateWindow(
            1280, 800, "Jungian Project", nullptr, nullptr
            );    

    if (!window) {
        std::cerr << "Failed to create GLFW window." << std::endl; 
        glfwTerminate(); 
        return -1;
    }

    glfwMakeContextCurrent(window);
    
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "Failed to initialise GLAD." << std::endl;
        return -1;
    }
   
    float vertices[] = {
        -0.5f, 0.5f, 0.0f,
        0.0f, 0.5f, 0.0f,
        0.0f, 0.0f, 0.0f,

        -0.5f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.0f,
        0.0f, 0.0f, 0.0f
    };
 
    StateMachine stateMachine = StateMachine(vertexShaderSource,
                                             fragmentShaderSource,
                                             vertices,
                                             6);

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); 
        glClear(GL_COLOR_BUFFER_BIT);

        processInput(window); 

        drawTriangle(stateMachine.shaderProgram,
                     stateMachine.VAO,
                     stateMachine.nVertices);
               
        glfwSwapBuffers(window);
        glfwPollEvents(); 
    }

    glfwTerminate();
    return 0;
}

#include "Rendering.hpp"
#include <iostream>



Mesh getRectangleMesh(float* vertices) {
    Mesh mesh = Mesh(vertices, 6);
    return mesh;    
}

/*
    To-Do:
    - Stop creating a new mesh instance for each iteration, as this will
    consume memory from the GPU very rapidly.
    - Instead define a unit square mesh object and scale/transform it for new rectangles.
*/
void drawRectangle(unsigned int shaderProgram, float x, float y, float width, float height) {
    float vertices[] = {
        x, y, 0,                 // top left vertex
        x, y - width, 0,         // bottom left vertex
        x + width, y, 0,         // top right vertex

        x + width, y - width, 0, // bottom right vertex
        x, y - width, 0,         // bottom left vertex
        x + width, y, 0          // top right vertex
    };

    rectangleMesh.draw(shaderProgram);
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
   

    Mesh rectangleMesh = getRectangleMesh(vertices);
 
    Shader shader = Shader("src/vertexShader.glsl", "src/fragmentShader.glsl");
    shader.compileShaders();

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); 
        glClear(GL_COLOR_BUFFER_BIT);
           
        drawRectangle(shader.shaderProgram, 0.5f, 0.5f, 0.3f, 0.3f);

        glfwSwapBuffers(window);
        glfwPollEvents(); 
    }

    glfwTerminate();
    return 0;
}

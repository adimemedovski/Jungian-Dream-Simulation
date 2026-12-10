#include "Rendering.hpp"
#include <iostream>

constexpr float unitSquare[] = {
    -1, 1, 0,
    -1, -1, 0,
    1, -1, 0,

    -1, 1, 0,
    1, 1, 0,
    1, -1, 0
};

/*
    To-Do:
    - Stop creating a new mesh instance for each iteration, as this will
    consume memory from the GPU very rapidly.
    - Instead define a unit square mesh object and scale/transform it for new rectangles.
*/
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


 
    Shader shader = Shader("src/vertexShader.glsl", "src/fragmentShader.glsl");

    float rectangle[18];

    std::copy(std::begin(unitSquare), std::end(unitSquare), std::begin(rectangle));

    Mesh rectangleMesh = Mesh(rectangle, 6);

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f); 
        glClear(GL_COLOR_BUFFER_BIT);

        rectangleMesh.draw(shader.shaderProgram);
        rectangleMesh.initBeforeDraw();       

        glfwSwapBuffers(window);
        glfwPollEvents(); 
    }

    glfwTerminate();
    return 0;
}

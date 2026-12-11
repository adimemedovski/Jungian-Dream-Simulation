#include "Rendering.hpp"
#include <iostream>
#include <math.h>
#include "matrix.hpp"

constexpr float unitSquare[] = {
    -1, 1, 0,
    1, 1, 0,
    -1, -1, 0,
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

    unsigned int indices[] = {
        0, 1, 3,
        0, 2, 3
    };

    Mesh rectangleMesh = Mesh(rectangle, indices, 4, 6);

    while (!glfwWindowShouldClose(window)) {
        float timeValue = glfwGetTime();
        float greenValue = (sin(timeValue) / 2.0f) + 0.5f;
        int vertexColorLocation = glGetUniformLocation(shader.shaderProgram, "ourColor");
        glUniform4f(vertexColorLocation, 0.0f, greenValue, 0.0f, 1.0f);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f); 
        glClear(GL_COLOR_BUFFER_BIT);

        rectangleMesh.draw(shader.shaderProgram);

        glfwSwapBuffers(window);
        glfwPollEvents(); 
    }

    Vec3 a = {3, 2, 3}; 
    Vec3 b = {4, 9, 4};
    Vec3 c = {7, 6, 2};

    Vec3 v = {3, 4, 5};

    Matrix3x3 transform = Matrix3x3(a, b, c);

    transformVector3D(&v, transform);

    std::cerr << "x: " << v.x << std::endl;
    std::cerr << "y: " << v.y << std::endl;
    std::cerr << "z: " << v.z << std::endl;

    glfwTerminate();
    return 0;
}

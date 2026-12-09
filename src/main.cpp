#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cstdint>

const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;

void main() {
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);

}
)";

const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

void main() {
    FragColor = vec4(0.8f, 0.5f, 0.3f, 1.0f);
}    
)";

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true); 
    }
}


struct StateMachine {
    unsigned int VBO;
    unsigned int VAO;
    float* vertices;
    size_t nVertices;
    
    unsigned int shaderProgram;
    
    StateMachine(const char* vertexShaderSource,
                 const char* fragmentShaderSource, float* vertices,
             size_t nVertices) {

        this -> vertices = vertices;
        this -> nVertices = nVertices;

        compileShaders(vertexShaderSource, fragmentShaderSource);
        drawTrianglesState();
    }

    void compileShaders(const char* vertexShaderSource,
                        const char* fragmentShaderSource) {
        
        unsigned int vertexShader;
        vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
        glCompileShader(vertexShader);

        unsigned int fragmentShader;
        fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
        glCompileShader(fragmentShader);
    
        shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, vertexShader);
        glAttachShader(shaderProgram, fragmentShader);
        glLinkProgram(shaderProgram);
        glUseProgram(shaderProgram);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    void drawTrianglesState() {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices) * nVertices * 3, vertices, GL_STATIC_DRAW);    

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*) 0);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }
};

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

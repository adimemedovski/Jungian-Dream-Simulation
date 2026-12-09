#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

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

/*
    To-Do: Decide whether this struct deserves its own file.
*/
struct Shader {
    unsigned int ID;
    unsigned int shaderProgram;

    std::string  vertexShaderCode;
    std::string  fragmentShaderCode;


    Shader(const char* vertexShaderPath, const char* fragmentShaderPath) {
        std::ifstream vertexShaderFile(vertexShaderPath);                 
        std::ifstream fragmentShaderFile(fragmentShaderPath);

        std::ostringstream vShaderBuffer;
        vShaderBuffer << vertexShaderFile.rdbuf();

        std::ostringstream fShaderBuffer;
        fShaderBuffer << fragmentShaderFile.rdbuf();

        vertexShaderCode = vShaderBuffer.str();
        fragmentShaderCode = fShaderBuffer.str();

        compileShaders();
    }

    void compileShaders() {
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
};

/*
    To-Do: Decide whether this is the right abstraction, and whether it belongs in this file.

    I feel like this struct should be called "Mesh", and be structured around managing
    different types of mesh's.

    Note: A mesh is a set of verticies which defines something we wish to render.
*/
struct Mesh {
    unsigned int VBO;
    unsigned int VAO;
    float* vertices;
    size_t nVertices;
    
    Mesh(float* vertices, size_t nVertices) {
        this -> vertices = vertices;
        this -> nVertices = nVertices;
        drawTrianglesState();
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

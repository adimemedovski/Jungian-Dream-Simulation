#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "matrix.hpp"

/*
    This struct loads both the vertex and fragment shaders,
    and creates a corresponding shader program.
*/
struct Shader {
    unsigned int ID;
    unsigned int shaderProgram;

    const char*  vertexShaderCode;
    const char*  fragmentShaderCode;

    Shader(const char* vertexShaderPath, const char* fragmentShaderPath) {
        std::string vertexCode;
        std::string fragmentCode;
        std::ifstream vShaderFile;
        std::ifstream fShaderFile;

        vShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
        fShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);

        try {
            vShaderFile.open(vertexShaderPath);
            fShaderFile.open(fragmentShaderPath);
            std::stringstream vShaderStream;
            std::stringstream fShaderStream;

            vShaderStream << vShaderFile.rdbuf();
            fShaderStream << fShaderFile.rdbuf();

            vShaderFile.close();
            fShaderFile.close();

            vertexCode = vShaderStream.str();
            fragmentCode = fShaderStream.str();

        } catch(std::ifstream::failure e) {
            std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
        }

        vertexShaderCode = vertexCode.c_str();
        fragmentShaderCode = fragmentCode.c_str();

        compileShaders();
    }

    void compileShaders() {
        unsigned int vertexShader;
        vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, &vertexShaderCode, nullptr);
        glCompileShader(vertexShader);

        unsigned int fragmentShader;
        fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, &fragmentShaderCode, nullptr);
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
    This struct stores the vertices of the object we wish to render and draw
    to the screen.
*/
struct Mesh {
    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;
    
    float* vertices;
    size_t nVertices;

    unsigned int* indices;
    size_t nIndices;
    
    Mesh(float* vertices, unsigned int* indices, size_t nVertices, size_t nIndices) {
        this -> vertices = vertices;
        this -> indices = indices;
        this -> nVertices = nVertices;
        this -> nIndices = nIndices;

        initBeforeDraw();
    }

    /*
        Purpose for the below two functions:
            - Being able to retrieve the vertices as vectors
            allows us to perform transformations on each of them.
            - Once these transformations have been performed, we can
            convert them into plain vertices as required by OpenGL
            for processing.

            To-Do:
            - Be able to draw a rotating rectangle.
    */
    void getVerticesAsVectors(Vec3* result) {
        size_t resultIndex = 0;
        Vec3 temp;

        for (size_t i = 0; i < nVertices * 3; i++) {
            temp.x = vertices[i];
            i++;
            temp.y = vertices[i];
            i++;
            temp.z = vertices[i];

            result[resultIndex] = temp;
            resultIndex++;
        }
    }

    void setVerticesFromVectors(Vec3* verticesAsVectors) {
        float* transformedVertices = new float[nVertices * 3];

        size_t verticesIndex = 0;
        for (size_t i = 0; i < nVertices; i++) {
            transformedVertices[i] = verticesAsVectors[verticesIndex].x;
            i++;
            transformedVertices[i] = verticesAsVectors[verticesIndex].y;
            i++;
            transformedVertices[i] = verticesAsVectors[verticesIndex].z;

            verticesIndex++;
        }

        vertices = transformedVertices;
    }

    ~Mesh() {
        /*
            When attempting cleanup, the program gets a sef fault
            at the end of its life-time.

            To-Do: Resolve this. Additionally, add cleanups for the shaders too,
            and everything else that requires one.
        */

        //glDeleteVertexArrays(1, &VAO);
        //glDeleteBuffers(1, &VBO);
        //glDeleteBuffers(1, &EBO);
    }

    /*
        To-Do:
        - Add a destructor which deletes the buffers and free's
        the neccessary memory on the GPU.
    */
    void initBeforeDraw() {
        glGenVertexArrays(1, &VAO);
        glBindVertexArray(VAO);

        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO); // Binding GL_ARRAY_BUFFER to VBO.
        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * nVertices * 3, vertices, GL_STATIC_DRAW); // Allocating memory on the GL_ARRAY_BUFFER.

        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * nIndices, indices, GL_STATIC_DRAW);

        /*
            glVertexAttribPointer describes the layout of the VBO data
            to the GPU.
        */
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*) 0);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }

    void draw(unsigned int shaderProgram) {
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, nIndices, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
};

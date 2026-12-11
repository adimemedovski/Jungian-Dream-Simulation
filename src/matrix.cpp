#include "matrix.hpp"

void transformVector2D(Vec2* v, Matrix2x2 transform) {
    v -> x = transform.matrix[0].x * v -> x +
             transform.matrix[1].x * v -> y;

    v -> y = transform.matrix[0].y * v -> x +
             transform.matrix[1].y * v -> y;
}

void transformVector3D(Vec3* v, Matrix3x3 transform) {
    float x = v -> x;
    float y = v -> y;
    float z = v -> z;
    
    v -> x = transform.matrix[0].x * x +
             transform.matrix[1].x * y +
             transform.matrix[2].x * z; 

    v -> y = transform.matrix[0].y * x +
             transform.matrix[1].y * y +
             transform.matrix[2].y * z; 

    v -> z = transform.matrix[0].z * x +
             transform.matrix[1].z * y +
             transform.matrix[2].z * z; 
}

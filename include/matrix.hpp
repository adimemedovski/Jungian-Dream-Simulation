#include <stddef.h>

struct Vec2 {
    float x;
    float y;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

/*
    Form: [a b], where a, b are the basis vectors.
*/        
struct Matrix2x2 {
    Vec2 matrix[2];

    Matrix2x2() {
        
    }
    
    Matrix2x2(Vec2 a, Vec2 b) {
        matrix[0] = a;
        matrix[1] = b;
    }
};

/*
    Form: [a b c], where a, b, c are the basis vectors.
*/
struct Matrix3x3 {
    Vec3 matrix[3];

    Matrix3x3() {
        
    }
    
    Matrix3x3(Vec3 a, Vec3 b, Vec3 c) {
        matrix[0] = a;
        matrix[1] = b;
        matrix[2] = c;
    }

};

/*
    Takes a 2d vector and applies a transformation
    to it.
*/
void transformVector2D(Vec2* v, Matrix2x2 transform);

/*
    Takes a 3d vector and applies a transformation
    to it.
*/
void transformVector3D(Vec3* v, Matrix3x3 transform);

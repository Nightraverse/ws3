/*
 * transforms.cpp
 *
 * Basic transformation matrices
 * Computer Graphics course
 * Dept of Computing Science, Umea University
 * Niclas Borlin, niclas.borlin@cs.umu.se
 */

#include "transforms.h"
#include <glm/trigonometric.hpp>

// Translation by tx, ty, tz
glm::mat4 translate(float tx, float ty, float tz)
{
    // Start with the identity
    glm::mat4 T = glm::mat4(1.0f);
    at(T, 1, 4) = tx;
    at(T, 2, 4) = ty;
    at(T, 3, 4) = tz;
    return T;
}

// Translation by t
glm::mat4 translate(glm::vec3 t)
{
    return translate(t.x, t.y, t.z);
}

// Non-uniform scaling by sx, sy, sz
glm::mat4 scale(float sx, float sy, float sz)
{
    // Start with the identity
    glm::mat4 S = glm::mat4(1.0f);
    at(S, 1, 1) = sx;
    at(S, 2, 2) = sy;
    at(S, 3, 3) = sz;
    return S;
}   

// Uniform scaling by k
glm::mat4 scale(float k)
{
    std::cout << "k = " << k << std::endl;
    return scale(k, k, k);
}

// Rotate about x by alpha radians
glm::mat4 rotatex(float alpha)
{
    // Start with the identity
    glm::mat4 R = glm::mat4(1.0f);
    float s = sin(alpha);
    float c = cos(alpha);
    at(R, 2, 2) = at(R, 3, 3) = c;
    at(R, 2, 3) = -s;
    at(R, 3, 2) = s;
    return R;
}

// Rotate about y by alpha radians
glm::mat4 rotatey(float alpha)
{
    // Start with the identity
    glm::mat4 R = glm::mat4(1.0f);
    float s = sin(alpha);
    float c = cos(alpha);
    at(R, 1, 1) = at(R, 3, 3) = c;
    at(R, 1, 3) = s;
    at(R, 3, 1) = -s;
    return R;
}

// Rotate about y by alpha radians
glm::mat4 rotatez(float alpha)
{
    // Start with the identity
    glm::mat4 R = glm::mat4(1.0f);
    float s = sin(alpha);
    float c = cos(alpha);
    at(R, 1, 1) = at(R, 2, 2) = c;
    at(R, 1, 2) = -s;
    at(R, 2, 1) = s;
    return R;
}

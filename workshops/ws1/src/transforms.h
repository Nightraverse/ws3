/*
 * transforms.h
 *
 * Basic transformation matrices
 * Computer Graphics course
 * Dept of Computing Science, Umea University
 * Niclas Borlin, niclas.borlin@cs.umu.se
 */

#pragma once
#include "3dstudio.h"

// Translation by tx, ty, tz
glm::mat4 translate(float tx, float ty, float tz);

// Translation by t
glm::mat4 translate(glm::vec3 t);

// Non-uniform scaling by sx, sy, sz
glm::mat4 scale(float sx, float sy, float sz);

// Uniform scaling by k
glm::mat4 scale(float k);

// Rotate about x by alpha radians
glm::mat4 rotatex(float alpha);

// Rotate about y by alpha radians
glm::mat4 rotatey(float alpha);

// Rotate about y by alpha radians
glm::mat4 rotatez(float alpha);

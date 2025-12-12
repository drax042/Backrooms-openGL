#ifndef WALL_H
#define WALL_H

#include <GL/freeglut.h>

// Texture mur utilisée par drawWall (définie ailleurs, par ex. dans main.cpp)
extern GLuint wallTexture;

/**
 * Mur épais aligné aux axes, sans trou.
 * - Si x1 == x2 : mur parallèle à Z
 * - Si z1 == z2 : mur parallèle à X
 */
void drawWall(float x1, float z1,
              float x2, float z2,
              float height,
              float thickness);

#endif

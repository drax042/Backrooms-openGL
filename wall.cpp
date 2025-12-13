#include <GL/freeglut.h>
#include <math.h>
#include "wall.h"

extern GLuint wallTexture;

void drawWall(float x1, float z1,
              float x2, float z2,
              float height,
              float thickness)
{
    glBindTexture(GL_TEXTURE_2D, wallTexture);
    glColor3f(1.0f, 1.0f, 1.0f);

    if (fabsf(x1 - x2) < 0.0001f)
    {
        float xCenter = x1;
        float zMin = fminf(z1, z2);
        float zMax = fmaxf(z1, z2);
        float halfT = thickness * 0.5f;
        float xA = xCenter - halfT;
        float xB = xCenter + halfT;

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xA, 0.0f, zMin);
        glTexCoord2f(0, 1);
        glVertex3f(xA, height, zMin);
        glTexCoord2f(1, 1);
        glVertex3f(xA, height, zMax);
        glTexCoord2f(1, 0);
        glVertex3f(xA, 0.0f, zMax);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xB, 0.0f, zMin);
        glTexCoord2f(0, 1);
        glVertex3f(xB, height, zMin);
        glTexCoord2f(1, 1);
        glVertex3f(xB, height, zMax);
        glTexCoord2f(1, 0);
        glVertex3f(xB, 0.0f, zMax);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xA, height, zMin);
        glTexCoord2f(1, 0);
        glVertex3f(xB, height, zMin);
        glTexCoord2f(1, 1);
        glVertex3f(xB, height, zMax);
        glTexCoord2f(0, 1);
        glVertex3f(xA, height, zMax);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xA, 0.0f, zMin);
        glTexCoord2f(1, 0);
        glVertex3f(xB, 0.0f, zMin);
        glTexCoord2f(1, 1);
        glVertex3f(xB, 0.0f, zMax);
        glTexCoord2f(0, 1);
        glVertex3f(xA, 0.0f, zMax);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xA, 0.0f, zMin);
        glTexCoord2f(0, 1);
        glVertex3f(xA, height, zMin);
        glTexCoord2f(1, 1);
        glVertex3f(xB, height, zMin);
        glTexCoord2f(1, 0);
        glVertex3f(xB, 0.0f, zMin);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xA, 0.0f, zMax);
        glTexCoord2f(0, 1);
        glVertex3f(xA, height, zMax);
        glTexCoord2f(1, 1);
        glVertex3f(xB, height, zMax);
        glTexCoord2f(1, 0);
        glVertex3f(xB, 0.0f, zMax);
        glEnd();
    }
    else if (fabsf(z1 - z2) < 0.0001f)
    {
        float zCenter = z1;
        float xMin = fminf(x1, x2);
        float xMax = fmaxf(x1, x2);
        float halfT = thickness * 0.5f;
        float zA = zCenter - halfT;
        float zB = zCenter + halfT;

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xMin, 0.0f, zA);
        glTexCoord2f(0, 1);
        glVertex3f(xMin, height, zA);
        glTexCoord2f(1, 1);
        glVertex3f(xMax, height, zA);
        glTexCoord2f(1, 0);
        glVertex3f(xMax, 0.0f, zA);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xMin, 0.0f, zB);
        glTexCoord2f(0, 1);
        glVertex3f(xMin, height, zB);
        glTexCoord2f(1, 1);
        glVertex3f(xMax, height, zB);
        glTexCoord2f(1, 0);
        glVertex3f(xMax, 0.0f, zB);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xMin, height, zA);
        glTexCoord2f(1, 0);
        glVertex3f(xMax, height, zA);
        glTexCoord2f(1, 1);
        glVertex3f(xMax, height, zB);
        glTexCoord2f(0, 1);
        glVertex3f(xMin, height, zB);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xMin, 0.0f, zA);
        glTexCoord2f(1, 0);
        glVertex3f(xMax, 0.0f, zA);
        glTexCoord2f(1, 1);
        glVertex3f(xMax, 0.0f, zB);
        glTexCoord2f(0, 1);
        glVertex3f(xMin, 0.0f, zB);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xMin, 0.0f, zA);
        glTexCoord2f(0, 1);
        glVertex3f(xMin, height, zA);
        glTexCoord2f(1, 1);
        glVertex3f(xMin, height, zB);
        glTexCoord2f(1, 0);
        glVertex3f(xMin, 0.0f, zB);
        glEnd();

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3f(xMax, 0.0f, zA);
        glTexCoord2f(0, 1);
        glVertex3f(xMax, height, zA);
        glTexCoord2f(1, 1);
        glVertex3f(xMax, height, zB);
        glTexCoord2f(1, 0);
        glVertex3f(xMax, 0.0f, zB);
        glEnd();
    }
}

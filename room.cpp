#include <GL/freeglut.h>
#include "room.h"
#include "wall.h"

extern GLuint wallTexture;
extern GLuint carpetTexture;
extern GLuint ceilingTexture;

void drawRoomParam(const RoomParams &p)
{
    glColor3f(1.0f, 1.0f, 1.0f);

    float hw = p.halfWidth;
    float hd = p.halfDepth;
    float h = p.height;
    float t = p.thickness;

    // SOL
    glBindTexture(GL_TEXTURE_2D, carpetTexture);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0);
    glVertex3f(-hw, 0.0f, -hd);
    glTexCoord2f(5, 0);
    glVertex3f(hw, 0.0f, -hd);
    glTexCoord2f(5, 5);
    glVertex3f(hw, 0.0f, hd);
    glTexCoord2f(0, 5);
    glVertex3f(-hw, 0.0f, hd);
    glEnd();

    // PLAFOND
    glBindTexture(GL_TEXTURE_2D, ceilingTexture);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0);
    glVertex3f(-hw, h, -hd);
    glTexCoord2f(5, 0);
    glVertex3f(hw, h, -hd);
    glTexCoord2f(5, 5);
    glVertex3f(hw, h, hd);
    glTexCoord2f(0, 5);
    glVertex3f(-hw, h, hd);
    glEnd();

    // NÉONS simples
    glBindTexture(GL_TEXTURE_2D, wallTexture);
    glDisable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 0.9f);
    for (float x = -2.0f; x <= 2.0f; x += 4.0f)
    {
        for (float z = -hd + 2.0f; z <= hd - 2.0f; z += 4.0f)
        {
            glBegin(GL_QUADS);
            glVertex3f(x - 1.0f, h - 0.05f, z - 0.5f);
            glVertex3f(x + 1.0f, h - 0.05f, z - 0.5f);
            glVertex3f(x + 1.0f, h - 0.05f, z + 0.5f);
            glVertex3f(x - 1.0f, h - 0.05f, z + 0.5f);
            glEnd();
        }
    }
    glEnable(GL_TEXTURE_2D);

    auto drawWallTypedZ = [&](float x, WallType type)
    {
        float zMin = -hd, zMax = hd;

        switch (type)
        {
        case WALL_SOLID:
            drawWall(x, zMin, x, zMax, h, t);
            break;

        case WALL_NONE:
            break;

        case WALL_DOOR:
        {
            float doorZMin = -1.5f;
            float doorZMax = 1.5f;
            float doorYMax = 2.2f;

            // murs pleins avant/après, du sol au plafond
            drawWall(x, zMin, x, doorZMin, h, t);
            drawWall(x, doorZMax, x, zMax, h, t);

            // linteau au-dessus de la porte
            glPushMatrix();
            glTranslatef(0.0f, doorYMax, 0.0f);
            drawWall(x, doorZMin, x, doorZMax, h - doorYMax, t);
            glPopMatrix();
        }
        break;

        default:
            // par défaut : mur plein
            drawWall(x, zMin, x, zMax, h, t);
            break;
        }
    };

    auto drawWallTypedX = [&](float z, WallType type)
    {
        float xMin = -hw, xMax = hw;

        switch (type)
        {
        case WALL_SOLID:
            drawWall(xMin, z, xMax, z, h, t);
            break;

        case WALL_NONE:
            break;

        case WALL_DOOR:
        {
            float doorXMin = -1.5f;
            float doorXMax = 1.5f;
            float doorYMax = 2.2f;

            // murs pleins avant/après, du sol au plafond
            drawWall(xMin, z, doorXMin, z, h, t);
            drawWall(doorXMax, z, xMax, z, h, t);

            // linteau au-dessus de la porte
            glPushMatrix();
            glTranslatef(0.0f, doorYMax, 0.0f);
            drawWall(doorXMin, z, doorXMax, z, h - doorYMax, t);
            glPopMatrix();
        }
        break;

        default:
            drawWall(xMin, z, xMax, z, h, t);
            break;
        }
    };

    // MURS
    drawWallTypedZ(-hw, p.left);
    drawWallTypedZ(hw, p.right);
    drawWallTypedX(-hd, p.front);
    drawWallTypedX(hd, p.back);
}

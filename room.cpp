#include <GL/freeglut.h>
#include "room.h"
#include "wall.h"

extern GLuint wallTexture;
extern GLuint carpetTexture;
extern GLuint ceilingTexture;
extern GLuint poolTilesTexture;

void drawRoomParam(const RoomParams &p)
{
    glColor3f(1.0f, 1.0f, 1.0f);

    float hw = p.halfWidth;
    float hd = p.halfDepth;
    float h = p.height;
    float t = p.thickness;

    // SOL
    bool isPoolLike = (p.halfWidth > 15.0f && p.halfDepth > 20.0f && p.height >= 5.0f);

    if (isPoolLike)
        glBindTexture(GL_TEXTURE_2D, poolTilesTexture);
    else
        glBindTexture(GL_TEXTURE_2D, carpetTexture);

    glColor3f(1.0f, 1.0f, 1.0f);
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

void drawBackroomsPillars(float hw, float hd, float h)
{
    glBindTexture(GL_TEXTURE_2D, wallTexture);
    glColor3f(1.0f, 1.0f, 1.0f);

    const float pillarSize = 0.6f; // demi‑largeur ≈ 0.3
    const float ps = pillarSize;

    auto drawPillar = [&](float cx, float cz)
    {
        float x1 = cx - ps, x2 = cx + ps;
        float z1 = cz - ps, z2 = cz + ps;

        glBegin(GL_QUADS);
        // face +X
        glTexCoord2f(0, 0);
        glVertex3f(x2, 0.0f, z1);
        glTexCoord2f(0, 1);
        glVertex3f(x2, h, z1);
        glTexCoord2f(1, 1);
        glVertex3f(x2, h, z2);
        glTexCoord2f(1, 0);
        glVertex3f(x2, 0.0f, z2);

        // face -X
        glTexCoord2f(0, 0);
        glVertex3f(x1, 0.0f, z1);
        glTexCoord2f(0, 1);
        glVertex3f(x1, h, z1);
        glTexCoord2f(1, 1);
        glVertex3f(x1, h, z2);
        glTexCoord2f(1, 0);
        glVertex3f(x1, 0.0f, z2);

        // face +Z
        glTexCoord2f(0, 0);
        glVertex3f(x1, 0.0f, z2);
        glTexCoord2f(0, 1);
        glVertex3f(x1, h, z2);
        glTexCoord2f(1, 1);
        glVertex3f(x2, h, z2);
        glTexCoord2f(1, 0);
        glVertex3f(x2, 0.0f, z2);

        // face -Z
        glTexCoord2f(0, 0);
        glVertex3f(x1, 0.0f, z1);
        glTexCoord2f(0, 1);
        glVertex3f(x1, h, z1);
        glTexCoord2f(1, 1);
        glVertex3f(x2, h, z1);
        glTexCoord2f(1, 0);
        glVertex3f(x2, 0.0f, z1);

        // plafond du pilier
        glTexCoord2f(0, 0);
        glVertex3f(x1, h, z1);
        glTexCoord2f(1, 0);
        glVertex3f(x2, h, z1);
        glTexCoord2f(1, 1);
        glVertex3f(x2, h, z2);
        glTexCoord2f(0, 1);
        glVertex3f(x1, h, z2);
        glEnd();
    };

    // Spawn : 4 piliers légèrement vers l’intérieur, type “open office”
    drawPillar(-hw * 0.4f, -hd * 0.3f);
    drawPillar(hw * 0.4f, -hd * 0.3f);
    drawPillar(-hw * 0.4f, hd * 0.3f);
    drawPillar(hw * 0.4f, hd * 0.3f);
}

void drawCreepyObjectsInPoolRoom()
{
    // Repère : centre de la poolroom à (0,0,0), sol à y = 0.
    glDisable(GL_TEXTURE_2D);

    // === 1) Banc en bois réaliste (pieds + assise + dossier) ===
    glColor3f(0.45f, 0.31f, 0.20f); // bois chaud

    float benchY = 0.35f;
    float benchHalfLen = 1.8f;
    float benchHalfDepth = 0.25f;

    auto drawBenchLeg = [&](float x, float z)
    {
        glPushMatrix();
        glTranslatef(x, benchY * 0.5f, z);
        glScalef(0.15f, benchY, 0.15f);
        glutSolidCube(1.0);
        glPopMatrix();
    };

    float bx = -8.0f, bz = -6.0f; // position globale du banc
    drawBenchLeg(bx - benchHalfLen, bz - benchHalfDepth);
    drawBenchLeg(bx + benchHalfLen, bz - benchHalfDepth);
    drawBenchLeg(bx - benchHalfLen, bz + benchHalfDepth);
    drawBenchLeg(bx + benchHalfLen, bz + benchHalfDepth);

    // Assise
    glPushMatrix();
    glTranslatef(bx, benchY, bz);
    glScalef(benchHalfLen * 2.0f, 0.12f, benchHalfDepth * 2.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Dossier
    glPushMatrix();
    glTranslatef(bx, benchY + 0.6f, bz - benchHalfDepth + 0.07f);
    glScalef(benchHalfLen * 2.0f, 0.9f, 0.12f);
    glutSolidCube(1.0);
    glPopMatrix();

    // === 2) Arbre simple crédible (tronc + feuillage multi-sphères) ===
    // Tronc
    glColor3f(0.32f, 0.22f, 0.12f);
    glPushMatrix();
    glTranslatef(10.0f, 0.0f, -3.0f);
    glRotatef(-90.0f, 1, 0, 0);
    glutSolidCylinder(0.28, 3.2, 16, 4);
    glPopMatrix();

    // Feuillage
    glColor3f(0.12f, 0.32f, 0.18f);
    auto drawLeafBall = [&](float ox, float oy, float oz, float r)
    {
        glPushMatrix();
        glTranslatef(ox, oy, oz);
        glutSolidSphere(r, 16, 16);
        glPopMatrix();
    };

    drawLeafBall(10.0f, 3.5f, -3.0f, 1.2f);
    drawLeafBall(9.2f, 3.2f, -3.4f, 0.9f);
    drawLeafBall(10.8f, 3.3f, -2.6f, 0.9f);
    drawLeafBall(10.0f, 4.1f, -3.0f, 0.8f);

    // === 3) Lampadaire (pied, fût, tête avec casquette) ===
    // Pied
    glColor3f(0.22f, 0.22f, 0.25f);
    glPushMatrix();
    glTranslatef(-12.0f, 0.0f, 5.0f);
    glScalef(0.5f, 0.1f, 0.5f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Fût
    glColor3f(0.55f, 0.55f, 0.58f);
    glPushMatrix();
    glTranslatef(-12.0f, 0.0f, 5.0f);
    glRotatef(-90.0f, 1, 0, 0);
    glutSolidCylinder(0.12, 4.0, 16, 4);
    glPopMatrix();

    // Tête lumineuse + chapeau
    glPushMatrix();
    glTranslatef(-12.0f, 4.2f, 5.0f);
    glColor3f(0.95f, 0.95f, 0.88f);
    glutSolidSphere(0.35, 16, 16);
    glColor3f(0.20f, 0.20f, 0.22f);
    glTranslatef(0.0f, 0.15f, 0.0f);
    glRotatef(-90.0f, 1, 0, 0);
    glutSolidCone(0.6, 0.25, 16, 4);
    glPopMatrix();

    // === 4) Teapot géant sur plateforme ===
    glColor3f(0.18f, 0.18f, 0.20f);
    glPushMatrix();
    glTranslatef(4.0f, 0.15f, 8.0f);
    glScalef(2.4f, 0.3f, 2.4f);
    glutSolidCube(1.0);
    glPopMatrix();

    glColor3f(0.82f, 0.82f, 0.85f);
    glPushMatrix();
    glTranslatef(4.0f, 0.6f, 8.0f);
    glScalef(2.5f, 2.5f, 2.5f);
    glutSolidTeapot(0.5);
    glPopMatrix();

    // === 5) Toboggan réaliste, style aire de jeu liminale ===
    // Escalier arrière (simple rampe + barre latérale)
    glColor3f(0.30f, 0.30f, 0.32f);
    glPushMatrix();
    glTranslatef(-3.0f, 0.0f, 10.0f); // base du toboggan
    // marche inclinée
    glPushMatrix();
    glTranslatef(0.0f, 0.75f, 0.0f);
    glRotatef(-25.0f, 1, 0, 0);
    glScalef(0.5f, 0.1f, 2.5f);
    glutSolidCube(1.0);
    glPopMatrix();

    // barre latérale gauche
    glPushMatrix();
    glTranslatef(-0.3f, 0.75f, 0.0f);
    glRotatef(-25.0f, 1, 0, 0);
    glutSolidCylinder(0.05, 2.5, 12, 2);
    glPopMatrix();

    // barre latérale droite
    glPushMatrix();
    glTranslatef(0.3f, 0.75f, 0.0f);
    glRotatef(-25.0f, 1, 0, 0);
    glutSolidCylinder(0.05, 2.5, 12, 2);
    glPopMatrix();
    glPopMatrix();

    // Plateforme en haut du toboggan
    glColor3f(0.22f, 0.22f, 0.24f);
    glPushMatrix();
    glTranslatef(-3.0f, 1.5f, 10.0f + 2.2f);
    glScalef(1.0f, 0.15f, 1.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Goulotte du toboggan (plan incurvé approximé par deux plans)
    glColor3f(0.25f, 0.35f, 0.80f); // bleu piscine / plastique
    glPushMatrix();
    glTranslatef(-3.0f, 1.4f, 10.0f + 2.7f);
    glRotatef(35.0f, 1, 0, 0); // pente
    glBegin(GL_QUADS);
    // surface centrale
    glVertex3f(-0.4f, 0.0f, 0.0f);
    glVertex3f(0.4f, 0.0f, 0.0f);
    glVertex3f(0.4f, 0.0f, 3.5f);
    glVertex3f(-0.4f, 0.0f, 3.5f);
    glEnd();

    // rebords gauche/droite
    glBegin(GL_QUADS);
    // gauche
    glVertex3f(-0.6f, 0.0f, 0.0f);
    glVertex3f(-0.4f, 0.2f, 0.0f);
    glVertex3f(-0.4f, 0.2f, 3.5f);
    glVertex3f(-0.6f, 0.0f, 3.5f);
    // droite
    glVertex3f(0.4f, 0.2f, 0.0f);
    glVertex3f(0.6f, 0.0f, 0.0f);
    glVertex3f(0.6f, 0.0f, 3.5f);
    glVertex3f(0.4f, 0.2f, 3.5f);
    glEnd();
    glPopMatrix();

    glEnable(GL_TEXTURE_2D);
}

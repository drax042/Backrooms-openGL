#include <GL/freeglut.h>
#include <math.h>
#define STB_IMAGE_IMPLEMENTATION
#include "libs/stb_image.h"
#include "room.h"
#include "wall.h"

GLuint wallTexture = 0;
GLuint carpetTexture = 0;
GLuint ceilingTexture = 0;

float camX = 0.0f;
float camY = 1.0f;
float camZ = 5.0f;
float camYaw = 0.0f;

float lightIntensity = 1.0f;

void idle()
{
    static float t = 0.0f;
    t += 0.003f;
    lightIntensity = 0.9f + 0.1f * sinf(t);
    if (((int)(t * 10)) % 200 == 0)
        lightIntensity = 0.4f;
    glutPostRedisplay();
}

GLuint loadTexture(const char *path)
{
    int w, h, n;
    unsigned char *data = stbi_load(path, &w, &h, &n, 3);
    if (!data)
    {
        printf("Erreur chargement image : %s\n", path);
        return 0;
    }
    GLuint texId;
    glGenTextures(1, &texId);
    glBindTexture(GL_TEXTURE_2D, texId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_image_free(data);
    return texId;
}

void reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (float)w / (float)h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int, int)
{
    const float speed = 0.1f, rotSpeed = 0.05f;
    switch (key)
    {
    case 'z':
        camX += sinf(camYaw) * speed;
        camZ += -cosf(camYaw) * speed;
        break;
    case 's':
        camX -= sinf(camYaw) * speed;
        camZ -= -cosf(camYaw) * speed;
        break;
    case 'q':
        camX += -cosf(camYaw) * speed;
        camZ += -sinf(camYaw) * speed;
        break;
    case 'd':
        camX += cosf(camYaw) * speed;
        camZ += sinf(camYaw) * speed;
        break;
    case 'a':
        camYaw -= rotSpeed;
        break;
    case 'e':
        camYaw += rotSpeed;
        break;
    case 27:
        exit(0);
    }
    glutPostRedisplay();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    GLfloat baseCol[] = {1.0f, 0.95f, 0.7f, 1.0f};
    GLfloat scaled[4];
    for (int i = 0; i < 3; ++i)
        scaled[i] = baseCol[i] * lightIntensity;
    scaled[3] = 1.0f;
    glLightfv(GL_LIGHT0, GL_DIFFUSE, scaled);
    glLightfv(GL_LIGHT0, GL_SPECULAR, scaled);

    float dirX = sinf(camYaw);
    float dirZ = -cosf(camYaw);
    gluLookAt(
        camX, camY, camZ,
        camX + dirX, camY, camZ + dirZ,
        0.0f, 1.0f, 0.0f);

    // Layout simple de 4 rooms (ta V1)
    RoomParams rSpawn{
        5.0f, 10.0f, 3.0f, 0.3f,
        WALL_SOLID, WALL_SOLID,
        WALL_NONE,
        WALL_SOLID};

    RoomParams rFront{
        5.0f, 10.0f, 3.0f, 0.3f,
        WALL_SOLID, WALL_DOOR,
        WALL_DOOR,
        WALL_DOOR};

    RoomParams rRightOfFront{
        5.0f, 10.0f, 3.0f, 0.3f,
        WALL_NONE, WALL_SOLID,
        WALL_SOLID, WALL_SOLID};

    RoomParams rFront2{
        5.0f, 10.0f, 3.0f, 0.3f,
        WALL_DOOR, WALL_SOLID,
        WALL_NONE,
        WALL_DOOR};

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);
    drawRoomParam(rSpawn);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -20.0f);
    drawRoomParam(rFront);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(10.0f, 0.0f, -20.0f);
    drawRoomParam(rRightOfFront);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -40.0f);
    drawRoomParam(rFront2);
    glPopMatrix();

    glutSwapBuffers();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Backrooms - Test");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);

    GLfloat lightPos[] = {0.0f, 2.8f, 0.0f, 1.0f};
    GLfloat globalAmbient[] = {0.1f, 0.1f, 0.1f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

    glEnable(GL_TEXTURE_2D);
    wallTexture = loadTexture("textures/wallpaper_color.png");
    carpetTexture = loadTexture("textures/carpet_color.png");
    ceilingTexture = loadTexture("textures/ceiling_tiles_2_color.png");

    glEnable(GL_FOG);
    GLfloat fogColor[] = {0.15f, 0.14f, 0.12f, 1.0f};
    glFogfv(GL_FOG_COLOR, fogColor);
    glClearColor(0.15f, 0.14f, 0.12f, 1.0f);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    glFogf(GL_FOG_START, 10.0f);
    glFogf(GL_FOG_END, 35.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}

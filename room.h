#ifndef ROOM_H
#define ROOM_H

#include <GL/freeglut.h>
#include "wall.h"

// Textures (définies dans main.cpp)
extern GLuint wallTexture;
extern GLuint carpetTexture;
extern GLuint ceilingTexture;
extern GLuint poolTexture;

enum WallType
{
    WALL_SOLID = 0,
    WALL_DOOR = 1,
    WALL_WINDOW = 2,
    WALL_BROKEN = 3,
    WALL_NONE = 4
};

struct RoomParams
{
    float halfWidth;
    float halfDepth;
    float height;
    float thickness;

    WallType left;
    WallType right;
    WallType front;
    WallType back;
};

void drawRoomParam(const RoomParams &p);
void drawCreepyObjectsInPoolRoom();
void drawBackroomsPillars(float roomHalfWidth, float roomHalfDepth, float roomHeight);

#endif

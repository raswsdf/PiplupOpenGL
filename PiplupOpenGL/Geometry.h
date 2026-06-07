#pragma once

#include <freeglut.h>

void drawEllipsoid(float sx, float sy, float sz, int slices = 48, int stacks = 32);
void drawTexturedEllipsoid(float rx, float ry, float rz, GLuint textureId, int slices = 72, int stacks = 40);
void drawBox(float sx, float sy, float sz);

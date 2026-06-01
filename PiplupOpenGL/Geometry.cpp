#include "Geometry.h"

#include <freeglut.h>

void drawEllipsoid(float sx, float sy, float sz, int slices, int stacks) {
    glPushMatrix();
    glScalef(sx, sy, sz);
    glutSolidSphere(1.0, slices, stacks);
    glPopMatrix();
}

void drawBox(float sx, float sy, float sz) {
    glPushMatrix();
    glScalef(sx, sy, sz);
    glutSolidCube(1.0);
    glPopMatrix();
}

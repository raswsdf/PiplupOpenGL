#include "Geometry.h"

#include <freeglut.h>
#include <cmath>

void drawEllipsoid(float sx, float sy, float sz, int slices, int stacks) {
    glPushMatrix();
    glScalef(sx, sy, sz);
    glutSolidSphere(1.0, slices, stacks);
    glPopMatrix();
}

void drawTexturedEllipsoid(float rx, float ry, float rz, GLuint textureId, int slices, int stacks) {
    if (textureId == 0) {
        drawEllipsoid(rx, ry, rz, slices, stacks);
        return;
    }

    constexpr float PI = 3.141592f;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glColor3f(1.0f, 1.0f, 1.0f);

    // u=0.5가 정면(+Z)을 향하도록 만든 구면 텍스처 매핑
    // u=0 또는 u=1의 이음선은 뒤통수(-Z)
    for (int stack = 0; stack < stacks; ++stack) {
        const float v0 = static_cast<float>(stack) / static_cast<float>(stacks);
        const float v1 = static_cast<float>(stack + 1) / static_cast<float>(stacks);
        const float phi0 = v0 * PI;
        const float phi1 = v1 * PI;

        glBegin(GL_QUAD_STRIP);

        for (int slice = 0; slice <= slices; ++slice) {
            const float u = static_cast<float>(slice) / static_cast<float>(slices);
            const float theta = (u - 0.5f) * 2.0f * PI;

            const float sinPhi0 = std::sin(phi0);
            const float sinPhi1 = std::sin(phi1);

            const float x0 = rx * sinPhi0 * std::sin(theta);
            const float y0 = ry * std::cos(phi0);
            const float z0 = rz * sinPhi0 * std::cos(theta);

            const float x1 = rx * sinPhi1 * std::sin(theta);
            const float y1 = ry * std::cos(phi1);
            const float z1 = rz * sinPhi1 * std::cos(theta);

            // 타원체 표면에서도 조명이 깨지지 않도록 방향 지정
            glNormal3f(x0 / rx, y0 / ry, z0 / rz);
            glTexCoord2f(u, v0);
            glVertex3f(x0, y0, z0);

            glNormal3f(x1 / rx, y1 / ry, z1 / rz);
            glTexCoord2f(u, v1);
            glVertex3f(x1, y1, z1);
        }

        glEnd();
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void drawBox(float sx, float sy, float sz) {
    glPushMatrix();
    glScalef(sx, sy, sz);
    glutSolidCube(1.0);
    glPopMatrix();
}

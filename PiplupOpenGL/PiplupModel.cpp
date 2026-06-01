#include "PiplupModel.h"

#include "Geometry.h"

#include <cmath>

namespace {
constexpr float kHeadCenterY = 0.60f;
constexpr float kHeadRadiusX = 0.82f;
constexpr float kHeadRadiusY = 0.80f;
constexpr float kHeadRadiusZ = 0.74f;

void drawSittingBody() {
    glColor3f(0.48f, 0.78f, 0.88f);

    glPushMatrix();
    glTranslatef(0.0f, -0.62f, 0.0f);
    drawEllipsoid(0.64f, 0.68f, 0.64f);
    glPopMatrix();
}

void drawHead() {
    glColor3f(0.04f, 0.34f, 0.66f);

    glPushMatrix();
    glTranslatef(0.0f, kHeadCenterY, 0.0f);
    drawEllipsoid(kHeadRadiusX, kHeadRadiusY, kHeadRadiusZ);
    glPopMatrix();
}

void drawFaceTexturePanel(GLuint faceTexture) {
    if (faceTexture == 0) {
        return;
    }

    constexpr float panelWidth = 1.12f;
    constexpr float panelHeight = 1.12f;
    constexpr int cols = 40;
    constexpr int rows = 40;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, faceTexture);
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(0.0f, kHeadCenterY, 0.0f);

    for (int row = 0; row < rows; ++row) {
        const float v0 = static_cast<float>(row) / static_cast<float>(rows);
        const float v1 = static_cast<float>(row + 1) / static_cast<float>(rows);

        glBegin(GL_QUAD_STRIP);

        for (int col = 0; col <= cols; ++col) {
            const float u = static_cast<float>(col) / static_cast<float>(cols);

            const float x0 = (u - 0.5f) * panelWidth;
            const float y0 = (v0 - 0.5f) * panelHeight;
            const float x1 = (u - 0.5f) * panelWidth;
            const float y1 = (v1 - 0.5f) * panelHeight;

            const float inside0 = 1.0f - (x0 * x0) / (kHeadRadiusX * kHeadRadiusX)
                                      - (y0 * y0) / (kHeadRadiusY * kHeadRadiusY);
            const float inside1 = 1.0f - (x1 * x1) / (kHeadRadiusX * kHeadRadiusX)
                                      - (y1 * y1) / (kHeadRadiusY * kHeadRadiusY);

            const float z0 = kHeadRadiusZ * std::sqrt(inside0 > 0.0f ? inside0 : 0.0f) + 0.030f;
            const float z1 = kHeadRadiusZ * std::sqrt(inside1 > 0.0f ? inside1 : 0.0f) + 0.030f;

            glTexCoord2f(u, 1.0f - v0);
            glVertex3f(x0, y0, z0);

            glTexCoord2f(u, 1.0f - v1);
            glVertex3f(x1, y1, z1);
        }

        glEnd();
    }

    glPopMatrix();

    glEnable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void drawEyes() {
    glColor3f(0.04f, 0.025f, 0.02f);

    glPushMatrix();
    glTranslatef(-0.34f, 0.61f, 0.790f);
    drawEllipsoid(0.075f, 0.155f, 0.038f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.34f, 0.61f, 0.790f);
    drawEllipsoid(0.075f, 0.155f, 0.038f);
    glPopMatrix();

    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(-0.31f, 0.68f, 0.825f);
    drawEllipsoid(0.023f, 0.045f, 0.012f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.37f, 0.68f, 0.825f);
    drawEllipsoid(0.023f, 0.045f, 0.012f);
    glPopMatrix();
}

void drawBeak() {
    glColor3f(0.98f, 0.82f, 0.08f);
    glPushMatrix();
    glTranslatef(0.0f, 0.49f, 0.865f);
    drawEllipsoid(0.120f, 0.085f, 0.090f);
    glPopMatrix();

    glColor3f(0.95f, 0.68f, 0.04f);
    glPushMatrix();
    glTranslatef(0.0f, 0.430f, 0.840f);
    drawEllipsoid(0.115f, 0.060f, 0.065f);
    glPopMatrix();

    glColor3f(0.55f, 0.32f, 0.03f);
    glPushMatrix();
    glTranslatef(0.0f, 0.465f, 0.915f);
    drawBox(0.155f, 0.011f, 0.008f);
    glPopMatrix();
}

void drawCollar() {
    glColor3f(0.03f, 0.30f, 0.60f);

    glPushMatrix();
    glTranslatef(-0.32f, -0.05f, 0.600f);
    glRotatef(10.0f, 0.0f, 0.0f, 1.0f);
    drawEllipsoid(0.34f, 0.145f, 0.075f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.32f, -0.05f, 0.600f);
    glRotatef(-10.0f, 0.0f, 0.0f, 1.0f);
    drawEllipsoid(0.34f, 0.145f, 0.075f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, -0.10f, 0.625f);
    drawEllipsoid(0.24f, 0.130f, 0.070f);
    glPopMatrix();
}

void drawChestOvals() {
    glColor3f(0.94f, 0.98f, 1.0f);

    glPushMatrix();
    glTranslatef(-0.16f, -0.43f, 0.605f);
    glRotatef(-8.0f, 0.0f, 0.0f, 1.0f);
    drawEllipsoid(0.100f, 0.215f, 0.035f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.16f, -0.43f, 0.605f);
    glRotatef(8.0f, 0.0f, 0.0f, 1.0f);
    drawEllipsoid(0.100f, 0.215f, 0.035f);
    glPopMatrix();
}

void drawOneWing(int side) {
    glColor3f(0.10f, 0.50f, 0.88f);

    glPushMatrix();
    glTranslatef(0.54f * side, -0.36f, -0.02f);
    glRotatef(16.0f * side, 0.0f, 0.0f, 1.0f);
    glRotatef(8.0f * side, 0.0f, 1.0f, 0.0f);
    drawEllipsoid(0.12f, 0.43f, 0.07f);
    glPopMatrix();
}

void drawWings() {
    drawOneWing(-1);
    drawOneWing(1);
}

void drawOneSittingFoot(int side) {
    glColor3f(0.98f, 0.82f, 0.08f);

    glPushMatrix();
    glTranslatef(0.37f * side, -1.10f, 0.60f);
    glRotatef(6.0f * side, 0.0f, 1.0f, 0.0f);
    glRotatef(16.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(-10.0f * side, 0.0f, 0.0f, 1.0f);
    drawEllipsoid(0.215f, 0.325f, 0.125f);
    glPopMatrix();
}

void drawSittingFeet() {
    drawOneSittingFoot(-1);
    drawOneSittingFoot(1);
}

void drawTail() {
    glColor3f(0.03f, 0.30f, 0.60f);

    glPushMatrix();
    glTranslatef(0.0f, -0.62f, -0.55f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    drawEllipsoid(0.14f, 0.22f, 0.075f);
    glPopMatrix();
}
}

void drawPiplup(GLuint faceTexture) {
    drawTail();
    drawWings();
    drawSittingBody();
    drawHead();
    drawFaceTexturePanel(faceTexture);
    drawEyes();
    drawBeak();
    drawCollar();
    drawChestOvals();
    drawSittingFeet();
}

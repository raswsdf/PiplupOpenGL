#include "PiplupModel.h"

#include "Geometry.h"

#include <cmath>

namespace {
    constexpr float kHeadCenterY = 0.54f;
    constexpr float kHeadRadiusX = 0.78f;
    constexpr float kHeadRadiusY = 0.78f;
    constexpr float kHeadRadiusZ = 0.78f;

    constexpr float kBodyCenterY = -0.58f;
    constexpr float kBodyRadiusX = 0.60f; 
    constexpr float kBodyRadiusY = 0.70f;
    constexpr float kBodyRadiusZ = 0.62f;

    void drawBody() {
        glColor3f(0.50f, 0.84f, 0.92f);

        glPushMatrix();
        glTranslatef(0.0f, kBodyCenterY, -0.12f);
        drawEllipsoid(kBodyRadiusX, kBodyRadiusY, kBodyRadiusZ);
        glPopMatrix();
    }

    void drawHead() {
        glColor3f(0.1686f, 0.3882f, 0.7137f);

        glPushMatrix();
        glTranslatef(0.0f, kHeadCenterY, 0.0f);
        drawEllipsoid(kHeadRadiusX, kHeadRadiusY, kHeadRadiusZ);
        glPopMatrix();
    }

    void drawFaceTexturePanel(GLuint faceTexture) {
        if (faceTexture == 0) {
            return;
        }

        constexpr float panelWidth = 1.08f;
        constexpr float panelHeight = 1.05f;
        constexpr int cols = 44;
        constexpr int rows = 44;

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

                const float z0 = kHeadRadiusZ * std::sqrt(inside0 > 0.0f ? inside0 : 0.0f) + 0.034f;
                const float z1 = kHeadRadiusZ * std::sqrt(inside1 > 0.0f ? inside1 : 0.0f) + 0.034f;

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
        glTranslatef(-0.33f, 0.55f, 0.780f);
        drawEllipsoid(0.072f, 0.150f, 0.035f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.33f, 0.55f, 0.780f);
        drawEllipsoid(0.072f, 0.150f, 0.035f);
        glPopMatrix();

        glColor3f(1.0f, 1.0f, 1.0f);

        glPushMatrix();
        glTranslatef(-0.33f, 0.62f, 0.812f);
        drawEllipsoid(0.022f, 0.05f, 0.011f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.33f, 0.62f, 0.812f);
        drawEllipsoid(0.022f, 0.05f, 0.011f);
        glPopMatrix();
    }

    void drawBeak() {
        // ** 부리 모양 수정 봐야 할 듯
        glColor3f(0.98f, 0.78f, 0.10f);

        glPushMatrix();
        glTranslatef(0.0f, 0.43f, 0.875f);
        drawEllipsoid(0.135f, 0.085f, 0.130f);
        glPopMatrix();

        glColor3f(0.98f, 0.78f, 0.10f);
        glPushMatrix();
        glTranslatef(0.0f, 0.378f, 0.838f);
        drawEllipsoid(0.125f, 0.070f, 0.120f);
        glPopMatrix();
    }

    void drawCollar() {
        // 망토 
        glColor3f(0.1686f, 0.3882f, 0.7137f);

        glPushMatrix();
        glTranslatef(-0.29f, -0.12f, 0.545f);
        glRotatef(13.0f, 0.0f, 0.0f, 1.0f);
        drawEllipsoid(0.31f, 0.135f, 0.075f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.29f, -0.12f, 0.545f);
        glRotatef(-13.0f, 0.0f, 0.0f, 1.0f);
        drawEllipsoid(0.31f, 0.135f, 0.075f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, -0.18f, 0.570f);
        drawEllipsoid(0.22f, 0.120f, 0.070f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, -0.25f, -0.45f);
        glRotatef(55.0f, 1.0f, 0.0f, 0.0f);
        drawEllipsoid(0.60f, 0.80f, 0.25f);
        glPopMatrix();
     
    }

    void drawChestOvals() {
        glColor3f(0.95f, 0.99f, 1.0f);

        glPushMatrix();
        glTranslatef(-0.21f, -0.50f, 0.48f);
        drawEllipsoid(0.123f, 0.123f, 0.036f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.21f, -0.50f, 0.48f);
        drawEllipsoid(0.123f, 0.123f, 0.036f);
        glPopMatrix();
    }

    void drawOneWing(int side) {
        glColor3f(0.50f, 0.84f, 0.92f);

        glPushMatrix();
        glTranslatef(0.58f * side, -0.42f, -0.05f);
        glRotatef(40.0f * side, 0.0f, 0.0f, 1.0f);
        glRotatef(1.0f * side, 0.0f, 0.0f, 0.0f);
       

        drawEllipsoid(0.12f, 0.48f, 0.28f);
        glPopMatrix();
    }

    void drawWings() {
        drawOneWing(-1);
        drawOneWing(1);
    }

    void drawOneFoot(int side) {
        glColor3f(0.98f, 0.78f, 0.08f);

        glPushMatrix();
        glTranslatef(0.32f * side, -1.22f, 0.15f);
        glRotatef(15.0f * side, 0.0f, 1.0f, 0.0f);
        glRotatef(-3.0f * side, 0.0f, 0.0f, 1.0f);
        drawEllipsoid(0.12f, 0.10f, 0.24f); 
        glPopMatrix();
    }

    void drawFeet() {
        drawOneFoot(-1);
        drawOneFoot(1);
    }

    void drawTail() {
        glColor3f(0.1686f, 0.3882f, 0.7137f);
        glPushMatrix();
        glTranslatef(-0.10f, -0.48f, -1.10f);
        glRotatef(10.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(55.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(10.0f, 0.0f, 0.0f, 1.0f);
        drawEllipsoid(0.13f, 0.15f, 0.30f);
        glPopMatrix();

        //// 오른쪽 튀어나오는 부분
        glPushMatrix();
        glTranslatef(0.10f, -0.48f, -1.10f);
        glRotatef(10.0f, 0.0f, -1.0f, 0.0f);
        glRotatef(55.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(10.0f, 0.0f, 0.0f, 1.0f);
        drawEllipsoid(0.13f, 0.15f, 0.30f);
        glPopMatrix();
    }
}

void drawPiplup(GLuint faceTexture) {
    drawTail();
    drawWings();
    drawBody();
    drawHead();
    drawFaceTexturePanel(faceTexture);
    drawEyes();
    drawBeak();
    drawCollar();
    drawChestOvals();
    drawFeet();
}

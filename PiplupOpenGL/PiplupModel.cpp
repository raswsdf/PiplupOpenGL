#include "PiplupModel.h"

#include "Geometry.h"

namespace {
    constexpr float kHeadCenterY = 0.54f;
    constexpr float kHeadRadiusX = 0.78f;
    constexpr float kHeadRadiusY = 0.78f;
    constexpr float kHeadRadiusZ = 0.78f;

    constexpr float kBodyCenterY = -0.58f;
    constexpr float kBodyRadiusX = 0.60f; 
    constexpr float kBodyRadiusY = 0.67f;
    constexpr float kBodyRadiusZ = 0.62f;

    void drawBody() { // 몸통
        glColor3f(0.580f, 0.855f, 0.925f);

        glPushMatrix();
        glTranslatef(0.0f, kBodyCenterY, -0.12f);
        drawEllipsoid(kBodyRadiusX, kBodyRadiusY, kBodyRadiusZ);
        glPopMatrix();
    }

    void drawHead(GLuint headTexture) {
        glPushMatrix();
        glTranslatef(0.0f, kHeadCenterY, 0.0f);

        // 머리 전체를 하나의 BMP로 감쌈
        // 텍스처가 없을 때만 기존 파란색 타원체로 대체
        if (headTexture != 0) {
            drawTexturedEllipsoid(kHeadRadiusX, kHeadRadiusY, kHeadRadiusZ, headTexture);
        }
        else {
            glColor3f(0.094f, 0.404f, 0.780f);
            drawEllipsoid(kHeadRadiusX, kHeadRadiusY, kHeadRadiusZ);
        }

        glPopMatrix();
    }

    void drawEyes() {
        glColor3f(0.04f, 0.025f, 0.02f);

        glPushMatrix(); // 왼쪽 눈
        glTranslatef(-0.405f, 0.48f, 0.705f);
        drawEllipsoid(0.088f, 0.175f, 0.018f);
        glPopMatrix();

        glPushMatrix(); // 오른쪽 눈
        glTranslatef(0.405f, 0.48f, 0.705f);
        drawEllipsoid(0.088f, 0.175f, 0.018f);
        glPopMatrix();

        glColor3f(1.0f, 1.0f, 1.0f);

        glPushMatrix(); // 왼쪽 눈 하이라이트
        glTranslatef(-0.395f, 0.55f, 0.725f);
        drawEllipsoid(0.026f, 0.068f, 0.007f);
        glPopMatrix();

        glPushMatrix(); // 오른쪽 눈 하이라이트
        glTranslatef(0.395f, 0.55f, 0.725f);
        drawEllipsoid(0.026f, 0.068f, 0.007f);
        glPopMatrix();
    }

    void drawBeak() {
        // 부리
        glColor3f(0.937f, 0.761f, 0.353f);

        glPushMatrix(); // 위부리
        glTranslatef(0.0f, 0.335f, 0.850f);
        drawEllipsoid(0.165f, 0.130f, 0.145f);
        glPopMatrix();

        glColor3f(0.98f, 0.78f, 0.10f);
        glPushMatrix(); // 아래 부리
        glTranslatef(0.0f, 0.300f, 0.850f);
        drawEllipsoid(0.160f, 0.105f, 0.135f);
        glPopMatrix();
    }

    void drawCollar() {
        // 망토 
        glColor3f(0.141f, 0.443f, 0.835f);

        glPushMatrix();
        glTranslatef(-0.23f, -0.23f, 0.30f);
        glRotatef(-60.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(-15.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(-10.0f, 0.0f, 1.0f, 0.0f);
        drawEllipsoid(0.29f, 0.27f, 0.15f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.23f, -0.23f, 0.30f);
        glRotatef(-65.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(15.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(10.0f, 0.0f, 1.0f, 0.0f);
        drawEllipsoid(0.29f, 0.23f, 0.15f);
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
        glTranslatef(-0.21f, -0.55f, 0.48f);
        drawEllipsoid(0.123f, 0.123f, 0.036f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.21f, -0.55f, 0.48f);
        drawEllipsoid(0.123f, 0.123f, 0.036f);
        glPopMatrix();
    }

    void drawOneWing(int side) {
        glColor3f(0.580f, 0.855f, 0.925f);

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
        glColor3f(0.937f, 0.761f, 0.353f);

        glPushMatrix();
        glTranslatef(0.32f * side, -1.20f, 0.15f);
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
        glColor3f(0.141f, 0.443f, 0.835f);

        glPushMatrix();
        glTranslatef(-0.10f, -0.48f, -1.10f);
        glRotatef(10.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(55.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(10.0f, 0.0f, 0.0f, 1.0f);
        drawEllipsoid(0.13f, 0.15f, 0.30f);
        glPopMatrix();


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
    drawHead(faceTexture);
    drawEyes();
    drawBeak();
    drawCollar();
    drawChestOvals();
    drawFeet();
}

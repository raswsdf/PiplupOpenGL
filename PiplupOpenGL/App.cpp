#include "App.h"

#include "PiplupModel.h"
#include "Texture.h"
#include "resource.h"

#include <freeglut.h>

#include <cstdlib>
#include <cstdio>

namespace {
    float g_rotateX = 10.0f;
    float g_rotateY = -18.0f;
    float g_cameraDistance = 7.2f;

    bool g_isDragging = false;
    int g_lastMouseX = 0;
    int g_lastMouseY = 0;

    GLuint g_faceTexture = 0;

    void setupLighting() {
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

        const GLfloat lightPos[] = { 3.0f, 5.0f, 6.0f, 1.0f };
        const GLfloat ambient[] = { 0.35f, 0.35f, 0.35f, 1.0f };
        const GLfloat diffuse[] = { 0.90f, 0.90f, 0.90f, 1.0f };
        const GLfloat specular[] = { 0.25f, 0.25f, 0.25f, 1.0f };

        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    }
}

void initGL() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    setupLighting();

    glClearColor(0.96f, 0.98f, 1.0f, 1.0f);

    g_faceTexture = loadTextureFromBitmapResource(IDB_PIPLUP_HEAD);
    if (g_faceTexture == 0) {
        std::printf("Warning: bitmap resource IDB_PIPLUP_HEAD was not loaded.\n");
    }
}
void drawBackground() {
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // 하늘 그라데이션
    glBegin(GL_QUADS);
    glColor3f(0.25f, 0.55f, 0.95f);
    glVertex2f(-1, 1);
    glVertex2f(1, 1);
    glColor3f(0.65f, 0.88f, 1.0f);
    glVertex2f(1, 0.1f);
    glVertex2f(-1, 0.1f);
    glEnd();

    // 지평선
    glBegin(GL_QUADS);
    glColor3f(0.65f, 0.88f, 1.0f);
    glVertex2f(-1, 0.1f);
    glVertex2f(1, 0.1f);
    glColor3f(0.8f, 0.95f, 0.8f);
    glVertex2f(1, -0.1f);
    glVertex2f(-1, -0.1f);
    glEnd();

    // 바닥 잔디
    glBegin(GL_QUADS);
    glColor3f(0.45f, 0.80f, 0.25f);
    glVertex2f(-1, -0.1f);
    glVertex2f(1, -0.1f);
    glColor3f(0.25f, 0.60f, 0.10f);
    glVertex2f(1, -1);
    glVertex2f(-1, -1);
    glEnd();

    // 꽃
    const float PI = 3.14159265f;
    float flowerX[] = { -0.8f, -0.5f, -0.2f, 0.1f, 0.4f, 0.7f };
    float flowerY[] = { -0.3f, -0.5f, -0.2f, -0.6f, -0.3f, -0.5f };

    for (int f = 0; f < 6; f++) {
        // 꽃잎 (분홍)
        glColor3f(1.0f, 0.6f, 0.8f);
        for (int p = 0; p < 6; p++) {
            float angle = p * 60.0f * PI / 180.0f;
            float px = flowerX[f] + 0.03f * cos(angle);
            float py = flowerY[f] + 0.03f * sin(angle);
            glBegin(GL_TRIANGLE_FAN);
            glVertex2f(px, py);
            for (int i = 0; i <= 8; i++) {
                float a = i * 2.0f * PI / 8;
                glVertex2f(px + 0.02f * cos(a), py + 0.02f * sin(a));
            }
            glEnd();
        }
        // 꽃 중심 (노랑)
        glColor3f(1.0f, 0.95f, 0.2f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(flowerX[f], flowerY[f]);
        for (int i = 0; i <= 12; i++) {
            float a = i * 2.0f * PI / 12;
            glVertex2f(flowerX[f] + 0.025f * cos(a), flowerY[f] + 0.025f * sin(a));
        }
        glEnd();
    }

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    drawBackground();
    glLoadIdentity();

    gluLookAt(
        0.0, 0.0, g_cameraDistance,
        0.0, -0.10, 0.0,
        0.0, 1.0, 0.0
    );

    glRotatef(g_rotateX, 1.0f, 0.0f, 0.0f);
    glRotatef(g_rotateY, 0.0f, 1.0f, 0.0f);

    glPushMatrix();
    glTranslatef(0.0f, 0.20f, 0.0f);
    drawPiplup(g_faceTexture);
    glPopMatrix();

    glutSwapBuffers();
}

void reshape(int width, int height) {
    if (height == 0) {
        height = 1;
    }

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, static_cast<double>(width) / static_cast<double>(height), 1.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int, int) {
    switch (key) {
    case 'a':
    case 'A':
        g_cameraDistance -= 0.3f;
        if (g_cameraDistance < 3.8f) {
            g_cameraDistance = 3.8f;
        }
        break;

    case 'z':
    case 'Z':
        g_cameraDistance += 0.3f;
        if (g_cameraDistance > 14.0f) {
            g_cameraDistance = 14.0f;
        }
        break;

    case 27:
        std::exit(0);
        break;
    }

    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    if (state == GLUT_DOWN) {
        g_isDragging = true;
        g_lastMouseX = x;
        g_lastMouseY = y;
    }
    else if (state == GLUT_UP) {
        g_isDragging = false;
    }
}

void motion(int x, int y) {
    if (!g_isDragging) {
        return;
    }

    const int dx = x - g_lastMouseX;
    const int dy = y - g_lastMouseY;

    g_rotateY += dx * 0.5f;
    g_rotateX += dy * 0.5f;

    g_lastMouseX = x;
    g_lastMouseY = y;

    glutPostRedisplay();
}
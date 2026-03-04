#include <windows.h>
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>   // For random seed
#include <cmath>    // For sin/cos
#include <string>

#define NUM_LANTERNS 10
#define NUM_CLOUDS 5

int SCREEN_W = 80, SCREEN_H = 40;

// Lantern data
GLfloat lanternX[NUM_LANTERNS];
GLfloat lanternY[NUM_LANTERNS];
GLfloat lanternSpeedY[NUM_LANTERNS];
GLfloat lanternSpeedX[NUM_LANTERNS];
GLfloat lanternR[NUM_LANTERNS];
GLfloat lanternG[NUM_LANTERNS];
GLfloat lanternB[NUM_LANTERNS];

// Cloud data
GLfloat cloudX[NUM_CLOUDS];
GLfloat cloudY[NUM_CLOUDS];
GLfloat cloudSpeed[NUM_CLOUDS];
bool cloudsMoving = true;
bool welcomeVisible = false;

void init(void) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, SCREEN_W, 0, SCREEN_H);
}

void Idle() {
    glutPostRedisplay();
}

void renderBitmapString(float x, float y, void* font, const char* string) {
    const char* c;
    glRasterPos2f(x, y);
    for (c = string; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

void initLanterns() {
    srand((unsigned int)time(0));
    for (int i = 0; i < NUM_LANTERNS; i++) {
        lanternX[i] = rand() % SCREEN_W;
        lanternY[i] = rand() % SCREEN_H;
        lanternSpeedY[i] = 0.005f + ((rand() % 3) * 0.002f);
        lanternSpeedX[i] = ((rand() % 3) - 1) * 0.002f;
        if (lanternSpeedX[i] == 0) lanternSpeedX[i] = 0.001f;

        // Deep & distinct colors
        switch (i % 6) {
            case 0: lanternR[i] = 0.9f; lanternG[i] = 0.1f; lanternB[i] = 0.1f; break; // deep red
            case 1: lanternR[i] = 0.1f; lanternG[i] = 0.6f; lanternB[i] = 0.1f; break; // deep green
            case 2: lanternR[i] = 0.1f; lanternG[i] = 0.2f; lanternB[i] = 0.9f; break; // deep blue
            case 3: lanternR[i] = 0.9f; lanternG[i] = 0.5f; lanternB[i] = 0.1f; break; // orange
            case 4: lanternR[i] = 0.6f; lanternG[i] = 0.1f; lanternB[i] = 0.6f; break; // purple
            case 5: lanternR[i] = 0.0f; lanternG[i] = 0.7f; lanternB[i] = 0.7f; break; // teal
        }
    }
}

void initClouds() {
    for (int i = 0; i < NUM_CLOUDS; i++) {
        cloudX[i] = rand() % SCREEN_W;
        cloudY[i] = 30 + rand() % 10;
        cloudSpeed[i] = 0.05f + ((rand() % 3) * 0.02f);
    }
}

void updateLanterns() {
    for (int i = 0; i < NUM_LANTERNS; i++) {
        lanternY[i] += lanternSpeedY[i];
        lanternX[i] += lanternSpeedX[i];

        // Bounce on top and bottom
        if (lanternY[i] >= SCREEN_H || lanternY[i] <= 0) {
            lanternSpeedY[i] = -lanternSpeedY[i];
        }
        // Bounce on left and right
        if (lanternX[i] >= SCREEN_W || lanternX[i] <= 0) {
            lanternSpeedX[i] = -lanternSpeedX[i];
        }
    }
}

void updateClouds(int value) {
    if (cloudsMoving) {
        for (int i = 0; i < NUM_CLOUDS; i++) {
            cloudX[i] += cloudSpeed[i];
            if (cloudX[i] > SCREEN_W + 5) cloudX[i] = -5;  // wrap around
        }
        glutTimerFunc(30, updateClouds, 0);
    }
}

// Draw oval lantern
void drawLantern(float x, float y, float r, float g, float b) {
    int triangleAmount = 20;
    float radiusX = 0.7f;
    float radiusY = 1.0f;

    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= triangleAmount; i++) {
        float angle = 2.0f * 3.14159f * i / triangleAmount;
        glVertex2f(x + radiusX * std::cos(angle), y + radiusY * std::sin(angle));
    }
    glEnd();
}

// Draw cloud (simple white ellipse)
void drawCloud(float x, float y) {
    int triangleAmount = 20;
    float radiusX = 5.0f;
    float radiusY = 2.0f;

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= triangleAmount; i++) {
        float angle = 2.0f * 3.14159f * i / triangleAmount;
        glVertex2f(x + radiusX * std::cos(angle), y + radiusY * std::sin(angle));
    }
    glEnd();
}

// Draw circle in same style as quads/triangle
void drawCircle(float cx, float cy, float r, float red, float green, float blue) {
    int triangleAmount = 40;
    glBegin(GL_POLYGON);  // polygon style
    glColor3f(red, green, blue);
    for (int i = 0; i <= triangleAmount; i++) {
        float angle = 2.0f * 3.14159f * i / triangleAmount;
        glVertex2f(cx + r * std::cos(angle), cy + r * std::sin(angle));
    }
    glEnd();
}

void display() {
    glClearColor(0.53f, 0.81f, 0.98f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (!welcomeVisible) {
        for (int i = 0; i < NUM_CLOUDS; i++) {
            drawCloud(cloudX[i], cloudY[i]);
        }
        glColor3f(0.2f, 0.2f, 0.2f);
        renderBitmapString(35, 20, GLUT_BITMAP_TIMES_ROMAN_24, "WELCOME");
    } else {
        glColor3f(0.0f, 0.2f, 0.5f);
        renderBitmapString(37, 35, GLUT_BITMAP_TIMES_ROMAN_24, "AIUB");
        glColor3f(0.0f, 0.4f, 0.2f);
        renderBitmapString(30, 30, GLUT_BITMAP_TIMES_ROMAN_24, "MAHFUJUR RAHMAN");
        glColor3f(0.8f, 0.2f, 0.1f);
        renderBitmapString(25, 26, GLUT_BITMAP_TIMES_ROMAN_24, "PROJECT MAGIC SHAPE CATCHER");
        glColor3f(0.3f, 0.2f, 0.0f);
        renderBitmapString(17,20, GLUT_BITMAP_HELVETICA_18, "ID:23-51196-1  NAME:MD.AHOSAN KABIR RONOK");
        renderBitmapString(17,16, GLUT_BITMAP_HELVETICA_18, "ID:22-49742-3  NAME:MD.FARHAD MASUM SHOHAG");
        renderBitmapString(17,12,GLUT_BITMAP_HELVETICA_18, "ID:23-50934-1  NAME:SAZZAD UL HAQUE");
        renderBitmapString(17,8,GLUT_BITMAP_HELVETICA_18, "ID:23-51784-2   NAME:WAKAR ALVEE");



        // Lanterns
        updateLanterns();
        for (int i = 0; i < NUM_LANTERNS; i++) {
            drawLantern(lanternX[i], lanternY[i], lanternR[i], lanternG[i], lanternB[i]);
        }

        // 🌕 Circle
        drawCircle(72.5f, 7.5f, 2.5f, 1.0f, 1.0f, 0.6f); // pale yellow

        // 🟫 Quad (brown)
        glBegin(GL_QUADS);
        glColor3f(0.6f, 0.3f, 0.0f);
        glVertex2f(70.0f, 22.0f);
        glVertex2f(75.0f, 22.0f);
        glVertex2f(75.0f, 17.0f);
        glVertex2f(70.0f, 17.0f);
        glEnd();

        // 🔺 Triangle (red)
        glBegin(GL_TRIANGLES);
        glColor3f(0.9f, 0.1f, 0.1f);
        glVertex2f(72.0f, 35.0f);
        glVertex2f(70.0f, 30.0f);
        glVertex2f(74.0f, 30.0f);
        glEnd();

        // 🔷 Polygon (brown)
        glBegin(GL_POLYGON);
        glColor3f(1.0f, 0.50f, 1.0f);
        glVertex2f(7.0f, 33.0f);
        glVertex2f(10.0f, 35.0f);
        glVertex2f(13.0f, 33.0f);
        glVertex2f(13.0f, 31.0f);
        glVertex2f(10.0f, 29.0f);
        glVertex2f(7.0f, 31.0f);
        glEnd();

                // 🌕 Circle
        drawCircle(10.0f, 7.5f, 2.5f, 1.0f, 0.0f, 1.0f); // pale yellow

    }

    glFlush();
}

void hideClouds(int value) {
    cloudsMoving = false;
    welcomeVisible = true;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(1000, 500);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("Front Page");

    init();
    initLanterns();
    initClouds();

    glutDisplayFunc(display);
    glutIdleFunc(Idle);
    glutTimerFunc(30, updateClouds, 0);
    glutTimerFunc(2000, hideClouds, 0);

    glutMainLoop();
    return 0;
}

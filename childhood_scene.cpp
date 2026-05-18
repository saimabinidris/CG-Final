#include <GL/glut.h>
#include <cmath>
#include <cstring>
//hi
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- Animation state ---
float sunY      = 520.0f;
bool  sunDone   = false;
float ballX     = 540.0f;
float ballDir   = 1.0f;
float cloudOff1 = 0.0f;
float cloudOff2 = 180.0f;
float cloudOff3 = 100.0f;  // third cloud, starts visible in upper-right sky

// ---------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------
void drawRect(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
        glVertex2f(x1, y1); glVertex2f(x2, y1);
        glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void drawCircle(float cx, float cy, float r, int seg = 64) {
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= seg; ++i) {
            float a = (float)i / seg * 2.0f * (float)M_PI;
            glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
        }
    glEnd();
}

void drawEllipse(float cx, float cy, float rx, float ry, int seg = 64) {
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= seg; ++i) {
            float a = (float)i / seg * 2.0f * (float)M_PI;
            glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
        }
    glEnd();
}

void drawText(float x, float y, const char* str, void* font = GLUT_BITMAP_TIMES_ROMAN_24) {
    glRasterPos2f(x, y);
    for (const char* c = str; *c; ++c)
        glutBitmapCharacter(font, *c);
}

// ---------------------------------------------------------------
// Scene drawing — 20 features
// ---------------------------------------------------------------
void drawScene() {

    // Feature 1 — Sky background (light blue rectangle)
    glColor3f(0.53f, 0.81f, 0.98f);
    drawRect(0, 150, 800, 600);

    // Feature 2 — Ground (green rectangle)
    glColor3f(0.13f, 0.55f, 0.13f);
    drawRect(0, 0, 800, 150);

    // Mountains — 2 rows filling the full background width
    // Back row: lighter, shorter, 6 mountains across full width
    glColor3f(0.16f, 0.52f, 0.16f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-30, 150); glVertex2f( 55, 268); glVertex2f(140, 150);
        glVertex2f(105, 150); glVertex2f(195, 282); glVertex2f(288, 150);
        glVertex2f(252, 150); glVertex2f(345, 278); glVertex2f(440, 150);
        glVertex2f(405, 150); glVertex2f(495, 272); glVertex2f(590, 150);
        glVertex2f(555, 150); glVertex2f(645, 276); glVertex2f(738, 150);
        glVertex2f(705, 150); glVertex2f(790, 270); glVertex2f(875, 150);
    glEnd();
    // Front row: darker, taller, 5 mountains
    glColor3f(0.06f, 0.37f, 0.08f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-40, 150); glVertex2f( 82, 358); glVertex2f(218, 150);
        glVertex2f(168, 150); glVertex2f(295, 374); glVertex2f(432, 150);
        glVertex2f(388, 150); glVertex2f(512, 392); glVertex2f(648, 150);
        glVertex2f(508, 150); glVertex2f(630, 376); glVertex2f(756, 150);
        glVertex2f(638, 150); glVertex2f(742, 352); glVertex2f(852, 150);
    glEnd();

    // Feature 3 & 4 — Sun rays then filled circle + rising animation
    glColor3f(0.95f, 0.72f, 0.0f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
    for (int i = 0; i < 8; ++i) {
        float a = i * (float)M_PI / 4.0f;
        glVertex2f(370.0f + 42.0f * cosf(a), sunY + 42.0f * sinf(a));
        glVertex2f(370.0f + 58.0f * cosf(a), sunY + 58.0f * sinf(a));
    }
    glEnd();
    glLineWidth(1.0f);
    glColor3f(1.0f, 0.80f, 0.0f);
    drawCircle(370.0f, sunY, 32);

    // Feature 18 — Clouds (white ellipses, three clouds, all animated)
    glColor3f(1.0f, 1.0f, 1.0f);
    // Cloud 1
    drawEllipse(130 + cloudOff1, 510, 38, 22);
    drawEllipse(168 + cloudOff1, 518, 45, 26);
    drawEllipse(208 + cloudOff1, 510, 38, 22);
    // Cloud 2
    drawEllipse(415 + cloudOff2, 538, 34, 20);
    drawEllipse(450 + cloudOff2, 546, 42, 24);
    drawEllipse(487 + cloudOff2, 538, 34, 20);
    // Cloud 3 — slightly lower in the sky, smaller, different speed
    drawEllipse(560 + cloudOff3, 493, 30, 17);
    drawEllipse(592 + cloudOff3, 500, 37, 21);
    drawEllipse(626 + cloudOff3, 493, 30, 17);

    // Feature 19 — Birds (V-shapes made of GL_LINES)
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(255, 490); glVertex2f(265, 497);
        glVertex2f(265, 497); glVertex2f(275, 490);
        glVertex2f(305, 478); glVertex2f(315, 485);
        glVertex2f(315, 485); glVertex2f(325, 478);
        glVertex2f(280, 463); glVertex2f(288, 469);
        glVertex2f(288, 469); glVertex2f(296, 463);
    glEnd();
    glLineWidth(1.0f);

    // Feature 10 — Tree trunk, scaled proportionally with shorter house
    glColor3f(0.55f, 0.27f, 0.07f);
    drawRect(155, 150, 183, 240);

    // Feature 11 — Tree leaves, scaled to match trunk
    glColor3f(0.0f, 0.50f, 0.08f);
    drawCircle(169, 262, 30);
    glColor3f(0.0f, 0.55f, 0.10f);
    drawCircle(148, 244, 25);
    glColor3f(0.0f, 0.45f, 0.06f);
    drawCircle(193, 241, 25);

    // Feature 5 — House base (cream/beige rectangle, reduced height)
    glColor3f(0.96f, 0.92f, 0.80f);
    drawRect(220, 150, 560, 305);

    // Feature 6 — House roof (steep brick-red triangle, proportionally shorter)
    glColor3f(0.72f, 0.18f, 0.13f);
    glBegin(GL_TRIANGLES);
        glVertex2f(200, 305);
        glVertex2f(580, 305);
        glVertex2f(390, 390);
    glEnd();

    // Chimney on left roof slope
    glColor3f(0.50f, 0.22f, 0.06f);
    drawRect(248, 320, 283, 375);
    glColor3f(0.38f, 0.16f, 0.04f);
    drawRect(240, 367, 291, 379);  // chimney cap

    // Circular attic window, scaled position
    glColor3f(0.68f, 0.85f, 0.90f);
    drawCircle(390, 284, 20);
    glColor3f(0.40f, 0.22f, 0.05f);
    glLineWidth(2.5f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 32; ++i) {
        float a = i * 2.0f * (float)M_PI / 32;
        glVertex2f(390 + 20 * cosf(a), 284 + 20 * sinf(a));
    }
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(370, 284); glVertex2f(410, 284);  // horizontal
        glVertex2f(390, 264); glVertex2f(390, 304);  // vertical
    glEnd();
    glLineWidth(1.0f);

    // Feature 8 — Window 1 (left, 4-pane, scaled y positions)
    glColor3f(0.68f, 0.85f, 0.90f);
    drawRect(230, 190, 335, 254);
    glColor3f(0.40f, 0.22f, 0.05f);
    glLineWidth(2.5f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(230, 190); glVertex2f(335, 190);
        glVertex2f(335, 254); glVertex2f(230, 254);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(282, 190); glVertex2f(282, 254);  // vertical divider
        glVertex2f(230, 222); glVertex2f(335, 222);  // horizontal divider
    glEnd();
    glLineWidth(1.0f);

    // Feature 9 — Window 2 (right, 4-pane, scaled y positions)
    glColor3f(0.68f, 0.85f, 0.90f);
    drawRect(445, 190, 550, 254);
    glColor3f(0.40f, 0.22f, 0.05f);
    glLineWidth(2.5f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(445, 190); glVertex2f(550, 190);
        glVertex2f(550, 254); glVertex2f(445, 254);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(497, 190); glVertex2f(497, 254);
        glVertex2f(445, 222); glVertex2f(550, 222);
    glEnd();
    glLineWidth(1.0f);

    // Feature 7 — Door (dark brown rectangle + gold knob, scaled height)
    glColor3f(0.45f, 0.20f, 0.05f);
    drawRect(363, 150, 417, 230);
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCircle(410, 188, 4);

    // Feature 12 — Child head (skin-colour circle)
    glColor3f(1.0f, 0.80f, 0.60f);
    drawCircle(610, 248, 14);

    // Feature 13 — Child body (blue rectangle)
    glColor3f(0.20f, 0.40f, 0.80f);
    drawRect(603, 193, 617, 234);

    // Feature 14 — Child arms (lines)
    glColor3f(1.0f, 0.80f, 0.60f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        glVertex2f(603, 225); glVertex2f(588, 210);  // left arm
        glVertex2f(617, 225); glVertex2f(632, 210);  // right arm
    glEnd();

    // Feature 15 — Child legs (lines, reaching ground at y=150)
    glColor3f(0.20f, 0.20f, 0.60f);
    glBegin(GL_LINES);
        glVertex2f(607, 193); glVertex2f(601, 150);  // left leg
        glVertex2f(613, 193); glVertex2f(619, 150);  // right leg
    glEnd();
    glLineWidth(1.0f);

    // Feature 16 & 17 — Ball (full red circle) + left-right animation
    glColor3f(0.90f, 0.10f, 0.10f);
    drawCircle(ballX, 163, 12);

    // Feature 20 — Text "Childhood"
    glColor3f(0.08f, 0.08f, 0.50f);
    drawText(310.0f, 576.0f, "Childhood");
}

// ---------------------------------------------------------------
// GLUT callbacks
// ---------------------------------------------------------------
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawScene();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Feature 4 — sun rising timer
void timerSun(int) {
    if (!sunDone) {
        sunY += 0.5f;
        if (sunY >= 548.0f) sunDone = true;
        glutPostRedisplay();
        if (!sunDone)
            glutTimerFunc(30, timerSun, 0);
    }
}

// Feature 17 — ball bounce timer
void timerBall(int) {
    ballX += ballDir * 2.0f;
    if (ballX >= 720.0f) ballDir = -1.0f;
    if (ballX <= 540.0f) ballDir =  1.0f;
    glutPostRedisplay();
    glutTimerFunc(20, timerBall, 0);
}

// Cloud drift timer — three clouds at different speeds
void timerCloud(int) {
    cloudOff1 += 0.40f;
    cloudOff2 += 0.25f;
    cloudOff3 += 0.32f;
    if (130 - 38 + cloudOff1 > 800) cloudOff1 = -(208.0f + 38.0f);
    if (415 - 34 + cloudOff2 > 800) cloudOff2 = -(487.0f + 34.0f);
    if (560 - 30 + cloudOff3 > 800) cloudOff3 = -(626.0f + 30.0f);
    glutPostRedisplay();
    glutTimerFunc(30, timerCloud, 0);
}

// ---------------------------------------------------------------
// main
// ---------------------------------------------------------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 80);
    glutCreateWindow("Childhood Scene");

    glClearColor(0.53f, 0.81f, 0.98f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutTimerFunc(0, timerSun,   0);
    glutTimerFunc(0, timerBall,  0);
    glutTimerFunc(0, timerCloud, 0);

    glutMainLoop();
    return 0;
}

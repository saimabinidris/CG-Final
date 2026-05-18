#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <string.h>
#include <cstring>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Scene selection
enum Scene { CHILDHOOD, ADULTHOOD, OLD_AGE };
Scene currentScene = CHILDHOOD;

// Timeline variables
float animationTime = 0.0f;
const float TOTAL_DURATION = 20.0f;

// Bird animation
float birdProgress = 0.0f;
float wingAngle = 0.0f;
bool wingUp = true;

// Childhood variables
float childSunY = 520.0f;
bool childSunDone = false;
float ballX      = 540.0f;
float ballDir    = 1.0f;
float cloudOff1  = 0.0f;
float cloudOff2  = 180.0f;
float cloudOff3  = 100.0f;

// Adulthood variables
float carX = -300.0f;
float minAngle = 0.0f;
float hourAngle = 180.0f;

// Old age variables
float oldSunY = 0.35f;
float moonY = -0.3f;
float boatY = -0.1f;
float boatX = 0.0f;

// Utility functions
void drawRectPixel(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y1);
    glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void drawCirclePixel(float cx, float cy, float r, int seg = 64) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= seg; ++i) {
        float a = (float)i / seg * 2.0f * (float)M_PI;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

void drawEllipsePixel(float cx, float cy, float rx, float ry, int seg = 64) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= seg; ++i) {
        float a = (float)i / seg * 2.0f * (float)M_PI;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

void drawTextPixel(float x, float y, const char* str, void* font = GLUT_BITMAP_TIMES_ROMAN_24) {
    glRasterPos2f(x, y);
    for (const char* c = str; *c; ++c)
        glutBitmapCharacter(font, *c);
}

void drawRectColors(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void drawOutlineRect(float x, float y, float w, float h, float r, float g, float b, float thickness) {
    glColor3f(r, g, b);
    glLineWidth(thickness);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void drawFilledCircleColors(float cx, float cy, float radius, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * 3.1415926f * i / 100.0f;
        glVertex2f(cx + cos(angle) * radius, cy + sin(angle) * radius);
    }
    glEnd();
}

void drawHollowCircle(float cx, float cy, float radius, float r, float g, float b, float thickness) {
    glColor3f(r, g, b);
    glLineWidth(thickness);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * 3.1415926f * i / 100.0f;
        glVertex2f(cx + cos(angle) * radius, cy + sin(angle) * radius);
    }
    glEnd();
}

void drawTextWhite(const char* text, float x, float y) {
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(x, y);
    for (int i = 0; i < (int)strlen(text); i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

// Bird for pixels
void drawBirdPixel(float bx, float by, float scale) {
    drawFilledCircleColors(bx, by, scale * 15.0f, 1.0f, 1.0f, 0.0f);
    drawFilledCircleColors(bx + (scale * 20.0f), by + (scale * 12.0f), scale * 8.0f, 1.0f, 1.0f, 0.0f);
    drawFilledCircleColors(bx + (scale * 22.0f), by + (scale * 15.0f), scale * 2.0f, 0.0f, 0.0f, 0.0f);

    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(bx + (scale * 27.0f), by + (scale * 12.0f));
        glVertex2f(bx + (scale * 35.0f), by + (scale * 14.0f));
        glVertex2f(bx + (scale * 27.0f), by + (scale * 18.0f));
    glEnd();

    glColor3f(1.0f, 0.6f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(bx - (scale * 5.0f), by + (scale * 3.0f));
        glVertex2f(bx - (scale * 20.0f), by + (scale * 10.0f) + (wingAngle * 300.0f));
        glVertex2f(bx - (scale * 8.0f), by - (scale * 8.0f));
    glEnd();

    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(bx - (scale * 15.0f), by);
        glVertex2f(bx - (scale * 28.0f), by + (scale * 10.0f));
        glVertex2f(bx - (scale * 28.0f), by - (scale * 10.0f));
    glEnd();
}

// Bird for normalized coords
void drawBirdNormalized(float bx, float by) {
    drawFilledCircleColors(bx, by, 0.04f, 1.0f, 1.0f, 0.0f);
    drawFilledCircleColors(bx + 0.05f, by + 0.035f, 0.02f, 1.0f, 1.0f, 0.0f);
    drawFilledCircleColors(bx + 0.055f, by + 0.045f, 0.005f, 0.0f, 0.0f, 0.0f);

    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(bx + 0.07f, by + 0.035f);
        glVertex2f(bx + 0.09f, by + 0.04f);
        glVertex2f(bx + 0.07f, by + 0.05f);
    glEnd();

    glColor3f(1.0f, 0.6f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(bx - 0.01f, by + 0.01f);
        glVertex2f(bx - 0.05f, by + 0.025f + wingAngle);
        glVertex2f(bx - 0.02f, by - 0.02f);
    glEnd();

    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(bx - 0.04f, by + 0.0f);
        glVertex2f(bx - 0.075f, by + 0.025f);
        glVertex2f(bx - 0.075f, by - 0.025f);
    glEnd();
}

// Childhood scene
void displayChildhood() {
    // Sky
    glColor3f(0.53f, 0.81f, 0.98f);
    drawRectPixel(0, 150, 800, 600);

    // Ground
    glColor3f(0.13f, 0.55f, 0.13f);
    drawRectPixel(0, 0, 800, 150);

    // Mountains group 1
    glColor3f(0.16f, 0.52f, 0.16f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-30, 150); glVertex2f( 55, 268); glVertex2f(140, 150);
        glVertex2f(105, 150); glVertex2f(195, 282); glVertex2f(288, 150);
        glVertex2f(252, 150); glVertex2f(345, 278); glVertex2f(440, 150);
        glVertex2f(405, 150); glVertex2f(495, 272); glVertex2f(590, 150);
        glVertex2f(555, 150); glVertex2f(645, 276); glVertex2f(738, 150);
        glVertex2f(705, 150); glVertex2f(790, 270); glVertex2f(875, 150);
    glEnd();

    // Mountains group 2
    glColor3f(0.06f, 0.37f, 0.08f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-40, 150); glVertex2f( 82, 358); glVertex2f(218, 150);
        glVertex2f(168, 150); glVertex2f(295, 374); glVertex2f(432, 150);
        glVertex2f(388, 150); glVertex2f(512, 392); glVertex2f(648, 150);
        glVertex2f(508, 150); glVertex2f(630, 376); glVertex2f(756, 150);
        glVertex2f(638, 150); glVertex2f(742, 352); glVertex2f(852, 150);
    glEnd();

    // Sun
    glColor3f(0.95f, 0.72f, 0.0f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
    for (int i = 0; i < 8; ++i) {
        float a = i * (float)M_PI / 4.0f;
        glVertex2f(370.0f + 42.0f * cosf(a), childSunY + 42.0f * sinf(a));
        glVertex2f(370.0f + 58.0f * cosf(a), childSunY + 58.0f * sinf(a));
    }
    glEnd();
    glLineWidth(1.0f);
    glColor3f(1.0f, 0.80f, 0.0f);
    drawCirclePixel(370.0f, childSunY, 32);

    // Clouds
    glColor3f(1.0f, 1.0f, 1.0f);
    drawEllipsePixel(130 + cloudOff1, 510, 38, 22);
    drawEllipsePixel(168 + cloudOff1, 518, 45, 26);
    drawEllipsePixel(208 + cloudOff1, 510, 38, 22);
    drawEllipsePixel(415 + cloudOff2, 538, 34, 20);
    drawEllipsePixel(450 + cloudOff2, 546, 42, 24);
    drawEllipsePixel(487 + cloudOff2, 538, 34, 20);
    drawEllipsePixel(560 + cloudOff3, 493, 30, 17);
    drawEllipsePixel(592 + cloudOff3, 500, 37, 21);
    drawEllipsePixel(626 + cloudOff3, 493, 30, 17);

    // Tree
    glColor3f(0.55f, 0.27f, 0.07f);
    drawRectPixel(155, 150, 183, 240);
    glColor3f(0.0f, 0.50f, 0.08f);
    drawCirclePixel(169, 262, 30);
    glColor3f(0.0f, 0.55f, 0.10f);
    drawCirclePixel(148, 244, 25);
    glColor3f(0.0f, 0.45f, 0.06f);
    drawCirclePixel(193, 241, 25);

    // House
    glColor3f(0.96f, 0.92f, 0.80f);
    drawRectPixel(220, 150, 560, 305);
    glColor3f(0.72f, 0.18f, 0.13f);
    glBegin(GL_TRIANGLES);
        glVertex2f(200, 305); glVertex2f(580, 305); glVertex2f(390, 390);
    glEnd();

    // Chimney
    glColor3f(0.50f, 0.22f, 0.06f);
    drawRectPixel(248, 320, 283, 375);
    glColor3f(0.38f, 0.16f, 0.04f);
    drawRectPixel(240, 367, 291, 379);

    // Attic Window
    glColor3f(0.68f, 0.85f, 0.90f);
    drawCirclePixel(390, 284, 20);
    glColor3f(0.40f, 0.22f, 0.05f);
    glLineWidth(2.5f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 32; ++i) {
        float a = i * 2.0f * (float)M_PI / 32;
        glVertex2f(390 + 20 * cosf(a), 284 + 20 * sinf(a));
    }
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(370, 284); glVertex2f(410, 284);
        glVertex2f(390, 264); glVertex2f(390, 304);
    glEnd();

    // Windows
    glColor3f(0.68f, 0.85f, 0.90f);
    drawRectPixel(230, 190, 335, 254);
    drawRectPixel(445, 190, 550, 254);
    glColor3f(0.40f, 0.22f, 0.05f);
    glBegin(GL_LINE_LOOP); glVertex2f(230, 190); glVertex2f(335, 190); glVertex2f(335, 254); glVertex2f(230, 254); glEnd();
    glBegin(GL_LINES); glVertex2f(282, 190); glVertex2f(282, 254); glVertex2f(230, 222); glVertex2f(335, 222); glEnd();
    glBegin(GL_LINE_LOOP); glVertex2f(445, 190); glVertex2f(550, 190); glVertex2f(550, 254); glVertex2f(445, 254); glEnd();
    glBegin(GL_LINES); glVertex2f(497, 190); glVertex2f(497, 254); glVertex2f(445, 222); glVertex2f(550, 222); glEnd();
    glLineWidth(1.0f);

    // Door
    glColor3f(0.45f, 0.20f, 0.05f);
    drawRectPixel(363, 150, 417, 230);
    glColor3f(1.0f, 0.84f, 0.0f);
    drawCirclePixel(410, 188, 4);

    // Kid
    glColor3f(1.0f, 0.80f, 0.60f);
    drawCirclePixel(610, 248, 14);
    glColor3f(0.20f, 0.40f, 0.80f);
    drawRectPixel(603, 193, 617, 234);
    glColor3f(1.0f, 0.80f, 0.60f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        glVertex2f(603, 225); glVertex2f(588, 210);
        glVertex2f(617, 225); glVertex2f(632, 210);
    glEnd();
    glColor3f(0.20f, 0.20f, 0.60f);
    glBegin(GL_LINES);
        glVertex2f(607, 193); glVertex2f(601, 150);
        glVertex2f(613, 193); glVertex2f(619, 150);
    glEnd();
    glLineWidth(1.0f);

    // Ball
    glColor3f(0.90f, 0.10f, 0.10f);
    drawCirclePixel(ballX, 163, 12);

    // Bird
    float childhoodBirdX = -50.0f + (birdProgress * 900.0f);
    drawBirdPixel(childhoodBirdX, 440.0f, 0.7f);

    // Text
    glColor3f(0.08f, 0.08f, 0.50f);
    drawTextPixel(320.0f, 560.0f, "Childhood");
}

// Adulthood scene
void displayAdulthood() {
    // Sky
    glBegin(GL_QUADS);
    glColor3f(0.85f, 0.45f, 0.65f); glVertex2f(0, 720); glVertex2f(1500, 720);
    glColor3f(1.0f, 0.65f, 0.40f); glVertex2f(1500, 200); glVertex2f(0, 200);
    glEnd();

    // Sun
    drawFilledCircleColors(1400.0f, 550.0f, 45.0f, 1.0f, 0.75f, 0.0f);

    // Buildings background
    drawRectColors(60, 200, 100, 160, 0.45f, 0.35f, 0.40f);
    drawRectColors(120, 200, 80, 280, 0.45f, 0.35f, 0.40f);
    drawRectColors(680, 200, 70, 220, 0.45f, 0.35f, 0.40f);
    drawRectColors(720, 200, 140, 180, 0.45f, 0.35f, 0.40f);
    drawRectColors(950, 200, 80, 150, 0.45f, 0.35f, 0.40f);
    drawRectColors(1010, 200, 110, 250, 0.45f, 0.35f, 0.40f);
    drawRectColors(1400, 200, 100, 170, 0.45f, 0.35f, 0.40f);

    // Office building
    drawRectColors(820, 200, 110, 260, 0.28f, 0.46f, 0.47f);
    drawOutlineRect(820, 200, 110, 260, 0.1f, 0.1f, 0.1f, 2.0f);
    for (int r = 0; r < 3; r++) {
        for (int c = 0; r < 3 && c < 3; c++) {
            drawRectColors(832 + c * 28, 380 - r * 35, 16, 20, 0.65f, 0.75f, 0.8f);
            drawOutlineRect(832 + c * 28, 380 - r * 35, 16, 20, 0.1f, 0.1f, 0.1f, 2.0f);
        }
    }
    drawRectColors(820, 260, 110, 35, 0.9f, 0.85f, 0.75f);
    drawOutlineRect(820, 260, 110, 35, 0.1f, 0.1f, 0.1f, 2.0f);

    // Main building
    drawRectColors(250, 200, 400, 460, 0.78f, 0.50f, 0.35f);
    drawRectColors(290, 590, 320, 50, 0.95f, 0.85f, 0.70f);
    drawOutlineRect(290, 590, 320, 50, 0.1f, 0.1f, 0.1f, 3.0f);

    glColor3f(0.0f, 0.0f, 0.0f);
    glRasterPos2f(380, 605);
    const char* labelA = "ADULTHOOD";
    while(*labelA) { glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *labelA++); }

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            float wx = 290 + c * 85;
            float wy = 500 - r * 65;
            drawRectColors(wx, wy, 55, 45, 0.65f, 0.70f, 0.75f);
            drawOutlineRect(wx, wy, 55, 45, 0.1f, 0.1f, 0.1f, 3.0f);
        }
    }
    drawRectColors(380, 200, 130, 80, 0.45f, 0.40f, 0.35f);
    drawOutlineRect(380, 200, 130, 80, 0.1f, 0.1f, 0.1f, 3.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINES); glColor3f(0.1f, 0.1f, 0.1f); glVertex2f(445, 200); glVertex2f(445, 280); glEnd();
    drawFilledCircleColors(438, 240, 4, 0.1f, 0.1f, 0.1f);
    drawFilledCircleColors(455, 240, 4, 0.1f, 0.1f, 0.1f);

    // Hospital
    drawRectColors(1135, 200, 310, 260, 0.85f, 0.85f, 0.85f);
    drawRectColors(1120, 440, 340, 20, 0.7f, 0.7f, 0.7f);
    drawRectColors(1120, 350, 340, 20, 0.7f, 0.7f, 0.7f);
    drawRectColors(1120, 260, 340, 20, 0.7f, 0.7f, 0.7f);
    drawOutlineRect(1135, 200, 310, 260, 0.1f, 0.1f, 0.1f, 2.0f);
    drawOutlineRect(1120, 440, 340, 20, 0.1f, 0.1f, 0.1f, 2.0f);
    drawOutlineRect(1120, 350, 340, 20, 0.1f, 0.1f, 0.1f, 2.0f);
    drawOutlineRect(1120, 260, 340, 20, 0.1f, 0.1f, 0.1f, 2.0f);

    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 4; c++) {
            float wx = 1150 + c * 75;
            float wy = 385 - r * 90;
            drawRectColors(wx, wy, 45, 40, 0.65f, 0.70f, 0.75f);
            drawOutlineRect(wx, wy, 45, 40, 0.1f, 0.1f, 0.1f, 2.0f);
        }
    }
    drawRectColors(1230, 200, 110, 60, 0.7f, 0.7f, 0.7f);
    drawOutlineRect(1230, 200, 110, 60, 0.1f, 0.1f, 0.1f, 2.0f);
    glBegin(GL_LINES); glColor3f(0.1f, 0.1f, 0.1f); glVertex2f(1285, 200); glVertex2f(1285, 260); glEnd();
    drawRectColors(1180, 280, 220, 45, 0.95f, 0.90f, 0.85f);
    drawOutlineRect(1180, 280, 220, 45, 0.1f, 0.1f, 0.1f, 2.0f);

    glRasterPos2f(1220, 295);
    const char* labelH = "HOSPITAL";
    while(*labelH) { glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *labelH++); }

    glBegin(GL_QUADS); glColor3f(0.8f, 0.1f, 0.1f);
    glVertex2f(1345, 300); glVertex2f(1375, 300); glVertex2f(1375, 315); glVertex2f(1345, 315);
    glVertex2f(1353, 282); glVertex2f(1367, 282); glVertex2f(1367, 323); glVertex2f(1353, 323);
    glEnd();

    // Road
    drawRectColors(0, 120, 1500, 80, 0.65f, 0.58f, 0.50f);
    drawOutlineRect(0, 120, 1500, 80, 0.1f, 0.1f, 0.1f, 3.0f);
    drawRectColors(0, 0, 1500, 120, 0.16f, 0.15f, 0.15f);

    glLineWidth(6.0f); glBegin(GL_LINES); glColor3f(1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 1500; i += 120) { glVertex2f(i, 60); glVertex2f(i + 60, 60); }
    glEnd();

    // Lamp post
    drawRectColors(45, 200, 75, 15, 0.13f, 0.16f, 0.25f);
    drawRectColors(65, 215, 20, 360, 0.13f, 0.16f, 0.25f);
    drawRectColors(65, 550, 100, 15, 0.13f, 0.16f, 0.25f);
    drawFilledCircleColors(180, 557, 28, 1.0f, 0.97f, 1.21f);

    // Man
    drawRectColors(739, 200, 4, 32, 0.1f, 0.1f, 0.1f);
    drawRectColors(750, 200, 4, 32, 0.1f, 0.1f, 0.1f);
    drawRectColors(730, 232, 32, 45, 0.3f, 0.4f, 0.2f);
    drawOutlineRect(730, 232, 32, 45, 0.1f, 0.1f, 0.1f, 2.0f);
    glLineWidth(4.0f); glBegin(GL_LINES); glColor3f(0.1f, 0.1f, 0.1f);
    glVertex2f(730, 270); glVertex2f(712, 242);
    glVertex2f(762, 270); glVertex2f(778, 242);
    glEnd();
    drawFilledCircleColors(746, 298, 18, 1.0f, 0.8f, 0.6f);
    drawHollowCircle(746, 298, 18, 0.1f, 0.1f, 0.1f, 2.0f);
    drawRectColors(736, 314, 20, 8, 0.05f, 0.05f, 0.05f);
    drawRectColors(730, 310, 32, 5, 0.05f, 0.05f, 0.05f);
    drawFilledCircleColors(739, 302, 2, 0.1f, 0.1f, 0.1f);
    drawFilledCircleColors(752, 302, 2, 0.1f, 0.1f, 0.1f);
    glLineWidth(2.0f); glBegin(GL_LINES); glVertex2f(741, 288); glVertex2f(750, 288); glEnd();
    drawRectColors(695, 218, 24, 20, 0.45f, 0.25f, 0.15f);
    drawOutlineRect(695, 218, 24, 20, 0.1f, 0.1f, 0.1f, 2.0f);
    drawHollowCircle(707, 242, 3, 0.1f, 0.1f, 0.1f, 2.0f);

    // Clock
    drawRectColors(930, 200, 60, 15, 0.2f, 0.2f, 0.2f);
    drawRectColors(945, 215, 30, 280, 0.2f, 0.2f, 0.2f);
    float clockX = 960, clockY = 500;
    drawFilledCircleColors(clockX, clockY, 95, 0.98f, 0.92f, 0.88f);
    drawHollowCircle(clockX, clockY, 95, 0.1f, 0.1f, 0.1f, 6.0f);

    glRasterPos2f(945, 560); glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, '1');
    glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, '2');
    glRasterPos2f(1025, 490); glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, '3');
    glRasterPos2f(955, 420); glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, '6');
    glRasterPos2f(880, 490); glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, '9');

    glPushMatrix(); glTranslatef(clockX, clockY, 0.0f);
    glPushMatrix(); glRotatef(-minAngle, 0.0f, 0.0f, 1.0f); glLineWidth(4.0f);
    glBegin(GL_LINES); glColor3f(0.1f, 0.1f, 0.1f); glVertex2f(0.0f, 0.0f); glVertex2f(0.0f, 75.0f); glEnd();
    glPopMatrix();
    glPushMatrix(); glRotatef(-hourAngle, 0.0f, 0.0f, 1.0f); glLineWidth(8.0f);
    glBegin(GL_LINES); glColor3f(0.1f, 0.1f, 0.1f); glVertex2f(0.0f, 0.0f); glVertex2f(0.0f, 45.0f); glEnd();
    glPopMatrix();
    drawFilledCircleColors(0, 0, 7, 0.1f, 0.1f, 0.1f);
    glPopMatrix();

    // Car
    glPushMatrix(); glTranslatef(carX, 25.0f, 0.0f);
    drawRectColors(0, 45, 280, 50, 0.33f, 0.47f, 0.57f);
    drawOutlineRect(0, 45, 280, 50, 0.1f, 0.1f, 0.1f, 3.0f);
    glBegin(GL_POLYGON); glColor3f(0.86f, 0.84f, 0.79f);
    glVertex2f(35, 95); glVertex2f(235, 95); glVertex2f(180, 160); glVertex2f(70, 160);
    glEnd();
    glBegin(GL_LINE_LOOP); glColor3f(0.1f, 0.1f, 0.1f); glLineWidth(3.0f);
    glVertex2f(35, 95); glVertex2f(235, 95); glVertex2f(180, 160); glVertex2f(70, 160);
    glEnd();
    glBegin(GL_POLYGON); glColor3f(0.60f, 0.65f, 0.70f);
    glVertex2f(75, 95); glVertex2f(145, 95); glVertex2f(145, 150); glVertex2f(85, 150);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(155, 95); glVertex2f(225, 95); glVertex2f(170, 150); glVertex2f(155, 150);
    glEnd();
    drawRectColors(265, 65, 15, 20, 0.9f, 0.9f, 0.2f);
    drawRectColors(0, 65, 15, 20, 0.9f, 0.5f, 0.1f);
    drawFilledCircleColors(55, 45, 25, 0.1f, 0.1f, 0.1f); drawFilledCircleColors(55, 45, 12, 0.6f, 0.6f, 0.6f);
    drawFilledCircleColors(220, 45, 25, 0.1f, 0.1f, 0.1f); drawFilledCircleColors(220, 45, 12, 0.6f, 0.6f, 0.6f);
    glPopMatrix();

    // Bird
    float currentBirdX = -100.0f + (birdProgress * 1700.0f);
    drawBirdPixel(currentBirdX, 580.0f, 1.2f);
}

// Old age scene
void displayOldAge() {
    // Sky
    glBegin(GL_QUADS);
    glColor3f(0.3f, 0.1f, 0.5f); glVertex2f(-1.0f, 1.0f);
    glVertex2f(1.0f, 1.0f);
    glColor3f(1.0f, 0.4f, 0.0f); glVertex2f(1.0f, -0.1f);
    glVertex2f(-1.0f, -0.1f);
    glEnd();

    // Stars & Moon
    drawFilledCircleColors(0.75f, moonY, 0.08f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_POINTS); glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(-0.8f, 0.85f); glVertex2f(-0.5f, 0.9f); glVertex2f(0.1f, 0.8f);
    glEnd();

    // Sun
    drawFilledCircleColors(0.0f, oldSunY, 0.4f, 1.0f, 0.6f, 0.0f);

    // Mountains
    glBegin(GL_TRIANGLES); glColor3f(0.18f, 0.12f, 0.22f);
    glVertex2f(-1.0f, -0.1f); glVertex2f(-0.3f, 0.35f); glVertex2f(0.4f, -0.1f);
    glEnd();
    glBegin(GL_TRIANGLES); glColor3f(0.14f, 0.1f, 0.18f);
    glVertex2f(-0.2f, -0.1f); glVertex2f(0.4f, 0.4f); glVertex2f(1.0f, -0.1f);
    glEnd();

    glBegin(GL_POLYGON); glColor3f(0.08f, 0.16f, 0.08f);
    for(int i=0; i<=50; i++) { float theta = 3.1416f * i / 50; glVertex2f(-1.0f + 0.6f*cos(theta), -0.1f + 0.18f*sin(theta)); }
    glEnd();
    glBegin(GL_POLYGON); glColor3f(0.1f, 0.2f, 0.1f);
    for(int i=0; i<=50; i++) { float theta = 3.1416f * i / 50; glVertex2f(0.5f + 0.5f*cos(theta), -0.1f + 0.15f*sin(theta)); }
    glEnd();

    // Houses
    float h1X = 0.45f, h1Y = -0.06f;
    drawRectColors(h1X, h1Y, 0.08f, 0.06f, 0.4f, 0.35f, 0.3f);
    glBegin(GL_TRIANGLES); glColor3f(0.5f, 0.15f, 0.1f);
    glVertex2f(h1X - 0.01f, h1Y + 0.06f); glVertex2f(h1X + 0.04f, h1Y + 0.11f); glVertex2f(h1X + 0.09f, h1Y + 0.06f);
    glEnd();
    drawRectColors(h1X + 0.03f, h1Y, 0.02f, 0.035f, 0.15f, 0.1f, 0.05f);

    float h2X = 0.58f, h2Y = -0.05f;
    drawRectColors(h2X, h2Y, 0.06f, 0.05f, 0.35f, 0.3f, 0.3f);
    glBegin(GL_TRIANGLES); glColor3f(0.4f, 0.15f, 0.1f);
    glVertex2f(h2X - 0.01f, h2Y + 0.05f); glVertex2f(h2X + 0.03f, h2Y + 0.09f); glVertex2f(h2X + 0.07f, h2Y + 0.05f);
    glEnd();

    // Ground
    drawRectColors(-1.0f, -1.0f, 2.0f, 0.9f, 0.15f, 0.25f, 0.15f);

    // River
    glBegin(GL_QUAD_STRIP); glColor3f(0.0f, 0.4f, 0.7f);
    for (float y = -0.1f; y >= -1.0f; y -= 0.02f) {
        float xCenter = 0.15f * sin(5.0f * y);
        float riverWidth = 0.15f + 0.2f * (-y);
        glVertex2f(xCenter - riverWidth, y); glVertex2f(xCenter + riverWidth, y);
    }
    glEnd();

    // Boat
    float boatScale = 0.08f + 0.14f * (-boatY);
    glBegin(GL_POLYGON); glColor3f(0.1f, 0.1f, 0.1f);
    for(int i = 0; i <= 10; i++) { float theta = 3.1416f * i / 10; glVertex2f(boatX + cos(theta) * boatScale * 0.45f, boatY + sin(theta) * boatScale * 0.45f); }
    glEnd();
    glBegin(GL_POLYGON); glColor3f(0.25f, 0.15f, 0.05f);
    glVertex2f(boatX - boatScale, boatY); glVertex2f(boatX + boatScale, boatY);
    glVertex2f(boatX + boatScale * 0.75f, boatY - boatScale * 0.35f); glVertex2f(boatX - boatScale * 0.75f, boatY - boatScale * 0.35f);
    glEnd();
    glLineWidth(2.5f); glBegin(GL_LINES); glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(boatX - boatScale * 0.3f, boatY + boatScale * 0.1f); glVertex2f(boatX - boatScale * 0.9f, boatY - boatScale * 0.5f);
    glEnd();

    // Tree
    drawRectColors(-0.85f, -0.3f, 0.15f, 0.5f, 0.15f, 0.1f, 0.05f);
    drawFilledCircleColors(-0.77f, 0.35f, 0.22f, 0.05f, 0.15f, 0.05f);
    drawFilledCircleColors(-0.9f, 0.22f, 0.18f, 0.05f, 0.15f, 0.05f);
    drawFilledCircleColors(-0.65f, 0.22f, 0.18f, 0.05f, 0.15f, 0.05f);

    // Old man
    float mX = 0.65f, mY = -0.38f;
    drawRectColors(mX + 0.02f, mY, 0.018f, 0.11f, 0.1f, 0.1f, 0.1f);
    drawRectColors(mX + 0.06f, mY, 0.018f, 0.11f, 0.1f, 0.1f, 0.1f);
    drawRectColors(mX, mY + 0.11f, 0.1f, 0.14f, 0.1f, 0.3f, 0.6f);
    drawOutlineRect(mX, mY + 0.11f, 0.1f, 0.14f, 0.1f, 0.1f, 0.1f, 2.0f);
    glLineWidth(4.5f); glBegin(GL_LINES); glColor3f(0.1f, 0.1f, 0.1f);
    glVertex2f(mX, mY + 0.22f); glVertex2f(mX - 0.04f, mY + 0.13f);
    glVertex2f(mX + 0.1f, mY + 0.22f); glVertex2f(mX + 0.14f, mY + 0.13f);
    glEnd();
    drawFilledCircleColors(mX + 0.05f, mY + 0.3f, 0.05f, 1.0f, 0.8f, 0.6f);
    drawHollowCircle(mX + 0.05f, mY + 0.3f, 0.05f, 0.1f, 0.1f, 0.1f, 2.0f);
    drawFilledCircleColors(mX + 0.05f, mY + 0.32f, 0.05f, 1.0f, 1.0f, 1.0f);
    glLineWidth(3.5f); glBegin(GL_LINES); glColor3f(0.35f, 0.2f, 0.1f);
    glVertex2f(mX - 0.04f, mY + 0.15f); glVertex2f(mX - 0.05f, mY + 0.02f);
    glEnd();

    // Bird
    float currentBirdX = -1.1f + (birdProgress * 2.2f);
    drawBirdNormalized(currentBirdX, 0.45f);

    drawTextWhite("Old Age", 0.55f, -0.85f);
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if (currentScene == CHILDHOOD) {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0.0, 800.0, 0.0, 600.0);
        glMatrixMode(GL_MODELVIEW);
        displayChildhood();
    }
    else if (currentScene == ADULTHOOD) {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0.0, 1500.0, 0.0, 720.0);
        glMatrixMode(GL_MODELVIEW);
        displayAdulthood();
    }
    else if (currentScene == OLD_AGE) {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
        glMatrixMode(GL_MODELVIEW);
        displayOldAge();
    }

    glutSwapBuffers();
}

// Animation timer logic
void update(int value) {
    animationTime += 0.016f;

    // Handle scene changes
    if (animationTime >= TOTAL_DURATION) {
        animationTime = 0.0f;
        if (currentScene == CHILDHOOD) {
            currentScene = ADULTHOOD;
        } else if (currentScene == ADULTHOOD) {
            currentScene = OLD_AGE;
        } else if (currentScene == OLD_AGE) {
            currentScene = CHILDHOOD;
            childSunY = 520.0f;
            childSunDone = false;
        }
    }

    birdProgress = animationTime / TOTAL_DURATION;
    if (birdProgress > 1.0f) birdProgress = 1.0f;

    // Wing animations
    if (wingUp) {
        wingAngle += 0.025f;
        if (wingAngle > 0.05f) wingUp = false;
    } else {
        wingAngle -= 0.025f;
        if (wingAngle < -0.05f) wingUp = true;
    }

    // Scene animations
    if (currentScene == CHILDHOOD) {
        if (!childSunDone) {
            childSunY += 0.3f;
            if (childSunY >= 548.0f) childSunDone = true;
        }
        ballX += ballDir * 2.0f;
        if (ballX >= 720.0f) ballDir = -1.0f;
        if (ballX <= 540.0f) ballDir =  1.0f;

        cloudOff1 += 0.40f; cloudOff2 += 0.25f; cloudOff3 += 0.32f;
        if (130 - 38 + cloudOff1 > 800) cloudOff1 = -(208.0f + 38.0f);
        if (415 - 34 + cloudOff2 > 800) cloudOff2 = -(487.0f + 34.0f);
        if (560 - 30 + cloudOff3 > 800) cloudOff3 = -(626.0f + 30.0f);
    }
    else if (currentScene == ADULTHOOD) {
        carX = -300.0f + (birdProgress * 1850.0f);
        minAngle += 1.0f;   if (minAngle >= 360.0f) minAngle -= 360.0f;
        hourAngle += 0.08f; if (hourAngle >= 360.0f) hourAngle -= 360.0f;
    }
    else if (currentScene == OLD_AGE) {
        oldSunY = 0.35f - (birdProgress * 0.85f);
        moonY = -0.3f + (birdProgress * 1.0f);
        boatY = -0.1f - (birdProgress * 0.9f);
        boatX = 0.15f * sin(5.0f * boatY);
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void reshape(GLsizei width, GLsizei height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
}

void initGL() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1280, 720);
    glutInitWindowPosition(50, 50);

    glutCreateWindow("Life Sequence");
    glutFullScreen();

    initGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}

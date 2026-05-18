#include <windows.h>
#include <GL/glut.h>
#include <cmath>

// --- Animation Variables ---
float carX = 1600.0f;      // Car starting position
float minAngle = 0.0f;     // Minute hand angle
float hourAngle = 180.0f;  // Hour hand starting angle (pointing to 6)

// --- Utility Functions ---
void drawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void drawOutlineRect(float x, float y, float w, float h, float r, float g, float b, float thickness) {
    glColor3f(r, g, b);
    glLineWidth(thickness);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void drawFilledCircle(float cx, float cy, float radius, float r, float g, float b) {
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

void drawText(const char* text, float x, float y, void* font = GLUT_BITMAP_TIMES_ROMAN_24) {
    glColor3f(0.0f, 0.0f, 0.0f); // Black text
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(font, *text);
        text++;
    }
}

// --- Main Display Function ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // 1. Sky Gradient (Sunset)
    glBegin(GL_QUADS);
    glColor3f(0.85f, 0.45f, 0.65f); // Top purple/pink
    glVertex2f(0, 720); glVertex2f(1500, 720);
    glColor3f(1.0f, 0.65f, 0.40f); // Bottom orange
    glVertex2f(1500, 200); glVertex2f(0, 200);
    glEnd();

    // 2. The Sun (Right Side)
    float sunX = 1400.0f, sunY = 550.0f, sunR = 45.0f;
    drawFilledCircle(sunX, sunY, sunR, 1.0f, 0.75f, 0.0f);

    // 3. Background City Silhouettes
    drawRect(60, 200, 100, 160, 0.45f, 0.35f, 0.40f);
    drawRect(120, 200, 80, 280, 0.45f, 0.35f, 0.40f);
    drawRect(680, 200, 70, 220, 0.45f, 0.35f, 0.40f);
    drawRect(720, 200, 140, 180, 0.45f, 0.35f, 0.40f);
    drawRect(950, 200, 80, 150, 0.45f, 0.35f, 0.40f);
    drawRect(1010, 200, 110, 250, 0.45f, 0.35f, 0.40f);
    drawRect(1400, 200, 100, 170, 0.45f, 0.35f, 0.40f);

    // 4. Teal Building (Center Right)
    drawRect(820, 200, 110, 260, 0.28f, 0.46f, 0.47f); // Teal body
    drawOutlineRect(820, 200, 110, 260, 0.1f, 0.1f, 0.1f, 2.0f);
    for (int r = 0; r < 3; r++) { // Windows
        for (int c = 0; c < 3; c++) {
            drawRect(832 + c*28, 380 - r*35, 16, 20, 0.65f, 0.75f, 0.8f);
            drawOutlineRect(832 + c*28, 380 - r*35, 16, 20, 0.1f, 0.1f, 0.1f, 2.0f);
        }
    }
    // Teal building white sign
    drawRect(820, 260, 110, 35, 0.9f, 0.85f, 0.75f);
    drawOutlineRect(820, 260, 110, 35, 0.1f, 0.1f, 0.1f, 2.0f);

    // 5. Main Building (Adulthood)
    float bX = 250, bY = 200, bW = 400, bH = 460;
    drawRect(bX, bY, bW, bH, 0.78f, 0.50f, 0.35f); // Base brick color

    // Adulthood Sign
    drawRect(290, 590, 320, 50, 0.95f, 0.85f, 0.70f);
    drawOutlineRect(290, 590, 320, 50, 0.1f, 0.1f, 0.1f, 3.0f);
    drawText("ADULTHOOD", 380, 605);

    // Main Building Windows (5 rows, 4 cols)
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            float wx = 290 + c * 85;
            float wy = 500 - r * 65;
            drawRect(wx, wy, 55, 45, 0.65f, 0.70f, 0.75f);
            drawOutlineRect(wx, wy, 55, 45, 0.1f, 0.1f, 0.1f, 3.0f);
        }
    }
    // Main Double Doors
    drawRect(380, 200, 130, 80, 0.45f, 0.40f, 0.35f);
    drawOutlineRect(380, 200, 130, 80, 0.1f, 0.1f, 0.1f, 3.0f);
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_LINES); glVertex2f(445, 200); glVertex2f(445, 280); glEnd(); // Split
    drawFilledCircle(438, 240, 4, 0.1f, 0.1f, 0.1f); // Knobs
    drawFilledCircle(455, 240, 4, 0.1f, 0.1f, 0.1f);

    // 6. Hospital Building
    float hX = 1120, hY = 200, hW = 340;
    drawRect(hX+15, hY, hW-30, 260, 0.85f, 0.85f, 0.85f); // Body
    drawRect(hX, 440, hW, 20, 0.7f, 0.7f, 0.7f); // Top Ledge
    drawRect(hX, 350, hW, 20, 0.7f, 0.7f, 0.7f); // Mid Ledge
    drawRect(hX, 260, hW, 20, 0.7f, 0.7f, 0.7f); // Low Ledge

    drawOutlineRect(hX+15, hY, hW-30, 260, 0.1f,0.1f,0.1f, 2.0f);
    drawOutlineRect(hX, 440, hW, 20, 0.1f,0.1f,0.1f, 2.0f);
    drawOutlineRect(hX, 350, hW, 20, 0.1f,0.1f,0.1f, 2.0f);
    drawOutlineRect(hX, 260, hW, 20, 0.1f,0.1f,0.1f, 2.0f);

    // Hospital Windows
    for (int r = 0; r < 2; r++) { // Two upper floors
        for (int c = 0; c < 4; c++) {
            float wx = 1150 + c * 75;
            float wy = 385 - r * 90;
            drawRect(wx, wy, 45, 40, 0.65f, 0.70f, 0.75f);
            drawOutlineRect(wx, wy, 45, 40, 0.1f, 0.1f, 0.1f, 2.0f);
        }
    }
    // Hospital Door and Sign
    drawRect(1230, 200, 110, 60, 0.7f, 0.7f, 0.7f);
    drawOutlineRect(1230, 200, 110, 60, 0.1f, 0.1f, 0.1f, 2.0f);
    glBegin(GL_LINES); glVertex2f(1285, 200); glVertex2f(1285, 260); glEnd(); // Door split

    drawRect(1180, 280, 220, 45, 0.95f, 0.90f, 0.85f); // Sign plate
    drawOutlineRect(1180, 280, 220, 45, 0.1f, 0.1f, 0.1f, 2.0f);
    drawText("HOSPITAL", 1220, 295);

    // Red Cross
    glColor3f(0.8f, 0.1f, 0.1f); // Red
    glBegin(GL_QUADS);
    glVertex2f(1345, 300); glVertex2f(1375, 300); glVertex2f(1375, 315); glVertex2f(1345, 315); // Horiz
    glVertex2f(1353, 282); glVertex2f(1367, 282); glVertex2f(1367, 323); glVertex2f(1353, 323); // Vert
    glEnd();

    // 7. Road & Sidewalk
    drawRect(0, 120, 1500, 80, 0.65f, 0.58f, 0.50f); // Sidewalk
    drawOutlineRect(0, 120, 1500, 80, 0.1f, 0.1f, 0.1f, 3.0f);


    drawRect(0, 0, 1500, 120, 0.16f, 0.15f, 0.15f);  // Road
    drawRect(0, 0, 1500, 120, 0.16f, 0.15f, 0.15f);  // Road
    // Lane Markings
    glColor3f(1.0f, 1.0f, 1.0f); // White color
    glLineWidth(6.0f);

    glBegin(GL_LINES);

    for(int i = 0; i < 1500; i += 120) {
        glVertex2f(i, 60);
        glVertex2f(i + 60, 60);
    }

    glEnd();

    // 8. Lamp Post (Left)
    drawRect(45, 200, 75, 15, 0.13f, 0.16f, 0.25f); // Base
    drawRect(65, 215, 20, 360, 0.13f, 0.16f, 0.25f); // Vertical Pole
    drawRect(65, 550, 100, 15, 0.13f, 0.16f, 0.25f); // Horizontal Arm

    //Glowing Bulb (No floor spread)
    drawFilledCircle(180, 557, 28, 1.0f, 0.97f, 1.21f); // Core bulb

   // 9. Human Figure (Smaller Legs + Hat)

    // Legs (smaller)
    drawRect(739, 200, 4, 32, 0.1f, 0.1f, 0.1f);
    drawRect(750, 200, 4, 32, 0.1f, 0.1f, 0.1f);

    // Body
    drawRect(730, 232, 32, 45, 0.3f, 0.4f, 0.2f);
    drawOutlineRect(730, 232, 32, 45, 0.1f, 0.1f, 0.1f, 2.0f);

    // Arms
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glVertex2f(730, 270); glVertex2f(712, 242); // Left Arm
    glVertex2f(762, 270); glVertex2f(778, 242); // Right Arm
    glEnd();

    // Head
    drawFilledCircle(746, 298, 18, 1.0f, 0.8f, 0.6f);
    drawHollowCircle(746, 298, 18, 0.1f, 0.1f, 0.1f, 2.0f);

    // Hat
    glColor3f(0.05f, 0.05f, 0.05f);

    // Hat top
    drawRect(736, 314, 20, 8, 0.05f, 0.05f, 0.05f);

    // Hat brim
    drawRect(730, 310, 32, 5, 0.05f, 0.05f, 0.05f);

    // Eyes
    drawFilledCircle(739, 302, 2, 0.1f, 0.1f, 0.1f);
    drawFilledCircle(752, 302, 2, 0.1f, 0.1f, 0.1f);

    // Mouth
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(741, 288);
    glVertex2f(750, 288);
    glEnd();

    // Briefcase
    drawRect(695, 218, 24, 20, 0.45f, 0.25f, 0.15f);
    drawOutlineRect(695, 218, 24, 20, 0.1f, 0.1f, 0.1f, 2.0f);

    drawHollowCircle(707, 242, 3, 0.1f, 0.1f, 0.1f, 2.0f);
    // 10. Animated Clock
    drawRect(930, 200, 60, 15, 0.2f, 0.2f, 0.2f); // Base
    drawRect(945, 215, 30, 280, 0.2f, 0.2f, 0.2f); // Pole

    float clockX = 960, clockY = 500;
    drawFilledCircle(clockX, clockY, 95, 0.98f, 0.92f, 0.88f); // Clock Face
    drawHollowCircle(clockX, clockY, 95, 0.1f, 0.1f, 0.1f, 6.0f); // Rim

    // Clock Numbers
    drawText("12", 945, 560);
    drawText("3", 1025, 490);
    drawText("6", 955, 420);
    drawText("9", 880, 490);

    // Clock Hands
    glPushMatrix();
    glTranslatef(clockX, clockY, 0.0f);

    // Minute Hand (New addition as requested)
    glPushMatrix();
    glRotatef(-minAngle, 0.0f, 0.0f, 1.0f);
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f, 75.0f); // Longer
    glEnd();
    glPopMatrix();

    // Hour Hand
    glPushMatrix();
    glRotatef(-hourAngle, 0.0f, 0.0f, 1.0f);
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(8.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f, 45.0f); // Shorter
    glEnd();
    glPopMatrix();

    drawFilledCircle(0, 0, 7, 0.1f, 0.1f, 0.1f); // Pin
    glPopMatrix();

    // 11. Animated Car
    glPushMatrix();
    glTranslatef(carX, 25.0f, 0.0f); // Move car horizontally

    // Body
    drawRect(0, 45, 280, 50, 0.33f, 0.47f, 0.57f);
    drawOutlineRect(0, 45, 280, 50, 0.1f, 0.1f, 0.1f, 3.0f);
    // Roof
    glColor3f(0.86f, 0.84f, 0.79f);
    glBegin(GL_POLYGON);
    glVertex2f(35, 95); glVertex2f(235, 95); glVertex2f(180, 160); glVertex2f(70, 160);
    glEnd();
    glColor3f(0.1f, 0.1f, 0.1f); glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(35, 95); glVertex2f(235, 95); glVertex2f(180, 160); glVertex2f(70, 160);
    glEnd();

    // Windows
    glColor3f(0.60f, 0.65f, 0.70f);
    glBegin(GL_POLYGON); // Back Window
    glVertex2f(75, 95); glVertex2f(145, 95); glVertex2f(145, 150); glVertex2f(85, 150);
    glEnd();

    glBegin(GL_POLYGON); // Front Window
    glVertex2f(155, 95); glVertex2f(225, 95); glVertex2f(170, 150); glVertex2f(155, 150);
    glEnd();
    glColor3f(0.60f, 0.65f, 0.70f); glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(155, 95); glVertex2f(225, 95); glVertex2f(170, 150); glVertex2f(155, 150);
    glEnd();

    // Details (Lights)
    drawRect(265, 65, 15, 20, 0.9f, 0.9f, 0.2f); // Headlight
    drawRect(0, 65, 15, 20, 0.9f, 0.5f, 0.1f);   // Taillight
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(4.0f);

    // Wheels
    drawFilledCircle(55, 45, 25, 0.1f, 0.1f, 0.1f); // Back tire
    drawFilledCircle(55, 45, 12, 0.6f, 0.6f, 0.6f); // Back rim
    drawFilledCircle(220, 45, 25, 0.1f, 0.1f, 0.1f); // Front tire
    drawFilledCircle(220, 45, 12, 0.6f, 0.6f, 0.6f); // Front rim

    glPopMatrix();

    glutSwapBuffers();
}

// --- Animation Update Logic ---
void update(int value) {
    // Car moves left
   carX += 5.0f;

    if (carX > 1600.0f) {
    carX = -400.0f;
    }

    // Update Clock Rotation
    minAngle += (4.0f / 4.0f);
    if (minAngle >= 360.0f)
        minAngle -= 360.0f;

    // Hour hand moves proportionally slower
    hourAngle += (4.0f / 50.0f);
    if (hourAngle >= 360.0f)
        hourAngle -= 360.0f;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // ~60 FPS
}

// --- Window Reshape Logic ---
void reshape(GLsizei width, GLsizei height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Set strictly to 1500x720 pixels as requested
    gluOrtho2D(0.0, 1500.0, 0.0, 720.0);

    glMatrixMode(GL_MODELVIEW);
}

// --- Initialization ---
void initGL() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black default (covered by sky)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1560, 785); // resolution
    glutInitWindowPosition(0, 0);

    glutCreateWindow("Life of a Human: Adulthood");

    initGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, update, 0); // Start animations

    glutMainLoop();
    return 0;
}

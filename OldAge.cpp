#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <string.h>

// --- Animation Time Control ---
float animationTime = 0.0f;          // Starts at 0.0s and increases over time
const float TOTAL_DURATION = 20.0f;  // Total animation duration set to 20 seconds

// --- Animation Variables ---
float sunY = 0.35f;        // Initial position (High in the sky)
float moonY = -0.3f;       // Initial position (Hidden below hills)
float birdX = -1.1f;       // Initial position (Off-screen left)
float wingAngle = 0.0f;
bool wingUp = true;

// Boat Animation Variables
float boatY = -0.1f;       // Distant starting point of the river
float boatX = 0.0f;

// --- Utility Functions ---
void drawCircle(float cx, float cy, float r) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < 100; i++) {
        float theta = 2.0f * 3.1416f * i / 100;
        glVertex2f(cx + r * cos(theta), cy + r * sin(theta));
    }
    glEnd();
}

void drawHollowCircle(float cx, float cy, float radius, float thickness) {
    glLineWidth(thickness);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * 3.1415926f * i / 100.0f;
        glVertex2f(cx + cos(angle) * radius, cy + sin(angle) * radius);
    }
    glEnd();
}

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

// Detailed Flapping Bird
void drawFlappingBird(float bx, float by) {
    glColor3f(1.0f, 1.0f, 0.0f);
    drawCircle(bx, by, 0.04f); // Body
    drawCircle(bx + 0.05f, by + 0.035f, 0.02f); // Head
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(bx + 0.055f, by + 0.045f, 0.005f); // Eye
    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES); // Beak
        glVertex2f(bx + 0.07f, by + 0.035f);
        glVertex2f(bx + 0.09f, by + 0.04f);
        glVertex2f(bx + 0.07f, by + 0.05f);
    glEnd();
    glColor3f(1.0f, 0.6f, 0.0f);
    glBegin(GL_TRIANGLES); // Wing (Flapping)
        glVertex2f(bx - 0.01f, by + 0.01f);
        glVertex2f(bx - 0.05f, by + 0.025f + wingAngle);
        glVertex2f(bx - 0.02f, by - 0.02f);
    glEnd();
    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES); // Tail
        glVertex2f(bx - 0.04f, by + 0.0f);
        glVertex2f(bx - 0.075f, by + 0.025f);
        glVertex2f(bx - 0.075f, by - 0.025f);
    glEnd();
}

// Big Mountains
void drawMountains() {
    glColor3f(0.18f, 0.12f, 0.22f); // Dark purple/grey mountain 1 (Left)
    glBegin(GL_TRIANGLES);
        glVertex2f(-1.0f, -0.1f);
        glVertex2f(-0.3f, 0.35f);
        glVertex2f(0.4f, -0.1f);
    glEnd();

    glColor3f(0.14f, 0.1f, 0.18f); // Slightly different shade for mountain 2 (Right)
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.2f, -0.1f);
        glVertex2f(0.4f, 0.4f);
        glVertex2f(1.0f, -0.1f);
    glEnd();
}

// Green Hills along the riverbank
void drawGreenHills() {
    // Left side hill
    glColor3f(0.08f, 0.16f, 0.08f);
    glBegin(GL_POLYGON);
    for(int i=0; i<=50; i++) {
        float theta = 3.1416f * i / 50;
        glVertex2f(-1.0f + 0.6f*cos(theta), -0.1f + 0.18f*sin(theta));
    }
    glEnd();

    // Right side hill (where houses are located)
    glColor3f(0.1f, 0.2f, 0.1f);
    glBegin(GL_POLYGON);
    for(int i=0; i<=50; i++) {
        float theta = 3.1416f * i / 50;
        glVertex2f(0.5f + 0.5f*cos(theta), -0.1f + 0.15f*sin(theta));
    }
    glEnd();
}

// Distant small houses on the right hillbank
void drawDistantHouses() {
    // House 1
    float h1X = 0.45f, h1Y = -0.06f;
    drawRect(h1X, h1Y, 0.08f, 0.06f, 0.4f, 0.35f, 0.3f); 
    glColor3f(0.5f, 0.15f, 0.1f); 
    glBegin(GL_TRIANGLES);
        glVertex2f(h1X - 0.01f, h1Y + 0.06f);
        glVertex2f(h1X + 0.04f, h1Y + 0.11f);
        glVertex2f(h1X + 0.09f, h1Y + 0.06f);
    glEnd();
    drawRect(h1X + 0.03f, h1Y, 0.02f, 0.035f, 0.15f, 0.1f, 0.05f); 

    // House 2
    float h2X = 0.58f, h2Y = -0.05f;
    drawRect(h2X, h2Y, 0.06f, 0.05f, 0.35f, 0.3f, 0.3f); 
    glColor3f(0.4f, 0.15f, 0.1f); 
    glBegin(GL_TRIANGLES);
        glVertex2f(h2X - 0.01f, h2Y + 0.05f);
        glVertex2f(h2X + 0.03f, h2Y + 0.09f);
        glVertex2f(h2X + 0.07f, h2Y + 0.05f);
    glEnd();
}

// Wavy River
void drawWavyRiver() {
    glColor3f(0.0f, 0.4f, 0.7f); 
    glBegin(GL_QUAD_STRIP);
    for (float y = -0.1f; y >= -1.0f; y -= 0.02f) {
        float xCenter = 0.15f * sin(5.0f * y);
        float riverWidth = 0.15f + 0.2f * (-y); 
        glVertex2f(xCenter - riverWidth, y);
        glVertex2f(xCenter + riverWidth, y);
    }
    glEnd();
}

// Boat drawing function
void drawBoat(float bx, float by) {
    float scale = 0.08f + 0.14f * (-by);

    // Boat Roof
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_POLYGON);
        for(int i = 0; i <= 10; i++) {
            float theta = 3.1416f * i / 10;
            glVertex2f(bx + cos(theta) * scale * 0.45f, by + sin(theta) * scale * 0.45f);
        }
    glEnd();

    // Boat Body
    glColor3f(0.25f, 0.15f, 0.05f);
    glBegin(GL_POLYGON);
        glVertex2f(bx - scale, by);
        glVertex2f(bx + scale, by);
        glVertex2f(bx + scale * 0.75f, by - scale * 0.35f);
        glVertex2f(bx - scale * 0.75f, by - scale * 0.35f);
    glEnd();

    // Oar
    glLineWidth(2.5f);
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(bx - scale * 0.3f, by + scale * 0.1f);
        glVertex2f(bx - scale * 0.9f, by - scale * 0.5f);
    glEnd();
}

// --- Main Display Function ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // 1. Sky Gradient
    glBegin(GL_QUADS);
    glColor3f(0.3f, 0.1f, 0.5f); glVertex2f(-1.0f, 1.0f);
    glVertex2f(1.0f, 1.0f);
    glColor3f(1.0f, 0.4f, 0.0f); glVertex2f(1.0f, -0.1f);
    glVertex2f(-1.0f, -0.1f);
    glEnd();

    // Stars & Moon
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(0.75f, moonY, 0.08f); 
    glBegin(GL_POINTS);
    glVertex2f(-0.8f, 0.85f); glVertex2f(-0.5f, 0.9f); glVertex2f(0.1f, 0.8f);
    glEnd();

    // Sun
    glColor3f(1.0f, 0.6f, 0.0f);
    drawCircle(0.0f, sunY, 0.4f); 

    // Background Mountains
    drawMountains();

    // Green Hills front addition
    drawGreenHills();

    // Distant Houses on the hill
    drawDistantHouses();

    // 2. Ground
    glColor3f(0.15f, 0.25f, 0.15f);
    glRectf(-1.0f, -0.1f, 1.0f, -1.0f);

    // Wavy River and Animated Boat
    drawWavyRiver();
    drawBoat(boatX, boatY);

    // Tree
    glColor3f(0.15f, 0.1f, 0.05f);
    glRectf(-0.85f, -0.3f, -0.7f, 0.2f);
    glColor3f(0.05f, 0.15f, 0.05f);
    drawCircle(-0.77f, 0.35f, 0.22f); drawCircle(-0.9f, 0.22f, 0.18f); drawCircle(-0.65f, 0.22f, 0.18f);

    // Old Man Structure
    float mX = 0.65f;
    float mY = -0.38f; 

    // Legs
    drawRect(mX + 0.02f, mY, 0.018f, 0.11f, 0.1f, 0.1f, 0.1f);
    drawRect(mX + 0.06f, mY, 0.018f, 0.11f, 0.1f, 0.1f, 0.1f);

    // Body/Shirt
    drawRect(mX, mY + 0.11f, 0.1f, 0.14f, 0.1f, 0.3f, 0.6f);
    drawOutlineRect(mX, mY + 0.11f, 0.1f, 0.14f, 0.1f, 0.1f, 0.1f, 2.0f);

    // Arms
    glLineWidth(4.5f);
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_LINES);
        glVertex2f(mX, mY + 0.22f);      glVertex2f(mX - 0.04f, mY + 0.13f); 
        glVertex2f(mX + 0.1f, mY + 0.22f); glVertex2f(mX + 0.14f, mY + 0.13f); 
    glEnd();

    // Head & Hair
    glColor3f(1.0f, 0.8f, 0.6f); drawCircle(mX + 0.05f, mY + 0.3f, 0.05f); 
    glColor3f(0.1f, 0.1f, 0.1f); drawHollowCircle(mX + 0.05f, mY + 0.3f, 0.05f, 2.0f); 
    glColor3f(1.0f, 1.0f, 1.0f); drawCircle(mX + 0.05f, mY + 0.32f, 0.05f); 

    // Walking Stick
    glLineWidth(3.5f);
    glColor3f(0.35f, 0.2f, 0.1f);
    glBegin(GL_LINES);
        glVertex2f(mX - 0.04f, mY + 0.15f);
        glVertex2f(mX - 0.05f, mY + 0.02f);
    glEnd();

    // Animated Flapping Bird
    drawFlappingBird(birdX, 0.45f);

    // Text
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(0.65f, -0.85f);
    const char* t = "Old Age";
    for (int i = 0; i < (int)strlen(t); i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, t[i]);

    glutSwapBuffers();
}

// --- Animation Update and Timer Logic ---
void timer(int v) {
    // The timer runs every 20ms (which is equal to 0.02 seconds)
    if (animationTime < TOTAL_DURATION) {
        animationTime += 0.02f;
        
        // This ratio linearly maps 0 seconds to 0.0, and 20 seconds to 1.0
        float tRatio = animationTime / TOTAL_DURATION;

        // 1. Sun Sets: Moves from 0.35 down to -0.5 dynamically over 20 seconds
        sunY = 0.35f - (tRatio * 0.85f); 

        // 2. Moon Rises: Moves from -0.3 up to 0.7 and stays static after 20 seconds
        moonY = -0.3f + (tRatio * 1.0f);

        // 3. Bird Flies: Glides slowly from -1.1 to 1.1 across the entire 20 seconds
        birdX = -1.1f + (tRatio * 2.2f);

        // 4. Boat Moves: Rows down the stream from -0.1 to -1.0 in 20 seconds
        boatY = -0.1f - (tRatio * 0.9f);
        boatX = 0.15f * sin(5.0f * boatY);
    }
    // After exactly 20 seconds, the changes lock up and remain frozen at their peak

    // Wing flapping mechanic continues endlessly
    if (wingUp) {
        wingAngle += 0.025f;
        if (wingAngle > 0.05f) wingUp = false;
    } else {
        wingAngle -= 0.025f;
        if (wingAngle < -0.05f) wingUp = true;
    }

    glutPostRedisplay();
    glutTimerFunc(20, timer, 0); // Re-trigger the frame logic loop after 20ms
}

void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1000, 800);
    glutCreateWindow("Old Age Scene - Precise 20s Animation Version");
    glutFullScreen(); 

    init();
    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}
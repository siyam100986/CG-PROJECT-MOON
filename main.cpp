
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>

const float PI = 3.14159265f;

float moonX = 120.0f;
float waveTime = 0.0f;

struct Star
{
    float x, y;
};

Star stars[100];

// Circle Function
void drawCircle(float x, float y, float radius,
                float r, float g, float b)
{
    glColor3f(r, g, b);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(x, y);

    for(int i = 0; i <= 100; i++)
    {
        float angle = 2 * PI * i / 100;

        glVertex2f(
            x + cos(angle) * radius,
            y + sin(angle) * radius
        );
    }

    glEnd();
}

// Transparent Circle Function
void drawFadeCircle(float x, float y, float radius,
                    float r, float g, float b, float alpha)
{
    glColor4f(r, g, b, alpha);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(x, y);

    for(int i = 0; i <= 100; i++)
    {
        float angle = 2 * PI * i / 100;

        glVertex2f(
            x + cos(angle) * radius,
            y + sin(angle) * radius
        );
    }

    glEnd();
}

// Sky
void drawSky(float day)
{
    glBegin(GL_QUADS);

    glColor3f(
        0.02 + 0.53 * day,
        0.02 + 0.78 * day,
        0.15 + 0.85 * day
    );

    glVertex2f(0, 250);
    glVertex2f(1000, 250);

    glColor3f(
        0.01 + 0.19 * day,
        0.01 + 0.54 * day,
        0.15 + 0.75 * day
    );

    glVertex2f(1000, 700);
    glVertex2f(0, 700);

    glEnd();
}

// Stars
void drawStars(float day)
{
    float alpha = 1.0f - day;

    if(alpha <= 0.01)
        return;

    glPointSize(3);

    glColor4f(1.0, 1.0, 0.9, alpha);

    glBegin(GL_POINTS);

    for(int i = 0; i < 100; i++)
    {
        glVertex2f(stars[i].x, stars[i].y);
    }

    glEnd();
}

// Moon
void drawMoon(float day)
{
    // Moon gradually disappears during daytime
    float alpha = 1.0f - day;

    // Moon Glow
    drawFadeCircle(
        moonX, 560, 65,
        0.7, 0.7, 1.0,
        alpha * 0.20f
    );

    // Main Moon
    drawFadeCircle(
        moonX, 560, 42,
        1.0, 1.0, 0.85,
        alpha
    );

    // Moon Craters
    drawFadeCircle(
        moonX - 15, 570, 6,
        0.65, 0.65, 0.60,
        alpha
    );

    drawFadeCircle(
        moonX + 15, 545, 8,
        0.65, 0.65, 0.60,
        alpha
    );

    drawFadeCircle(
        moonX + 10, 575, 4,
        0.65, 0.65, 0.60,
        alpha
    );
}

// Hills
void drawHills(float day)
{
    glColor3f(
        0.02 + 0.13 * day,
        0.10 + 0.35 * day,
        0.12 + 0.13 * day
    );

    glBegin(GL_POLYGON);

    glVertex2f(0, 250);
    glVertex2f(0, 330);
    glVertex2f(150, 380);
    glVertex2f(300, 300);
    glVertex2f(470, 365);
    glVertex2f(650, 290);
    glVertex2f(820, 360);
    glVertex2f(1000, 300);
    glVertex2f(1000, 250);

    glEnd();
}

// River
void drawRiver(float day)
{
    // River water
    glBegin(GL_QUADS);

    glColor3f(
        0.01 + 0.04 * day,
        0.05 + 0.35 * day,
        0.20 + 0.45 * day
    );

    glVertex2f(0, 80);
    glVertex2f(1000, 80);

    glColor3f(
        0.02 + 0.13 * day,
        0.08 + 0.42 * day,
        0.25 + 0.45 * day
    );

    glVertex2f(1000, 270);
    glVertex2f(0, 270);

    glEnd();

    // Moonlight Reflection
    float reflectionAlpha = 0.45f * (1.0f - day);

    glColor4f(1.0, 0.85, 0.35, reflectionAlpha);

    glLineWidth(3);

    glBegin(GL_LINES);

    for(int i = 0; i < 14; i++)
    {
        float x = moonX + sin(waveTime + i) * 35;
        float y = 245 - i * 12;

        glVertex2f(x - 15, y);
        glVertex2f(x + 15, y);
    }

    glEnd();

    // Slow Moving River Waves
    glLineWidth(2);

    for(int j = 0; j < 12; j++)
    {
        glColor3f(
            0.15 + 0.40 * day,
            0.35 + 0.40 * day,
            0.65 + 0.30 * day
        );

        glBegin(GL_LINE_STRIP);

        for(int i = 0; i <= 1000; i += 10)
        {
            float y = 95 + j * 13
                + sin(i * 0.025 + waveTime + j) * 4;

            glVertex2f(i, y);
        }

        glEnd();
    }
}

// River Bank
void drawBank(float day)
{
    glColor3f(
        0.04 + 0.21 * day,
        0.10 + 0.30 * day,
        0.04 + 0.08 * day
    );

    glBegin(GL_POLYGON);

    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 85);
    glVertex2f(750, 105);
    glVertex2f(500, 75);
    glVertex2f(250, 110);
    glVertex2f(0, 85);

    glEnd();
}

// Tree Function
void drawTree(float x, float y, float scale, float day)
{
    // Tree Trunk
    glColor3f(
        0.015 + 0.20 * day,
        0.02 + 0.12 * day,
        0.015 + 0.04 * day
    );

    glBegin(GL_POLYGON);

    glVertex2f(x - 8 * scale, y);
    glVertex2f(x + 8 * scale, y);
    glVertex2f(x + 5 * scale, y + 125 * scale);
    glVertex2f(x - 5 * scale, y + 125 * scale);

    glEnd();

    // Tree Branches
    glLineWidth(5 * scale);

    glBegin(GL_LINES);

    glVertex2f(x, y + 75 * scale);
    glVertex2f(x - 35 * scale, y + 115 * scale);

    glVertex2f(x, y + 85 * scale);
    glVertex2f(x + 35 * scale, y + 125 * scale);

    glEnd();

    // Leaves
    float leafR = 0.01 + 0.06 * day;
    float leafG = 0.04 + 0.32 * day;
    float leafB = 0.02 + 0.06 * day;

    drawCircle(
        x, y + 145 * scale,
        35 * scale,
        leafR, leafG, leafB
    );

    drawCircle(
        x - 25 * scale, y + 125 * scale,
        27 * scale,
        leafR, leafG, leafB
    );

    drawCircle(
        x + 25 * scale, y + 125 * scale,
        27 * scale,
        leafR, leafG, leafB
    );

    drawCircle(
        x, y + 175 * scale,
        25 * scale,
        leafR, leafG, leafB
    );
}

// All Trees
void drawTrees(float day)
{
    drawTree(65, 75, 1.1, day);
    drawTree(165, 85, 0.75, day);

    drawTree(850, 80, 1.0, day);
    drawTree(950, 80, 1.2, day);
}

// Main Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Calculate Day Percentage
    float day = (moonX - 120) / 760.0f;

    if(day < 0) day = 0;
    if(day > 1) day = 1;

    // Smooth Transition
    day = day * day * (3 - 2 * day);

    drawSky(day);

    drawStars(day);

    drawMoon(day);

    drawHills(day);

    drawRiver(day);

    drawBank(day);

    drawTrees(day);

    glutSwapBuffers();
}

// Keyboard Controls
void keyboard(unsigned char key, int x, int y)
{
    if(key == 'a' || key == 'A')
        moonX -= 20;

    if(key == 'd' || key == 'D')
        moonX += 20;

    if(key == 'r' || key == 'R')
        moonX = 120;

    if(key == 27)
        exit(0);

    if(moonX < 120)
        moonX = 120;

    if(moonX > 880)
        moonX = 880;

    glutPostRedisplay();
}

// Arrow Key Controls
void specialKeys(int key, int x, int y)
{
    if(key == GLUT_KEY_LEFT)
        moonX -= 20;

    if(key == GLUT_KEY_RIGHT)
        moonX += 20;

    if(moonX < 120)
        moonX = 120;

    if(moonX > 880)
        moonX = 880;

    glutPostRedisplay();
}

// Animation
void update(int value)
{
    // Slow River Wave Animation
    waveTime += 0.025f;

    if(waveTime > 2 * PI)
        waveTime = 0;

    glutPostRedisplay();

    glutTimerFunc(30, update, 0);
}

// Initialization
void init()
{
    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, 1000, 0, 700);

    glMatrixMode(GL_MODELVIEW);

    // Enable Transparency
    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    srand(time(0));

    // Generate Random Stars
    for(int i = 0; i < 100; i++)
    {
        stars[i].x = rand() % 1000;
        stars[i].y = 300 + rand() % 380;
    }
}

// Main Function
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(1000, 700);

    glutInitWindowPosition(100, 50);

    glutCreateWindow(
        "Full Moon Night - Animated River Wallpaper"
    );

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(specialKeys);

    glutTimerFunc(30, update, 0);

    glutMainLoop();

    return 0;
}

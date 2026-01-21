#include <GL/glut.h>
#include "pixMap.h"
#include "Turtle.h"
#include <vector>
#include <stdio.h>
#include <cmath>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

GLuint bgTex, ropeTex;
RGBApixmap background, ropeImg;
Turtle turtle;

struct Rope {
    float x, y;
    float scale;
};
std::vector<Rope> ropes;

int currentSwing = 0;
int targetSwing = 0;
bool isJumping = false;
bool gameStarted = false;
const float jumpSpeed = 0.08f;

// Button area
float buttonX = 110; // center
float buttonY = 50;
float buttonW = 30;
float buttonH = 12;

void loadTexture(RGBApixmap &img, GLuint &id)
{
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img.nCols, img.nRows, 0, GL_RGBA, GL_UNSIGNED_BYTE, img.pixel);
}

void drawBackground()
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, bgTex);

    glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex2f(0,0);
        glTexCoord2f(1,0); glVertex2f(220,0);
        glTexCoord2f(1,1); glVertex2f(220,100);
        glTexCoord2f(0,1); glVertex2f(0,100);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

void drawRopes()
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, ropeTex);

    for (auto &r : ropes)
    {
        float ropeLength = 30 * r.scale;
        float ropeWidth = 2 * r.scale;
        float benchWidth = 10 * r.scale;
        float benchHeight = 3 * r.scale;

        // Rope
        glBegin(GL_QUADS);
            glTexCoord2f(0, 1); glVertex2f(r.x - ropeWidth, r.y);
            glTexCoord2f(1, 1); glVertex2f(r.x + ropeWidth, r.y);
            glTexCoord2f(1, 0); glVertex2f(r.x + ropeWidth, r.y - ropeLength);
            glTexCoord2f(0, 0); glVertex2f(r.x - ropeWidth, r.y - ropeLength);
        glEnd();

        // Bench
        glBegin(GL_QUADS);
            glTexCoord2f(0, 1); glVertex2f(r.x - benchWidth/2, r.y - ropeLength - benchHeight);
            glTexCoord2f(1, 1); glVertex2f(r.x + benchWidth/2, r.y - ropeLength - benchHeight);
            glTexCoord2f(1, 0); glVertex2f(r.x + benchWidth/2, r.y - ropeLength);
            glTexCoord2f(0, 0); glVertex2f(r.x - benchWidth/2, r.y - ropeLength);
        glEnd();
    }

    glDisable(GL_TEXTURE_2D);
}

void drawObjects()
{
    turtle.draw();
}

// 🔹 Draw Play Button (in center)
void drawPlayButton()
{
    glColor3f(0.2f, 0.6f, 0.2f); // button color
    glBegin(GL_QUADS);
        glVertex2f(buttonX - buttonW/2, buttonY - buttonH/2);
        glVertex2f(buttonX + buttonW/2, buttonY - buttonH/2);
        glVertex2f(buttonX + buttonW/2, buttonY + buttonH/2);
        glVertex2f(buttonX - buttonW/2, buttonY + buttonH/2);
    glEnd();

    // Draw text
    glColor3f(1, 1, 1);
    glRasterPos2f(buttonX - 6, buttonY - 2);
    const char* text = "PLAY";
    for (const char* c = text; *c != '\0'; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    drawBackground();

    if (gameStarted)
    {
        drawRopes();
        drawObjects();
    }
    else
    {
        drawPlayButton(); // 🔹 Only show button before game starts
    }

    glutSwapBuffers();
}

void keyboard(unsigned char key, int, int)
{
    if (gameStarted && key == 'j' && !isJumping)
    {
        if (currentSwing + 1 < ropes.size())
        {
            targetSwing = currentSwing + 1;
            isJumping = true;
        }
    }

    glutPostRedisplay();
}

void update(int)
{
    if (gameStarted && isJumping)
    {
        Rope &startRope = ropes[currentSwing];
        Rope &endRope = ropes[targetSwing];

        float ropeLength = 30 * endRope.scale;
        float benchHeight = 3 * endRope.scale;

        float dx = endRope.x - turtle.x;
        float dy = (endRope.y - ropeLength - benchHeight/2) - turtle.y;

        turtle.x += dx * jumpSpeed;
        turtle.y += dy * jumpSpeed + 0.2f * sinf((turtle.x - startRope.x)/10.0f);

        if (fabs(turtle.x - endRope.x) < 0.1f && fabs(turtle.y - (endRope.y - ropeLength - benchHeight/2)) < 0.1f)
        {
            turtle.x = endRope.x;
            turtle.y = endRope.y - ropeLength - benchHeight/2;
            currentSwing = targetSwing;
            isJumping = false;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// 🔹 Mouse click to start game
void mouse(int button, int state, int x, int y)
{
    if (!gameStarted && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        // Convert from screen to world coordinates
        float worldX = (float)x * 220.0f / 1100.0f;
        float worldY = 100.0f - (float)y * 100.0f / 500.0f;

        if (worldX >= buttonX - buttonW/2 && worldX <= buttonX + buttonW/2 &&
            worldY >= buttonY - buttonH/2 && worldY <= buttonY + buttonH/2)
        {
            gameStarted = true; // start the game
        }
    }
}

void myInit()
{
    glClearColor(0.5, 0.8, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 220, 0, 100);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (!background.readBMPFile("Project/pictures/forest.bmp", 0))
    {
        printf("Failed to load forest.bmp\n");
        exit(-1);
    }
    loadTexture(background, bgTex);

    if (!ropeImg.readBMPFile("Project/pictures/rope.bmp", 0))
    {
        printf("Failed to load rope.bmp\n");
        exit(-1);
    }
    loadTexture(ropeImg, ropeTex);

    turtle.loadSprite("Project/pictures/turtle.bmp");

    ropes.push_back({50, 100, 1.0f});
    ropes.push_back({90, 95, 0.85f});
    ropes.push_back({130, 90, 0.7f});
    ropes.push_back({170, 85, 0.55f});
    ropes.push_back({210, 80, 0.45f});

    float ropeLength = 30 * ropes[0].scale;
    float benchHeight = 3 * ropes[0].scale;
    turtle.x = ropes[0].x;
    turtle.y = ropes[0].y - ropeLength - benchHeight/2;
    turtle.width = 4 * ropes[0].scale;
    turtle.height = 4 * ropes[0].scale;

    // 🔊 Play background sound as soon as program runs
   PlaySound(TEXT("Project/pictures/forest.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1100, 500);
    glutCreateWindow("Turtle Rope Swing Game");

    myInit();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}
#include <GL/glut.h>
#include "pixMap.h"
#include "Mario.h"
#include "sound.h"
#include "Ladder.h"
#include "Cup.h"
#include "Obstacle.h"

GLuint bgTex;
RGBApixmap background;
Mario mario;

// Game objects
Ladder ladder(40, 10, 10, 30);   // Ladder at (40,10) width 10 height 30
Cup cup(85, 80, 10);             // Cup at (85,80) size 10
Obstacle spider(50, 50, 10, 10); // Spider at (50,50) size 10

// Load texture from RGBApixmap
void loadTexture(RGBApixmap &img, GLuint &id)
{
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img.nCols, img.nRows, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, img.pixel);
}

// Draw background
void drawBackground()
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, bgTex);

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0);
    glVertex2f(0, 0);
    glTexCoord2f(1, 0);
    glVertex2f(100, 0);
    glTexCoord2f(1, 1);
    glVertex2f(100, 100);
    glTexCoord2f(0, 1);
    glVertex2f(0, 100);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

// Draw all game objects
void drawObjects()
{
    ladder.draw();
    cup.draw();
    spider.draw();
}

// Display callback
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawBackground();
    drawObjects();
    mario.draw(); // Draw Mario on top

    glutSwapBuffers();
}
// Check collision between two rectangles
bool isColliding(float x1, float y1, float w1, float h1,
                 float x2, float y2, float w2, float h2) {
    return (x1 < x2 + w2 && x1 + w1 > x2 &&
            y1 < y2 + h2 && y1 + h1 > y2);
}


void checkCollisions()
{
    float marioW = 5, marioH = 5;
    float cupW = cup.size, cupH = cup.size;
    float spiderW = spider.width, spiderH = spider.height;

    // Check win
    if (isColliding(mario.x, mario.y, marioW, marioH,
                    cup.x, cup.y, cupW, cupH))
    {
        printf("You win!\n");
        exit(0);
    }

    // Check death
    if (isColliding(mario.x, mario.y, marioW, marioH,
                    spider.x, spider.y, spiderW, spiderH))
    {
        printf("Game Over! Mario Died!\n");
        exit(0);
    }
}

// Keyboard input
void keyboard(unsigned char key, int, int)
{
    const float minX = 0, maxX = 95;
    const float minY = 0, maxY = 95;
    const float step = 5;

    switch (key)
    {
    case 'b': // left
        mario.x -= step;
        if (mario.x < minX) mario.x = minX;
        mario.state = Mario::RUN1;
        break;

    case 'f': // right
        mario.x += step;
        if (mario.x > maxX) mario.x = maxX;
        mario.state = Mario::RUN2;
        break;

    case 'u': // climb ladder
        if (mario.x >= ladder.x && mario.x <= ladder.x + ladder.width &&
            mario.y >= ladder.y && mario.y <= ladder.y + ladder.height)
        {
            mario.y += step;
            if (mario.y > maxY) mario.y = maxY;
            mario.state = Mario::CLIMB;
        }
        break;

    case 'j': // jump
        mario.y += step;
        if (mario.y > maxY) mario.y = maxY;
        mario.state = Mario::JUMP;
        playSound("./pictures/mario_jump.wav");
        break;

    case 's': // down
        mario.y -= step;
        if (mario.y < minY) mario.y = minY;
        mario.state = Mario::STAND;
        playSoundLoop("./pictures/mario_theme.wav");
        break;
    }

    // After moving Mario
checkCollisions();


    glutPostRedisplay();
}

void updateObstacles(int)
{
    spider.move(0, 100, 0, 100); // Now works!
    checkCollisions();
    glutPostRedisplay();
    glutTimerFunc(50, updateObstacles, 0);
}

// Initialize OpenGL and game objects
void myInit()
{
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 100, 0, 100);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Load textures
    ladder.loadTexture("./pictures/ladder.bmp");
    cup.loadTexture("./pictures/download.bmp");
    spider.loadTexture("./pictures/spider.bmp");
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Mario Game with Ladder, Cup & Spider");

    myInit();

    // Load background
    if (!background.readBMPFile("pictures/bg.bmp", 0))
    {
        printf("Failed to load background BMP.\n");
        return -1;
    }
    loadTexture(background, bgTex);

    // Load Mario sprites
    mario.loadSprites();

    // Start background music automatically
    playSoundLoop("./pictures/mario_theme.wav");

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(50, updateObstacles, 0); // update spider position
    glutMainLoop();

    return 0;
}

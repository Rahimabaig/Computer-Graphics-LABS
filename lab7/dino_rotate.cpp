#include <GL/glut.h>
#include <math.h>
#define PI 3.1415926535898

void drawDino(void); // draws the dino from file (assumed given)
void transformDinos(void);

void myDisplay(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    drawDino();          // draw single dino
    transformDinos();    // draw transformed dinos
    glFlush();
}

void transformDinos(void)
{
    const int numMotifs = 12;
    const float H = 200.0f;   // shift along y-axis
    float theta;

    // ---------- (a) Circular arrangement ----------
    for (int i = 0; i < numMotifs; i++)
    {
        glPushMatrix();
        theta = i * 360.0 / numMotifs; // compute rotation angle
        glRotatef(theta, 0.0, 0.0, 1.0); // rotate around origin
        glTranslatef(0.0, H, 0.0);       // move outward along Y-axis
        drawDino();                       // draw dino
        glPopMatrix();
    }

    // ---------- (b) Mirrored arrangement ----------
    for (int i = 0; i < numMotifs; i++)
    {
        glPushMatrix();
        theta = i * 360.0 / numMotifs;   // compute rotation
        glRotatef(theta, 0.0, 0.0, 1.0); // T1: rotate at origin by θ
        glTranslatef(0.0, H, 0.0);       // T2: translate along Y-axis
        glRotatef(-theta, 0.0, 0.0, 1.0); // T3: rotate back by -θ
        drawDino();                      // draw mirrored dino
        glPopMatrix();
    }
}

void drawDino(void)
{
    // You can load dino.dat or use a simple polygon for testing
    glBegin(GL_POLYGON);
    glVertex2f(-10, 0);
    glVertex2f(0, 20);
    glVertex2f(10, 0);
    glEnd();
}

void main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);
    glutCreateWindow("Dino Transform Example");
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glColor3f(0.0, 0.0, 0.0);
    gluOrtho2D(-320, 320, -240, 240);
    glutDisplayFunc(myDisplay);
    glutMainLoop();
}

#include <GL/glut.h>
#include <cmath>
#include<iostream>
using namespace std;
int screen_width=600, screen_height=500;

//// -------------------- TURTLE SETUP --------------------
float xPos = 0.0f, yPos = 0.0f;
float angle = 0.0f; // in degrees
bool penDown = true;

void penUp() { penDown = false; }
void penDownF() { penDown = true; }

void forward(float distance) {
   float rad = angle * 3.14159265f / 180.0f;
   float newX = xPos + distance * cos(rad);
   float newY = yPos + distance * sin(rad);

   if (penDown) {
       glBegin(GL_LINES);
       glVertex2f(xPos, yPos);
       glVertex2f(newX, newY);
       glEnd();
   }

   xPos = newX;
   yPos = newY;
}

void right(float degrees) { angle -= degrees; }
void left(float degrees) { angle += degrees; }

void moveTo(float x, float y, float a = 0.0f) {
   xPos = x;
   yPos = y;
   angle = a;
   penUp();
}

void flakeMotif(float L) {
    moveTo(0.0, 0.1 * L);
    left(0);
    penDownF();
    forward(2 * L);
    left(60);
    forward(1 * L);
    left(270);
    forward(0.2 * L);
    left(270);
    forward(0.9 * L);
    left(120);
    forward(1 * L);
    left(60);
    forward(0.9 * L);
    left(270);
    forward(0.2 * L);
    left(270);
    forward(0.8 * L);
    left(120);
    forward(1 * L);
    left(330);
    forward(0.2 * L);
    left(30);
}
void flakeonespoke(){
    flakeMotif(1);
    glScalef(1.0,-1.0,1.0);
    flakeMotif(1);
    glScalef(1.0,-1.0,1.0);
    
}

void drawflake() {
    glPushMatrix();
    
    for(int i=0;i<6;i++){
        glRotatef(60.0,0.0,0.0,1.0);
        flakeonespoke();
    }
    glPopMatrix();
    glutSwapBuffers();
}

void mydisplay(){
    glClear(GL_COLOR_BUFFER_BIT);
    drawflake();
    glutSwapBuffers();
}


void myinit(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10,10,-10,10);
    glClearColor(1,1,1,1);
    glColor3f(0.0,0.0,0.0);
}

int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE|GLUT_RGB);
    glutInitWindowSize(screen_width,screen_height);
    glutInitWindowPosition(100,100);
    glutCreateWindow("Turtle Graphcs");
    myinit();

    glutDisplayFunc(mydisplay);
    
    glutMainLoop();

    return 0;
}

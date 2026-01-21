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

/// --------------example 3.5.2(a) & (b) -----------
// void mydisplay(){
//     glClear(GL_COLOR_BUFFER_BIT);
//     moveTo(100,100);
//     for(int i=1;i<=4;i++){
//         penDownF();
//         forward(10*10);
//         left(90);
//         forward(3*10);
//         left(90);
//         forward(3*10);
//         left(90);
//     }
//     glFlush();

// }




void mydisplay() {
    glClear(GL_COLOR_BUFFER_BIT);
    moveTo(100, 50, 0); 
    for (int i=1; i<5;i++){
        penDownF();
        left(90);
        forward(90*i);  
        left(90);
        forward(90*i);
        left(90);
        forward(90*i);
        left(90);
        forward(90*i);
        penUp();
        forward(90);
    }


     glFlush();
 }
/// ----------- fig 3.5.1(b) ---------

// void mydisplay() {
//     glClear(GL_COLOR_BUFFER_BIT);
//     moveTo(screen_width/2,screen_height/2,0); 
//     for (int i=1; i<=5;i++){
//     penDownF();
//     forward(30*i);
//     right(90);
//     forward((30*i)+15);
//     right(90);
//     forward((30*i)+30);
//     right(90);
//     }
//     glFlush();
// }

/// ---------- fig 3.5.2 ----------//
// void mydisplay() {
//     glClear(GL_COLOR_BUFFER_BIT);
//     moveTo(screen_width/2,screen_height/2,0); 
//     left(60);
//     for (int i=1; i<4;i++){
//     penDownF();
//     forward(30);
//     left(60);
//     forward(30);
//     left(120);
//     forward(30);
//     left(60);
//     forward(30);
//     }
//     glFlush();
// }

void myinit(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,screen_width,0,screen_height);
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

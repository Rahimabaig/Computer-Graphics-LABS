#include <GL/glut.h>
#include<math.h>

int screen_width=600, screen_height=500;
float deg = 0.0f;


void tooth0(){
    glColor3f(0.0,0.0,0.0);
    glBegin(GL_LINE_STRIP);
        glVertex2f(0.0, 0.0);
        glVertex2f(0.2, 0.2);
        glVertex2f(0.6, 0.2);
        glVertex2f(0.6, 0.8);
        glVertex2f(0.2, 0.8);
        glVertex2f(0.0, 1.0);
    glEnd();
 }

void tooth1(double r){
    double rad = 15.0 * 3.1416/180.0;
    double sin_15 = r*sin(rad); 
    double cos_15 = r*cos(rad); 

    glPushMatrix();
        glTranslatef(cos_15,-sin_15,0.0);
        glScalef(0.1,0.1,1.0);
        tooth0();
    glPopMatrix();
}

void gear(double r){
    glPushMatrix();
    for(int i=1;i<=30;++i){
    tooth1(r);
    glRotatef(12.0,0.0,0.0,1.0);
    }
   glPopMatrix();

}

 void display(){
    
    glClear(GL_COLOR_BUFFER_BIT);
    glPushMatrix();
        glTranslatef(0.0, 0.0, 0.0); 
        gear(0.5);
    glPopMatrix();

  glutSwapBuffers();
}

void myinit(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1,1,-1,1);
    glClearColor(1.0,1.0,1.0,1.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50,50);
    glutInitWindowSize(screen_width,screen_height);
    glutCreateWindow("wheel");
    myinit();
    glutDisplayFunc(display);
    // glutIdleFunc(move);
    glutMainLoop();
}

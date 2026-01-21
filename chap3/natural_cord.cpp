#include <GL/glut.h>
#include <math.h>

void mydisplay(void){
    glClear(GL_COLOR_BUFFER_BIT);
   
    glBegin(GL_LINE_STRIP);
    for (GLfloat x=-4.0; x<4.0; x+=0.01){
        GLfloat y = sin(3.14159*x )/(3.14159*x);
        glVertex2f(x,y);

    }
    glEnd();
    glFlush();
}

void myinit(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-5.0,5.0,-0.3,1.0);
    glViewport(0,640,0,480);
    glClearColor(1.0,1.0,1.0,1.0);
    glColor3f(0.0f,0.0f,0.0f);
}
int main(int argc,char**argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE|GLUT_RGB);
    glutInitWindowSize(640,480);
    glutCreateWindow("natural cordinate");
    myinit();
    glutDisplayFunc(mydisplay);
    glutMainLoop();
}
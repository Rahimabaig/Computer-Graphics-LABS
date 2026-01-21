#include <GL/glut.h>

void display(){
    glClearColor(0.9, 0.9, 0.9, 1.0);
    glClear(GL_COLOR_BUFFER_BIT); //clear the screen
    glFlush();
}


int main(int argc,char** argv){

    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(300,300);
    glutInitWindowPosition(100,100);
    glutCreateWindow("Show Window");
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
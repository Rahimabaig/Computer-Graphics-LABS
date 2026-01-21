
#include <GL/glut.h>

void display() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glColor3f(0.0, 0.0, 0.0);
    glPointSize(5.5f);

    // draw point
    glBegin(GL_TRIANGLE_STRIP);
        glVertex2f(1,3);
        glVertex2f(1.5,3.2);
        glVertex2f(1.3,3.6);
        glVertex2f(1.5,3.2);
        glVertex2f(1.8,3.8);
        glVertex2f(1.9,3.1);
        glVertex2f(2.2,3.7);
        glVertex2f(2.3,2.9);
        glVertex2f(2.6,3.2);
        glVertex2f(2.5,2.6);
       
    glEnd();


    glBegin(GL_LINES);
        glVertex2f(1.8,3.8);
        glVertex2f(2,4.8);
        glVertex2f(2.2,3.7);
        glVertex2f(2.6,4.5);
        glVertex2f(2.6,4.5);
        glVertex2f(2,4.8);
    glEnd();

    glBegin(GL_TRIANGLE_STRIP);
        glVertex2f(2.6,4.5);
        glVertex2f(2,4.8);
        glVertex2f(3.4,5.2);
        glVertex2f(3.1,6);
        glVertex2f(4.5,5.3);
        glVertex2f(4.9,6.8);
        glVertex2f(3.1,6);
        glVertex2f(4,6.8);
        glVertex2f(4.9,6.8);
        glVertex2f(4,7.3);
        glVertex2f(4,6.8);
        glVertex2f(3.6,7.3);
    glEnd();

    glBegin(GL_LINE_STRIP);
        glVertex2f(4.9,6.8);
        glVertex2f(4.5,5.3);
        glVertex2f(5.3,5.3);
        glVertex2f(4.9,6.8);
        glVertex2f(5.5,6.7);
        glVertex2f(5.5,5.6);
        glVertex2f(5.7,5.3);
        glVertex2f(5.3,5.3);
        glVertex2f(5.7,5.3);
        glVertex2f(6.6,6.1);
        glVertex2f(5.5,6.7);
        glVertex2f(6.6,6.1);
        glVertex2f(7,5.5);
        glVertex2f(7.1,5);
        glVertex2f(7.3,4.8);
        glVertex2f(5.7,5.3);

        

    glEnd();

    glBegin(GL_TRIANGLE_STRIP);
        glVertex2f(5.7,5.3);
        glVertex2f(5.,5.3);
        glVertex2f(5.3,4.8);
        glVertex2f(4.5,5);


    glEnd();

    
    
    glFlush();
}

void init(){
    gluOrtho2D(0,10,0,10);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutCreateWindow("OpenGL Setup Test");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}



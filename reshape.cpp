#include <GL/glut.h>
int width = 600, height = 400;

void display() {
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1, 0, 0);
    glBegin(GL_TRIANGLES);
        glVertex2f(150, 150);   
        glVertex2f(250, 150);   
        glVertex2f(200, 300);  
    glEnd();

    glFlush();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0.0, 600.0, 0.0, 400.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glutPostRedisplay();
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(width, height);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Resizable Triangle");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    reshape(width, height);

    glutMainLoop();
    return 0;
}

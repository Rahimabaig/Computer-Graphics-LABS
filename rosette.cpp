#include <GL/glut.h>
#include <cmath>
#define M_PI 3.14159265358979323846


int N = 30;   // number of polygon vertices

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    float R = 500.0f;   // radius
    float cx = 800.0f, cy = 800.0f;

    // Compute vertices
    float x[120], y[120];
    for (int i = 0; i < N; i++) {
        float angle = 2.0f * M_PI * i / N;
        x[i] = cx + R * cos(angle);
        y[i] = cy + R * sin(angle);
    }

    // Draw polygon outline
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < N; i++)
        glVertex2f(x[i], y[i]);
    glEnd();

    // Draw all-to-all connections
    glBegin(GL_LINES);
    for (int i = 0; i < N; i++) {
        for (int j = i+1; j < N; j++) {
            glVertex2f(x[i], y[i]);
            glVertex2f(x[j], y[j]);
        }
    }
    glEnd();

    glFlush();
}

void init() {
    glClearColor(1, 1, 1, 1);  // white background
    glColor3f(0, 0, 0);        // black lines
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,1800,0,1800);  // 2D view
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Polygon with Connected Vertices");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

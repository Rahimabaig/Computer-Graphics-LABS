#include <GL/glut.h>
#include <cstdlib>
#include <cmath>

class Bhoot {
public:
    float x, y;      // position
    float size;      // general size
    float dx, dy;    // velocity

    Bhoot() {
        x = randomInterval(5.0f, 95.0f); 
        y = randomInterval(5.0f, 95.0f);
        size = 5.0f;
        dx = randomInterval(-0.5f, 0.5f);
        dy = randomInterval(-0.5f, 0.5f);
    }

    void draw() {
        drawBodyAndHead();
        drawEyes();
    }

    void move(float minX, float maxX, float minY, float maxY) {
        x += dx;
        y += dy;

        // Bounce off edges (use x - size and x + size for proper collision)
        if (x - size < minX || x + size > maxX) dx = -dx;
        if (y - size < minY || y + size > maxY) dy = -dy;
    }

private:
    void drawBodyAndHead() {
        glColor3f(0.6f, 0.0f, 0.3f); // maroon color
        glBegin(GL_POLYGON);

        // semicircle head (top half)
        for (float a = 3.14159f; a >= 0; a -= 0.1f) {
            glVertex2f(x + size * cos(a), y + size + size * sin(a));
        }

        // wavy body bottom
        glVertex2f(x + size, y);              
        glVertex2f(x + 0.5f*size, y - 0.5f*size); 
        glVertex2f(x, y - 0.25f*size);         // slightly above center for smoothness
        glVertex2f(x - 0.5f*size, y - 0.5f*size);
        glVertex2f(x - size, y);              

        glEnd();
    }

    void drawEyes() {
        glColor3f(0.0f, 0.0f, 1.0f); // blue eyes
        glPointSize(3);
        glBegin(GL_POINTS);
        glVertex2f(x - 0.25f*size, y + size); // left eye
        glVertex2f(x + 0.25f*size, y + size); // right eye
        glEnd();
    }

    float randomInterval(float a, float b) {
        return a + static_cast<float>(rand()) / RAND_MAX * (b - a);
    }
};

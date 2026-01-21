#pragma once
#include <GL/glut.h>
#include "pixMap.h"

class Ladder {
public:
    float x, y;
    float width, height;

    GLuint tex;

    Ladder(float xx, float yy, float w, float h) {
        x = xx; y = yy; width = w; height = h;
    }

    void loadTexture(const char* filename) {
        RGBApixmap img;
        img.readBMPFile(filename, 0);
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img.nCols, img.nRows, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, img.pixel);
    }

    void draw() {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex);

        glBegin(GL_QUADS);
            glTexCoord2f(0,0); glVertex2f(x, y);
            glTexCoord2f(1,0); glVertex2f(x + width, y);
            glTexCoord2f(1,1); glVertex2f(x + width, y + height);
            glTexCoord2f(0,1); glVertex2f(x, y + height);
        glEnd();

        glDisable(GL_TEXTURE_2D);
    }
};

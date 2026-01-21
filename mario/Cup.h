#pragma once
#include <GL/glut.h>
#include "pixMap.h"

class Cup {
public:
    float x, y, size;
    GLuint texture;

    Cup(float _x=0, float _y=0, float _size=10) : x(_x), y(_y), size(_size) {}

    void loadTexture(const char* filename) {
        RGBApixmap img;
        img.readBMPFile(filename, 0);
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img.nCols, img.nRows, 0, GL_RGBA, GL_UNSIGNED_BYTE, img.pixel);
    }

    void draw() {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texture);
        glBegin(GL_QUADS);
            glTexCoord2f(0,0); glVertex2f(x, y);
            glTexCoord2f(1,0); glVertex2f(x + size, y);
            glTexCoord2f(1,1); glVertex2f(x + size, y + size);
            glTexCoord2f(0,1); glVertex2f(x, y + size);
        glEnd();
        glDisable(GL_TEXTURE_2D);
    }
};

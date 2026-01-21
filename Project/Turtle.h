#pragma once
#include <GL/glut.h>
#include "pixMap.h"

class Turtle {
public:
    float x, y;
    float width = 4, height = 4; // default size
    GLuint tex;

    Turtle() { x = y = 0; }

    void loadSprite(const char* filename)
    {
        RGBApixmap img;
        if (!img.readBMPFile(filename, 0))
        {
            printf("Failed to load turtle sprite\n");
            return;
        }
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img.nCols, img.nRows, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, img.pixel);
    }

    void draw()
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex);

        glBegin(GL_QUADS);
            glTexCoord2f(0,0); glVertex2f(x - width, y - height);
            glTexCoord2f(1,0); glVertex2f(x + width, y - height);
            glTexCoord2f(1,1); glVertex2f(x + width, y + height);
            glTexCoord2f(0,1); glVertex2f(x - width, y + height);
        glEnd();

        glDisable(GL_TEXTURE_2D);
    }
};

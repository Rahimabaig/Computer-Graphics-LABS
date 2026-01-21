#pragma once
#include <GL/glut.h>
#include "pixMap.h"

class Mario {
public:
    enum State { STAND, RUN1, RUN2, JUMP, CLIMB } state;
    float x, y;
    GLuint textures[5]; 

    Mario() {
        x = 10; y = 10;
        state = STAND;
    }

   void loadSprites() {
        RGBApixmap img;
        img.readBMPFile("pictures/MarioStanding.bmp", 0); makeTexture(img, textures[STAND]);
        img.readBMPFile("pictures/MarioRun1.bmp", 0); makeTexture(img, textures[RUN1]);
        img.readBMPFile("pictures/MarioRun2.bmp", 0); makeTexture(img, textures[RUN2]);
        img.readBMPFile("pictures/MarioJump.bmp", 0); makeTexture(img, textures[JUMP]);
        img.readBMPFile("pictures/MarioStanding.bmp", 0); makeTexture(img, textures[CLIMB]); 
    }

    void draw() {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textures[state]);

        float w = 5, h = 5;
        glBegin(GL_QUADS);
            glTexCoord2f(0,0); glVertex2f(x - w, y - h);
            glTexCoord2f(1,0); glVertex2f(x + w, y - h);
            glTexCoord2f(1,1); glVertex2f(x + w, y + h);
            glTexCoord2f(0,1); glVertex2f(x - w, y + h);
        glEnd();
        glDisable(GL_TEXTURE_2D);
    }

private:
    void makeTexture(RGBApixmap &img, GLuint &id) {
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img.nCols, img.nRows, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, img.pixel);
    }
};

#pragma once
#include <GL/glut.h>
#include <malloc.h>
#include <math.h>
#include <fstream>
#include <string>
#include <assert.h>
#include <cstdio>
#include <iostream>

using std::string;
using std::cout;
using std::endl;

typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long  ulong;

// ********** mRGBA class **********
class mRGBA {
public:
    unsigned char r, g, b, a;
    mRGBA() { r = g = b = 0; a = 255; }
    mRGBA(const mRGBA &p) { r = p.r; g = p.g; b = p.b; a = p.a; }
    mRGBA(unsigned char rr, unsigned char gg, unsigned char bb, unsigned char aa) {
        r = rr; g = gg; b = bb; a = aa;
    }
    void set(unsigned char rr, unsigned char gg, unsigned char bb, unsigned char aa) {
        r = rr; g = gg; b = bb; a = aa;
    }
};

// ********** Helper Functions **********
unsigned short getShort(FILE *fp);
unsigned long getLong(FILE *fp);
void fskip(FILE *fp, int num_bytes);
float fx(float x, float a0, float a1);

// ********** RGBApixmap class **********
class RGBApixmap {
public:    mRGBA *pixel;  // array of pixels

public:
    int nRows, nCols;

    RGBApixmap() { nRows = nCols = 0; pixel = nullptr; }
    RGBApixmap(int rows, int cols) {
        nRows = rows;
        nCols = cols;
        pixel = new mRGBA[rows * cols];
    }
    void freeIt() {
        delete[] pixel;
        pixel = nullptr;
        nRows = nCols = 0;
    }

    // Core functions
    void mDraw();  // implemented below
    int mRead(int x, int y, int wid, int ht);

    void setPixel(int x, int y, mRGBA color);
    mRGBA getPixel(int x, int y);

    int readBMPFile(string fname, float para);
    void setChromaKey(int r, int g, int b);
    RGBApixmap& rotateImage();  
    int writeBMPFile(string fname);
};

// ===================================================
// ============== IMPLEMENTATIONS ====================
// ===================================================

unsigned short getShort(FILE *fp) {
    char ic;
    unsigned short ip;

    ic = fgetc(fp);
    ip = ic; // low-order byte

    ic = fgetc(fp);
    ip |= ((unsigned short)ic << 8);

    return ip;
}

unsigned long getLong(FILE *fp) {
    unsigned long ip = 0;
    char ic;
    unsigned char uc;

    ic = fgetc(fp); uc = ic; ip = uc;
    ic = fgetc(fp); uc = ic; ip |= ((unsigned long)uc << 8);
    ic = fgetc(fp); uc = ic; ip |= ((unsigned long)uc << 16);
    ic = fgetc(fp); uc = ic; ip |= ((unsigned long)uc << 24);

    return ip;
}

void fskip(FILE *fp, int num_bytes) {
    for (int i = 0; i < num_bytes; i++)
        fgetc(fp);
}

float fx(float x, float a0, float a1) {
    float t = x / a1;
    return a0 * exp(-(t * t));
}

// =================== RGBApixmap ====================

void RGBApixmap::mDraw() {
    if (nRows == 0 || nCols == 0)
        return;

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glDrawPixels(nCols, nRows, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
}

int RGBApixmap::mRead(int x, int y, int wid, int ht) {
    nRows = ht;
    nCols = wid;
    pixel = new mRGBA[nRows * nCols];
    if (!pixel) return -1;

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glReadPixels(x, y, nCols, nRows, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
    return 0;
}

void RGBApixmap::setPixel(int x, int y, mRGBA color) {
    if (x >= 0 && x < nCols && y >= 0 && y < nRows)
        pixel[nCols * y + x] = color;
}

mRGBA RGBApixmap::getPixel(int x, int y) {
    assert(x >= 0 && x < nCols);
    assert(y >= 0 && y < nRows);
    return pixel[nCols * y + x];
}

int RGBApixmap::readBMPFile(string fname, float para) {
    FILE *fp;

    int row, col, numPadBytes, nBytesInRow;
    unsigned long numCols, numRows;
    unsigned short bitsPerPixel;

    if ((fp = fopen(fname.c_str(), "rb")) == NULL) {
        printf("Error opening file %s.\n", fname.c_str());
        exit(1);
    }

    if (fgetc(fp) != 'B' || fgetc(fp) != 'M') {
        fclose(fp);
        printf("%s is not a bitmap file.\n", fname.c_str());
        exit(1);
    }

    getLong(fp); 
    getShort(fp); 
    getShort(fp);
    getLong(fp); 
    getLong(fp); 
    numCols = getLong(fp);
    numRows = getLong(fp);
    getShort(fp);
    bitsPerPixel = getShort(fp);
    getLong(fp); 
    getLong(fp); 
    getLong(fp); 
    getLong(fp); 
    getLong(fp); 
    getLong(fp); 

    if (bitsPerPixel != 24) {
        printf("Error: bitsPerPixel not 24\n");
        exit(1);
    }

    nBytesInRow = ((3 * numCols + 3) / 4) * 4;
    numPadBytes = nBytesInRow - 3 * numCols;

    this->nRows = numRows;
    this->nCols = numCols;
    this->pixel = new mRGBA[nRows * nCols];
    if (!this->pixel) return 0;

    long count = 0;
    for (row = 0; row < numRows; row++) {
        for (col = 0; col < numCols; col++) {
            int r, g, b;
            b = fgetc(fp);
            g = fgetc(fp);
            r = fgetc(fp);

            pixel[count].r = r;
            pixel[count].g = g;
            pixel[count].b = b;
            pixel[count].a = 255;
            count++;
        }
        fskip(fp, numPadBytes);
    }

    fclose(fp);
    return 1;
}

void RGBApixmap::setChromaKey(int r, int g, int b) {
    long count = 0;
    for (int row = 0; row < this->nRows; row++) {
        for (int col = 0; col < this->nCols; col++) {
            mRGBA &p = pixel[count];
            if (p.r == r && p.g == g && p.b == b)
                pixel[count].a = 0;
            else
                pixel[count].a = 255;
            count++;
        }
    }
}

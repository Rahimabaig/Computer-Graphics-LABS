#include <GL/glut.h>
#include <string>
using namespace std;

int screen_width = 600, screen_height = 400;
int x_cordinate = 120, y_cordinate = 150;
bool draw_mountain = false;

void bitmap_output(int x, int y, string s, void *font) {
    int len, i;
    glRasterPos2i(x, y);
    len = s.length();
    for (i = 0; i < len; i++) {
        glutBitmapCharacter(font, s[i]);
    }
}

void display(){
    glClearColor(1,1,1,1);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3i(0,0,0);
    bitmap_output(x_cordinate, y_cordinate+60, "This is written in a GLUT bitmap font.", GLUT_BITMAP_TIMES_ROMAN_24);

    glFlush();
}


void myinit(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,screen_width,0,screen_height);
    glClearColor(1, 1 ,1 , 1);
}   

int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE|GLUT_RGB);
    glutInitWindowSize(screen_width,screen_height);
    glutInitWindowPosition(100,100);
    glutCreateWindow("Keyboard Function");
    myinit();

    glutDisplayFunc(display);
    glutMainLoop();

    return 0;

}

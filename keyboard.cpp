#include <GL/glut.h>
int screen_width=600, screen_height=400;
int x_cordinate=120, y_cordinate=150;
bool draw_mountain = false;

void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.6f, 0.3f, 0.0f);
    if(draw_mountain){
        glBegin(GL_TRIANGLES);
            glVertex2i(x_cordinate,y_cordinate);
            glVertex2i(x_cordinate+120,y_cordinate);
            glVertex2i(x_cordinate+60,y_cordinate+150);
        glEnd();

        glBegin(GL_TRIANGLES);
            glVertex2i(x_cordinate+120,y_cordinate);
            glVertex2i(x_cordinate+240,y_cordinate);
            glVertex2i(x_cordinate+180,y_cordinate+150);
        glEnd();

        glBegin(GL_TRIANGLES);
            glVertex2i(x_cordinate+240,y_cordinate);
            glVertex2i(x_cordinate+360,y_cordinate);
            glVertex2i(x_cordinate+300,y_cordinate+150);
        glEnd();
    } 
    glFlush();
}


void mykeys(unsigned char key, int x, int y){
    if(key == 'q'){
        exit(0);
    }

    if(key == 'm'){
        draw_mountain = true;
    }

    glutPostRedisplay();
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
    glutKeyboardFunc(mykeys);
    glutMainLoop();

    return 0;

}
#include <GL/glut.h>
int screen_width=600, screen_height=400;

void mydisplay(){
    glClearColor(1,1,1,1);
    // glClear(GL_COLOR_BUFFER_BIT);
    glFlush();
}

void draw_dot(int x, int y){
    glColor3i(0,0,0);
    glPointSize(5);

    glBegin(GL_POINTS);
    glVertex2i(x,y);
    glEnd();
}

void mousetodrawdot(int button, int state, int x, int y){
    if(state!=GLUT_DOWN)return;

    if(button == GLUT_LEFT_BUTTON){
        draw_dot(x,screen_height -y);
    }

    else if(button == GLUT_RIGHT_BUTTON){
        glClear(GL_COLOR_BUFFER_BIT);
        glFlush();
        
    }
    glutPostRedisplay();
}

void myinit(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, screen_width, 0, screen_height);
}

int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE|GLUT_RGB);
    glutInitWindowSize(screen_width,screen_height);
    glutInitWindowPosition(100,100);
    glutCreateWindow("Draw Dot With Mouse");
    myinit();

    glutDisplayFunc(mydisplay);
    glutMouseFunc(mousetodrawdot);
    
    glutMainLoop();

    return 0;
}
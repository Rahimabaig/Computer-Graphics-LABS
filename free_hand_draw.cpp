
// FREE HAND DRAWING WITH FAT BRUSH ///

#include <GL/glut.h>
#include <vector>

int screenwidth = 680 , screenheight = 450;
std::vector<std::pair<int, int>> brushpoints;

int r=0 , g=0 , b=0;
int brushsize = 3;

inline int converty(int a){
    int y= screenheight -a;
    return y;
}

void mydisplay(){
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(r,g,b);
    glPointSize(brushsize);
    glBegin(GL_POINTS);
    for(auto &p : brushpoints){
        glVertex2i(p.first, p.second);
    }
    glEnd();

    glutSwapBuffers();
}

void draw(int x , int y){
    brushpoints.push_back({x,converty(y)});
    glutPostRedisplay();
}

void mouseclick(int button, int state, int x, int y){
    if(state!=GLUT_DOWN)return;

    if(button==GLUT_RIGHT_BUTTON){
        brushpoints.clear();
        glutPostRedisplay();
    }
}

void myInit(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, screenwidth, 0, screenheight);
    glClearColor(1, 1, 1, 1);
}

int main(int argc, char** argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE| GLUT_RGB);
    glutInitWindowSize(screenwidth, screenheight);
    glutInitWindowPosition(100,100);
    glutCreateWindow(" Freehand brush");

    myInit();
    glutDisplayFunc(mydisplay);
    glutMotionFunc(draw);
    glutMouseFunc(mouseclick);

    glutMainLoop();
    return 0;
}





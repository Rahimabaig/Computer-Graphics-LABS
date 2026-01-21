#include <GL/glut.h>
#include <fstream>
using namespace std;

int screenwidth = 640 , screenheight = 480;
int x_cordinate, y_cordinate;


void drawPolyLineFile(const char* filename){
    ifstream input;
    input.open(filename);
    if(input.fail())
        return;
    
    int numpolyline, numpoints;
    input >> numpolyline;

    for(int i=0; i<numpolyline; i++){           //read each polyline
        input >> numpoints;
        glBegin(GL_LINE_STRIP);
        for(int j=0; j<numpoints; j++){
            glColor3i(0, 0 ,0 );
                int x, y;
                input >> x >> y;
                glVertex2i(x,y);
            
        }
        glEnd();


    }
    input.close();

}

void read_points(int button, int state, int x, int y){
    if(state!=GLUT_DOWN)return;

    if(button == GLUT_LEFT_BUTTON){
        x_cordinate= x;
        y_cordinate= screenheight - y;
    }

    if(button == GLUT_RIGHT_BUTTON){
        exit(0);
    }

    glutPostRedisplay;   
}

void mydisplay(){
    glClear(GL_COLOR_BUFFER_BIT);
    glViewport(x_cordinate,y_cordinate,screenwidth,screenheight);
    drawPolyLineFile("dino.dat");   // draw dino
    glFlush();
   
}


void myInit(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, screenwidth, 0, screenheight);
    glClearColor(1, 1, 1, 1);
}

int main(int argc,char** argv ){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE| GLUT_RGB);
    glutInitWindowSize(screenwidth, screenheight);
    glutInitWindowPosition(100,100);
    glutCreateWindow("Dino Display");

    myInit();
    glutDisplayFunc(mydisplay);
    glutMouseFunc(read_points);
    glutMainLoop();

    return 0;

}



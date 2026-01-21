#include <GL/glut.h>
#include <fstream>
using namespace std;

int screenwidth = 640 , screenheight = 480;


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

void mydisplay(){
    glClear(GL_COLOR_BUFFER_BIT);
    
    for (int i=0; i<13; i++)
        for(int j=0; j<8; j++)
        {
            glViewport(i*50, j*60, 60, 40);
            drawPolyLineFile("lab3/dino.dat");
        }

    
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
    glutCreateWindow("Dino tilling");

    myInit();
    glutDisplayFunc(mydisplay);;
    glutMainLoop();

    return 0;

}



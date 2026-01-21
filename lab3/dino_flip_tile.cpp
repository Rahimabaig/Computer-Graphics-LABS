#include <GL/glut.h>
#include <fstream>
using namespace std;

float zoom = 1.0f;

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
    glClearColor(1,1,1,1);
    glClear(GL_COLOR_BUFFER_BIT);
    
    for (int i = 0; i < 12; i++)
        for (int j = 0; j < 8; j++) {
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();   // set world window
            if ((i + j) % 2 == 0)       
                gluOrtho2D(0.0, 640.0, 480.0, 0.0);   
            else
                gluOrtho2D(0.0, 640.0, 0.0, 480.0);   
            glViewport(i * 64, j * 44, 64, 44);  // set the  viewport
            drawPolyLineFile("lab3/dino.dat");            // draw it again
        }
    glFlush();
}


int main(int argc,char** argv ){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE| GLUT_RGB);
    glutInitWindowSize(screenwidth, screenheight);
    glutInitWindowPosition(100,100);
    glutCreateWindow("Dino flip & tilling");

    
    glutDisplayFunc(mydisplay);
    glutMainLoop();

    return 0;
}



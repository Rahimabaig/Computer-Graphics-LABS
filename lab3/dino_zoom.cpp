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

void keyboard(unsigned char key, int x, int y){
    if(key == 'i'){
      zoom += 2.0f;
    }

    if(key == 'o'){
        zoom -= 1.1f;
    }

    if(key == 'q'){
        exit(0);
    }
    glutPostRedisplay();
}



void mydisplay(){
    glClearColor(1,1,1,1);
    glClear(GL_COLOR_BUFFER_BIT);
    float left = 0, right = screenwidth;
    float bottom = 0, top = screenheight;


    // Apply zooming
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();


    // Adjust window by zoom factor
    gluOrtho2D(left * zoom, right * zoom, bottom * zoom, top * zoom);
    drawPolyLineFile("lab3/dino.dat");   // draw dino
    glFlush();


   
}


int main(int argc,char** argv ){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE| GLUT_RGB);
    glutInitWindowSize(screenwidth, screenheight);
    glutInitWindowPosition(100,100);
    glutCreateWindow("Dino zoom");

    glutDisplayFunc(mydisplay);
    glutKeyboardFunc(keyboard);
    glutMainLoop();

    return 0;

}



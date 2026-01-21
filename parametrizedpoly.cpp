#include <GL/glut.h>
#include <math.h>
int screenwidth =680, screenheight = 480;


void ngon(int n, double cx, double cy, double radius, double rotAngle){
    if(n<3){
        return;
    }

    double angle = rotAngle * (M_PI/180);
    double angleinc = (2*M_PI)/n;
    
    glBegin(GL_LINE_LOOP);
    for(int i =0;i<n;i++){
        double x = radius * cos(angle) +cx;
        double y = radius * sin(angle) +cy;
        glVertex2f(x,y);
        angle +=angleinc;
    }
    glEnd();

    glutPostRedisplay();

    
}



void mydisplay(){
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0, 0.0, 0.0); 
    ngon(60, screenwidth / 2.0, screenheight / 2.0, 100, 30);
    
    glFlush();

}

void myInit(){
    glClearColor(1.0,1.0,1.0,1.0);
  
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,screenwidth,0,screenheight);
}

int main(int argc,char **argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(screenwidth,screenheight);
    glutInitWindowPosition(100,100);
    glutCreateWindow("Parameterized Regular Polygon");
    myInit();
    glutDisplayFunc(mydisplay);
    glutMainLoop();


    return 0;


}


#include <GL/glut.h>


void starmotif(){
    
    glColor3f(0.0,0.0,0.0);
    glBegin(GL_LINE_STRIP);
        glVertex2f(3,3);
        glVertex2f(0,8);
        glVertex2f(-3,0);
        glVertex2f(-2,-1);
        glVertex2f(0,5);
        glVertex2f(2,3);
        glVertex2f(3,3);
    glEnd();
}

void drawstar(){
    glPushMatrix();

    for(int i=0;i<5;i++){
        glRotatef(72, 0.0, 0.0, 1.0);
        starmotif();
    }
    glPopMatrix();
}

void display(){
    glClearColor(1.0,1.0,1.0,1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    

    drawstar();
    glutSwapBuffers();
}

void myinit(){
     
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10.0, 10.0,-10.0, 10.0);
	  
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

}

int main(int argc, char** argv) 
   {
      glutInit(&argc, argv);
      glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
      glutInitWindowPosition(50,50);
      glutInitWindowSize(500,500);
      glutCreateWindow("draw star");
      myinit();
      glutDisplayFunc(display);
      glutMainLoop();
   }
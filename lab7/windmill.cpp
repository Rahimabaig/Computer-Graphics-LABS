/* 
This is a program which displays several primitives as well as animates objects.  
Your task is to make the plane that makes a crash landing, but unlike the movies,
it doesn't burst into flames.The background contains a triangle for windmill.
You need to complete it using transformation then make it animate*/

#include <GL/glut.h>
#define PI 3.141592
float angle = 90.0f;
static int x=0.0;
static int y=0.0;
static int z=0.0;
static float w=0.0;

void display (void); // draw everything
void drawWind(void);  // draw single blade 
void drawwindmill(void); //complete this to complete windmill i.e. call drawWind() in it
void drawplane();  // work in this function
                   //  for crash landing of plane i.e. animate and collision with land 

void drawlandscape() ;// do nothing with it 
void Timer( int value); // update varible for animation here

void keyboard(unsigned char key, int x, int y);
void init(void) ;
void reshape(GLsizei w, GLsizei h) ;
  

   

   void display()
   {
      glClear (GL_COLOR_BUFFER_BIT);
   
      drawlandscape();
      drawplane();
      drawwindmill();
	  
	  
	  glutSwapBuffers();
	
   
   }

   void drawWind()
   {
    glBegin(GL_TRIANGLES);
        glColor3f(0.8, 0.8, 0.8);
        glVertex2f(125.0, 90.0);
        glVertex2f(140.0, 120.0);
        glVertex2f(160.0, 120.0);
    glEnd();
   }

   void drawwindmill()
   {
   glPushMatrix();  // Save current transformation 
   
   glTranslatef(125.0, 90.0, 0.0);   
   glRotatef(angle, 0.0, 0.0, 1.0); 
   glTranslatef(-125.0, -90.0, 0.0f);  

   for (int i = 0; i < 4; i++)   // draw 4 blades
   {
      glTranslatef(125.0, 90.0, 0.0);   
      glRotatef(90*i, 0.0, 0.0, 1.0); 
      glTranslatef(-125.0, -90.0, 0.0f);  
      drawWind();                            
   }

   glPopMatrix();   
   }
  
     
   void Timer( int value) // work in this function after completing windmill to animate it
   {
       //update variables here
	   angle += 0.6f;
	   
	   display();
	   glutTimerFunc(30, Timer, 1);

      glutPostRedisplay();
   }


     void drawplane()// work in this function to animate and crash plane
   {
      glPushMatrix();
      glTranslatef(x,y,0.0);

      if ((y < -180) && ( x < -180)) {
        glRotatef(90, 0.0, 0.0, 1.0);  // Tilt the plane
      }

     /* Draw a plane */
   
       glBegin(GL_TRIANGLES);
   
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(245.0, 230.0);
			glVertex2f(245.0, 240.0);
			glVertex2f(215.0, 230.0);
		   
			glColor3f(0.2, 0.2, 0.2);
			glVertex2f(244.0, 228.0);
			glVertex2f(244.0, 235.0);
			glVertex2f(228.0, 235.0);
   
      glEnd();

      if(x>-180){
         x-=1;
      }

      if(y>-180){
         y-=1;
      }

      glPopMatrix();
   }

   int main(int argc, char** argv) 
   {
      glutInit(&argc, argv);
      glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
      glutInitWindowPosition(50,50);
      glutInitWindowSize(500,500);
      glutCreateWindow("BSCS 514 Lab #8");
      init();
      glutDisplayFunc(display);
      glutReshapeFunc(reshape);
      glutKeyboardFunc(keyboard);
      glutTimerFunc(30, Timer, 1);
      glutMainLoop();
   }

 
   
    void drawlandscape()
   {
     /* Draw a box of grass */
      glBegin(GL_QUADS);
			glColor3f(0.0, 1.0, 0.0);
			glVertex2f(250.0, 0.0);
			glColor3f(0.0, 0.9, 0.0);
			glVertex2f(250.0, 50.0);
			glColor3f(0.0, 0.8, 0.0);
			glVertex2f(0.0, 50.0);
			glColor3f(0.0, 0.7, 0.0);
			glVertex2f(0.0, 0.0);
      glEnd();
   
     /* An attempt at a few snow covered mountains */
   
      glBegin(GL_TRIANGLES);
			glColor3f(0.0, 0.0, 0.6);
			glVertex2f(250.0, 50.0);
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(200.0, 150.0);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(150.0, 50.0);
		   
			//glBegin(GL_TRIANGLES);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(200.0, 50.0);
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(150.0, 150.0);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(100.0, 50.0);
		   
			glColor3f(0.0, 0.0, 0.7);
			glVertex2f(150.0, 50.0);
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(100.0, 150.0);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(50.0, 50.0);
		   
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(100.0, 50.0);
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(50.0, 150.0);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(0.0, 50.0);
   
      glEnd();
   
     /* Draw the body of a windmill */
      glBegin(GL_QUADS);
			glColor3f(0.6, 0.6, 0.0);
			glVertex2f(145.0, 50.0);
			glVertex2f(135.0, 100.0);
			glVertex2f(115.0, 100.0);
			glVertex2f(105.0, 50.0);
	  glEnd();
       
   }
   
   void init() 
   {
      glClearColor(0.8f, 0.8f, 1.0f, 1.0f);
     
      glMatrixMode(GL_PROJECTION);
      glLoadIdentity();
      gluOrtho2D(0.0, 250.0,0.0, 250.0);
	  
      glMatrixMode(GL_MODELVIEW);
      glLoadIdentity();
   }

   void reshape(GLsizei w, GLsizei h) 
   {
      glViewport(0,0,w,h);
      glMatrixMode(GL_PROJECTION);
      glLoadIdentity();
      gluOrtho2D(0.0, 250.0,0.0, 250.0);
	   glMatrixMode(GL_MODELVIEW);
      glLoadIdentity();
   }

  

  

	 void keyboard(unsigned char key, int x, int y)
   {
      switch(key)
      {
         case 27:
            exit(0);
            break;
      }
   }
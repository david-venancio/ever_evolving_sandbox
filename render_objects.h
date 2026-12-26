#ifdef WIN32
	#include <windows.h>
#else
	#include <stdio.h>
	#include <stdlib.h>
#endif

#include <math.h>
#include <GL/gl.h>
#include <GL/glu.h>
//#include <GL/glut.h>

#include <SDL2/SDL.h>
#include <assert.h>

static int sphere_quality = 2;

static void setTransform (const dReal position_transf[3], const dReal rotation_transf[12]){
	GLfloat matrix[16];
	matrix[0]=rotation_transf[0];
	matrix[1]=rotation_transf[4];
	matrix[2]=rotation_transf[8];
	matrix[3]=0.0f;
	matrix[4]=rotation_transf[1];
	matrix[5]=rotation_transf[5];
	matrix[6]=rotation_transf[9];
	matrix[7]=0.0f;
	matrix[8]=rotation_transf[2];
	matrix[9]=rotation_transf[6];
	matrix[10]=rotation_transf[10];
	matrix[11]=0.0f;
	matrix[12]=position_transf[0];
	matrix[13]=position_transf[1];
	matrix[14]=position_transf[2];
	matrix[15]=1.0f;

	glPushMatrix();
	glMultMatrixf( matrix );
	//glLoadMatrixf(matrix);
	//printf("transform applied\n");
}


void Draw3DPointer (float x, float y, float z, float angleIn){
	glBindTexture( GL_TEXTURE_2D, 0 );
	glDisable(GL_BLEND);
	glPushMatrix();
		glTranslatef(x, y, z);
		glRotatef(angleIn/2, 1, 1, 1);
        glScalef(0.02, 0.02, 0.02);	//to-do: variable size !!!
        glBegin(GL_QUADS);
        /* Front Face */
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, -1.0f, 1.0f);
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, -1.0f, 1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, 1.0f, 1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, 1.0f, 1.0f);

        /* Back Face */
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);

        /* Top Face */
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, 1.0f, 1.0f);
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, 1.0f, 1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);

        /* Bottom Face */
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, -1.0f, -1.0f);
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);

        /* Right face */
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, 1.0f);
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);

        /* Left Face */
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, 1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);
        glEnd();
        glPopMatrix();


	glPopMatrix();
  	glEnable(GL_BLEND);
}

void Draw3DSGrid(void){
	const float Max = 600;
	const float Min = -600;

	glBindTexture( GL_TEXTURE_2D, 0 );
	glColor3ub(0, 150, 0);

	for(float i = Min; i <= Max; i += 1)
	{
		glBegin(GL_LINES);

			glVertex3f(Min, 0, i);
			glVertex3f(Max, 0, i);

			glVertex3f(i, 0, Min);
			glVertex3f(i, 0, Max);

		glEnd();
	}
}

void Draw3D_HUD(float x_hud, float  y_hud, float  z_hud, float angleIn){
	//int k=0;
	//float size=0.2f;
/*	for(k=1; k<2; k++){
		glPushMatrix();
			glTranslatef(x_hud, y_hud, z_hud);
			glRotatef( angleIn, 1.0f, 0.0f, 0.0f); // Rotate On The X Axis
			glColor4f(0.0f , 255.0f, 0.0f, 0.05f);
			glBindTexture( GL_TEXTURE_2D, 0 );
			//glutSolidCube(size);
			glutWireCube(size);
		glPopMatrix();
	}*/
}


void DrawCube( const dReal *position, const dReal *rotation, float scale, GLuint texture, float R, float G, float B, float alpha){
	glPushMatrix();
		setTransform( position, rotation );
		glScalef(scale, scale, scale);
		glColor4f(R, G, B, alpha);
		glBindTexture( GL_TEXTURE_2D, texture );
        glBegin(GL_QUADS);
        /* Front Face */
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, -1.0f, 1.0f);
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, -1.0f, 1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, 1.0f, 1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, 1.0f, 1.0f);

        /* Back Face */
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);

        /* Top Face */
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, 1.0f, 1.0f);
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, 1.0f, 1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);

        /* Bottom Face */
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, -1.0f, -1.0f);
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);

        /* Right face */
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, 1.0f);
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);

        /* Left Face */
        /* Bottom Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
        /* Bottom Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);
        /* Top Right Of The Texture and Quad */
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, 1.0f);
        /* Top Left Of The Texture and Quad */
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);
        glEnd();
	glPopMatrix();
}

void DrawTexturedCube(const dReal *position, const dReal *rotation, float scale, GLuint texture, float R, float G, float B, float alpha){
	if(alpha>0.99){
		glDisable(GL_BLEND);
	}
	glPushMatrix();
	setTransform( position, rotation );
	glScalef(scale/2, scale/2, scale/2);

	glColor4f(R, G, B, alpha);
	glBindTexture( GL_TEXTURE_2D, texture );

    /* NOTE:
     *   The x coordinates of the glTexCoord2f function need to inverted
     * for SDL because of the way SDL_LoadBmp loads the data. So where
     * in the tutorial it has glTexCoord2f( 1.0f, 0.0f ); it should
     * now read glTexCoord2f( 0.0f, 0.0f );
     */
    glBegin(GL_QUADS);
      /* Front Face */
      /* Bottom Left Of The Texture and Quad */
      glTexCoord2f( 0.0f, 1.0f ); glVertex3f( -1.0f, -1.0f, 1.0f );
      /* Bottom Right Of The Texture and Quad */
      glTexCoord2f( 1.0f, 1.0f ); glVertex3f(  1.0f, -1.0f, 1.0f );
      /* Top Right Of The Texture and Quad */
      glTexCoord2f( 1.0f, 0.0f ); glVertex3f(  1.0f,  1.0f, 1.0f );
      /* Top Left Of The Texture and Quad */
      glTexCoord2f( 0.0f, 0.0f ); glVertex3f( -1.0f,  1.0f, 1.0f );

      /* Back Face */
      /* Bottom Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 0.0f ); glVertex3f( -1.0f, -1.0f, -1.0f );
      /* Top Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 1.0f ); glVertex3f( -1.0f,  1.0f, -1.0f );
      /* Top Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 1.0f ); glVertex3f(  1.0f,  1.0f, -1.0f );
      /* Bottom Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 0.0f ); glVertex3f(  1.0f, -1.0f, -1.0f );

      /* Top Face */
      /* Top Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 1.0f ); glVertex3f( -1.0f,  1.0f, -1.0f );
      /* Bottom Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 0.0f ); glVertex3f( -1.0f,  1.0f,  1.0f );
      /* Bottom Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 0.0f ); glVertex3f(  1.0f,  1.0f,  1.0f );
      /* Top Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 1.0f ); glVertex3f(  1.0f,  1.0f, -1.0f );

      /* Bottom Face */
      /* Top Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 1.0f ); glVertex3f( -1.0f, -1.0f, -1.0f );
      /* Top Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 1.0f ); glVertex3f(  1.0f, -1.0f, -1.0f );
      /* Bottom Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 0.0f ); glVertex3f(  1.0f, -1.0f,  1.0f );
      /* Bottom Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 0.0f ); glVertex3f( -1.0f, -1.0f,  1.0f );

      /* Right face */
      /* Bottom Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 0.0f ); glVertex3f( 1.0f, -1.0f, -1.0f );
      /* Top Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 1.0f ); glVertex3f( 1.0f,  1.0f, -1.0f );
      /* Top Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 1.0f ); glVertex3f( 1.0f,  1.0f,  1.0f );
      /* Bottom Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 0.0f ); glVertex3f( 1.0f, -1.0f,  1.0f );

      /* Left Face */
      /* Bottom Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 0.0f ); glVertex3f( -1.0f, -1.0f, -1.0f );
      /* Bottom Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 0.0f ); glVertex3f( -1.0f, -1.0f,  1.0f );
      /* Top Right Of The Texture and Quad */
      glTexCoord2f( 0.0f, 1.0f ); glVertex3f( -1.0f,  1.0f,  1.0f );
      /* Top Left Of The Texture and Quad */
      glTexCoord2f( 1.0f, 1.0f ); glVertex3f( -1.0f,  1.0f, -1.0f );
    glEnd( );
    glPopMatrix();

	if(alpha>0.99){
		glEnable(GL_BLEND);
	}
}


void Draw3D_TexSurface( float x, float  y, float  z, GLuint texture){
	glDisable(GL_BLEND);
	glPushMatrix();
    glTranslatef( x, y, z );

	glColor4f(255.0f , 255.0f, 255.0f, 1.0f);
    glBindTexture( GL_TEXTURE_2D, texture );

    glBegin(GL_QUADS);
      glTexCoord2f( 0.0f, 1.0f ); glVertex3f( -1.0f, -1.0f, 1.0f );
      glTexCoord2f( 1.0f, 1.0f ); glVertex3f(  1.0f, -1.0f, 1.0f );
      glTexCoord2f( 1.0f, 0.0f ); glVertex3f(  1.0f,  1.0f, 1.0f );
      glTexCoord2f( 0.0f, 0.0f ); glVertex3f( -1.0f,  1.0f, 1.0f );
    glEnd( );
    glPopMatrix();
  	glEnable(GL_BLEND);
}


static void drawPatch (float p1[3], float p2[3], float p3[3], int level){
  int i;
  if (level > 0) {
    float q1[3],q2[3],q3[3];		 // sub-vertices
    for (i=0; i<3; i++) {
      q1[i] = 0.5f*(p1[i]+p2[i]);
      q2[i] = 0.5f*(p2[i]+p3[i]);
      q3[i] = 0.5f*(p3[i]+p1[i]);
    }
    float length1 = (float)(1.0/sqrt(q1[0]*q1[0]+q1[1]*q1[1]+q1[2]*q1[2]));
    float length2 = (float)(1.0/sqrt(q2[0]*q2[0]+q2[1]*q2[1]+q2[2]*q2[2]));
    float length3 = (float)(1.0/sqrt(q3[0]*q3[0]+q3[1]*q3[1]+q3[2]*q3[2]));
    for (i=0; i<3; i++) {
      q1[i] *= length1;
      q2[i] *= length2;
      q3[i] *= length3;
    }
    drawPatch (p1,q1,q3,level-1);
    drawPatch (q1,p2,q2,level-1);
    drawPatch (q1,q2,q3,level-1);
    drawPatch (q3,q2,p3,level-1);
  }
  else {
    glNormal3f (p1[0],p1[1],p1[2]);
    glVertex3f (p1[0],p1[1],p1[2]);
    glNormal3f (p2[0],p2[1],p2[2]);
    glVertex3f (p2[0],p2[1],p2[2]);
    glNormal3f (p3[0],p3[1],p3[2]);
    glVertex3f (p3[0],p3[1],p3[2]);
  }
}


void DrawSphere(const dReal *position, const dReal *rotation, float radius, float R, float G, float B, float alpha){
	//glDisable(GL_BLEND);
	glPushMatrix();
		glColor4f(R, G, B, alpha);
    	glBindTexture( GL_TEXTURE_2D, 0 );
		setTransform ( position, rotation );
		glScalef(radius, radius, radius);

		// icosahedron data for an icosahedron of radius 1.0
		# define ICX 0.525731112119133606f
		# define ICZ 0.850650808352039932f
		  static GLfloat idata[12][3] = {
		    {-ICX, 0, ICZ},
		    {ICX, 0, ICZ},
		    {-ICX, 0, -ICZ},
		    {ICX, 0, -ICZ},
		    {0, ICZ, ICX},
		    {0, ICZ, -ICX},
		    {0, -ICZ, ICX},
		    {0, -ICZ, -ICX},
		    {ICZ, ICX, 0},
		    {-ICZ, ICX, 0},
		    {ICZ, -ICX, 0},
		    {-ICZ, -ICX, 0}
		  };

		  static int index[20][3] = {
		    {0, 4, 1},	  {0, 9, 4},
		    {9, 5, 4},	  {4, 5, 8},
		    {4, 8, 1},	  {8, 10, 1},
		    {8, 3, 10},   {5, 3, 8},
		    {5, 2, 3},	  {2, 7, 3},
		    {7, 10, 3},   {7, 6, 10},
		    {7, 11, 6},   {11, 0, 6},
		    {0, 1, 6},	  {6, 1, 10},
		    {9, 0, 11},   {9, 11, 2},
		    {9, 2, 5},	  {7, 2, 11},
		  };

		  static GLuint listnum = 0;
		  if (listnum==0) {
		    listnum = glGenLists (1);
		    glNewList (listnum,GL_COMPILE);
		    glBegin (GL_TRIANGLES);
		    for (int i=0; i<20; i++) {
		      drawPatch (&idata[index[i][2]][0],&idata[index[i][1]][0],
				 &idata[index[i][0]][0],sphere_quality);
		    }
		    glEnd();
		    glEndList();
		  }
		  glCallList (listnum);

    glPopMatrix();
	//glEnable(GL_BLEND);
}

void DrawBranch(float x_start, float y_start, float z_start, float x_end, float y_end, float z_end, float diameter){
    // joindre les sous branches via des pivots equivalents aux noeuds des arbres.


}

/*
Algo de Mandelbrot

For each pixel on the screen do:
{
  x0 = scaled x coordinate of pixel (must be scaled to lie somewhere in the mandelbrot X scale (-2.5, 1)
  y0 = scaled y coordinate of pixel (must be scaled to lie somewhere in the mandelbrot Y scale (-1, 1)

  x = 0
  y = 0

  iteration = 0
  max_iteration = 1000

  while ( x*x + y*y < 2*2  AND  iteration < max_iteration )
  {
    xtemp = x*x - y*y + x0
    y = 2*x*y + y0

    x = xtemp

    iteration = iteration + 1
  }

  color = iteration

  plot(x,y,color)
}
*/

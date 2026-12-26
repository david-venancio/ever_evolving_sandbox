#include "main.h"
#include "camera.h"
#ifdef WIN32
	#include <timeapi.h>
#else
	#include <sys/time.h>
#endif

#define kSpeed	2.0f
#define mouse_sens 80000.0f //10k = high sens, 100k = low sens

float 	g_FrameInterval = 0.0f;
Uint8	*Keys2 = NULL;
///////////////////////////////// CALCULATE FRAME RATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
void CalculateFrameRate()
{
	static float framesPerSecond    = 0.0f;		// This will store our fps
    static float lastTime			= 0.0f;		// This will hold the time from the last frame
	static float frameTime = 0.0f;				// This stores the last frame's time

#ifdef WIN32
	float currentTime = timeGetTime() * 0.001f;
#else
	struct timeval tv;      //linux
    gettimeofday(&tv, NULL);
    float currentTime = (float) tv.tv_usec;
#endif

    g_FrameInterval = currentTime - frameTime;
	frameTime = currentTime;
    ++framesPerSecond;
    if( currentTime - lastTime > 1.0f )
    {
	    lastTime = currentTime;
		//sprintf(strFrameRate, "Current Frames Per Second: %d\n", int(framesPerSecond));
	//	Log(strFrameRate);
		//SetWindowText(g_hWnd, strFrameRate);
        framesPerSecond = 0;
    }
}

static void __gluMakeIdentityf(GLfloat m[16])
{
	m[0 + 4 * 0] = 1; m[0 + 4 * 1] = 0; m[0 + 4 * 2] = 0; m[0 + 4 * 3] = 0;
	m[1 + 4 * 0] = 0; m[1 + 4 * 1] = 1; m[1 + 4 * 2] = 0; m[1 + 4 * 3] = 0;
	m[2 + 4 * 0] = 0; m[2 + 4 * 1] = 0; m[2 + 4 * 2] = 1; m[2 + 4 * 3] = 0;
	m[3 + 4 * 0] = 0; m[3 + 4 * 1] = 0; m[3 + 4 * 2] = 0; m[3 + 4 * 3] = 1;
}

void gluLookAtv2(GLdouble eyex, GLdouble eyey, GLdouble eyez, GLdouble centerx,
	GLdouble centery, GLdouble centerz, GLdouble upx, GLdouble upy,
	GLdouble upz)
{
	int i;
	CVector3 forward, side, up;
	float m[4][4];

	forward.x = (float)centerx - (float)eyex;
	forward.y = (float)centery - (float)eyey;
	forward.z = (float)centerz - (float)eyez;
	forward = Normalize(forward);

	up.x = (float) upx;
	up.y = (float) upy;
	up.z = (float) upz;
	up = Normalize(up);

	/* Side = forward x up */
	side = Cross(forward, up);
	side = Normalize(side);

	/* Recompute up as: up = side x forward */
	up = Cross(side, forward);

	__gluMakeIdentityf(&m[0][0]);
	m[0][0] = side.x;
	m[1][0] = side.y;
	m[2][0] = side.z;

	m[0][1] = up.x;
	m[1][1] = up.y;
	m[2][1] = up.z;

	m[0][2] = -forward.x;
	m[1][2] = -forward.y;
	m[2][2] = -forward.z;

	glMultMatrixf(&m[0][0]);
	glTranslated(-eyex, -eyey, -eyez);
}

void perspectiveGL(GLdouble fovY, GLdouble aspect, GLdouble zNear, GLdouble zFar) {

	GLdouble fW, fH;

	fH = tan(fovY / 360 * M_PI) * zNear;
	fW = fH * aspect;

	glFrustum(-fW, fW, -fH, fH, zNear, zFar);

}

CVector3 Cross(CVector3 vVector1, CVector3 vVector2)
{
	CVector3 vNormal;
	vNormal.x = ((vVector1.y * vVector2.z) - (vVector1.z * vVector2.y));
	vNormal.y = ((vVector1.z * vVector2.x) - (vVector1.x * vVector2.z));
	vNormal.z = ((vVector1.x * vVector2.y) - (vVector1.y * vVector2.x));
	return vNormal;
}

float Magnitude(CVector3 vNormal)
{
	// magnitude = sqrt(V.x^2 + V.y^2 + V.z^2) : Where V is the vector
	return (float)sqrt( (vNormal.x * vNormal.x) +
						(vNormal.y * vNormal.y) +
						(vNormal.z * vNormal.z) );
}

CVector3 Normalize(CVector3 vVector)
{
	float magnitude = Magnitude(vVector);
	vVector = vVector / magnitude;
	return vVector;
}

CCamera::CCamera()
{
	m_vPosition	= CVector3(CAMERA_POSITION_START_X, CAMERA_POSITION_START_Y, CAMERA_POSITION_START_Z);	// Init the position
	m_vView		= CVector3(CAMERA_LOOKAT_X, CAMERA_LOOKAT_Y, CAMERA_LOOKAT_Z);							// Init the view to a std starting view
	m_vUpVector	= CVector3(0.0, 1.0, 0.0);																// Init the UpVector
}

void CCamera::PositionCamera(float positionX, float positionY, float positionZ,
				  		     float viewX,     float viewY,     float viewZ,
							 float upVectorX, float upVectorY, float upVectorZ)
{
	CVector3 vPosition	= CVector3(positionX, positionY, positionZ);
	CVector3 vUpVector	= CVector3(upVectorX, upVectorY, upVectorZ);

	if (viewX!=0 && viewY!=0 && viewZ!=0){
		CVector3 vView		= CVector3(viewX, viewY, viewZ);
		m_vView     = vView;						// Assign the view
	}

	m_vPosition = vPosition;					// Assign the position
	m_vUpVector = vUpVector;					// Assign the up vector
}

void CCamera::SetViewByMouse(Uint16 mouse_x, Uint16 mouse_y)
{
	//POINT mousePos;									// This is a window structure that holds an X and Y
	int middleX = SCREEN_WIDTH  >> 1;				// This is a binary shift to get half the width
	int middleY = SCREEN_HEIGHT >> 1;				// This is a binary shift to get half the height
	float angleY = 0.0f;							// This is the direction for looking up or down
	float angleZ = 0.0f;							// This will be the value we need to rotate around the Y axis (Left and Right)

	if(	mouse_x == middleX && mouse_y == middleY )		return;

	angleY = (float)( (middleX - mouse_x) ) / mouse_sens;
	angleZ = (float)( (middleY - mouse_y) ) / mouse_sens;

	CVector3 vAxis = Cross(m_vView - m_vPosition, m_vUpVector);
	vAxis = Normalize(vAxis);
	RotateView(angleZ, vAxis.x, vAxis.y, vAxis.z);
	RotateView(angleY, 0, 1, 0);

}


void CCamera::RotateView(float angle, float x, float y, float z)
{
	CVector3 vNewView;

	CVector3 vView = m_vView - m_vPosition;
	float cosTheta = (float)cos(angle);
	float sinTheta = (float)sin(angle);

	vNewView.x  = (cosTheta + (1 - cosTheta) * x * x)		* vView.x;
	vNewView.x += ((1 - cosTheta) * x * y - z * sinTheta)	* vView.y;
	vNewView.x += ((1 - cosTheta) * x * z + y * sinTheta)	* vView.z;

	vNewView.y  = ((1 - cosTheta) * x * y + z * sinTheta)	* vView.x;
	vNewView.y += (cosTheta + (1 - cosTheta) * y * y)		* vView.y;
	vNewView.y += ((1 - cosTheta) * y * z - x * sinTheta)	* vView.z;

	vNewView.z  = ((1 - cosTheta) * x * z - y * sinTheta)	* vView.x;
	vNewView.z += ((1 - cosTheta) * y * z + x * sinTheta)	* vView.y;
	vNewView.z += (cosTheta + (1 - cosTheta) * z * z)		* vView.z;

	m_vView = m_vPosition + vNewView;
}

///////////////////////////////// STRAFE CAMERA \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
void CCamera::StrafeCamera(float speed)
{
	// Add the strafe vector to our position
	m_vPosition.x += m_vStrafe.x * speed;
	m_vPosition.z += m_vStrafe.z * speed;

	// Add the strafe vector to our view
	m_vView.x += m_vStrafe.x * speed;
	m_vView.z += m_vStrafe.z * speed;
}

///////////////////////////////// MOVE CAMERA \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
void CCamera::MoveCamera(float speed)
{
	// Get the current view vector (the direction we are looking)
	CVector3 vVector = m_vView - m_vPosition;
	vVector = Normalize(vVector);

	m_vPosition.x += vVector.x * speed;		// Add our acceleration to our position's X
	m_vPosition.z += vVector.z * speed;		// Add our acceleration to our position's Z
	m_vView.x += vVector.x * speed;			// Add our acceleration to our view's X
	m_vView.z += vVector.z * speed;			// Add our acceleration to our view's Z
}

///////////////////////////////// Faire monter et descendre la CAMERA ajout� par dv \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
void CCamera::ClimbCamera(float speed)
{
	// Add the strafe vector to our position
	m_vPosition.y += 1 * speed;

	// Add the strafe vector to our view
	m_vView.y += 1 * speed;
}

void CCamera::LowerCamera(float speed)
{
	// Add the strafe vector to our position
	m_vPosition.y -= 1 * speed;

	// Add the strafe vector to our view
	m_vView.y -= 1 * speed;
}

//////////////////////////// CHECK FOR MOVEMENT \\\\\\\\\\\\\\\\\\\\\\\\\\\\*
void CCamera::CheckForMovement()
{

	//float speed = kSpeed * g_FrameInterval;

}


///////////////////////////////// UPDATE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
void CCamera::Update()
{
	CVector3 vCross = Cross(m_vView - m_vPosition, m_vUpVector);
	m_vStrafe = Normalize(vCross);	// Normalize the strafe vector

	//CheckForMovement();
	//CalculateFrameRate();
}


///////////////////////////////// LOOK \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
void CCamera::Look()
{
	// Give openGL our camera position, then camera view, then camera up vector
	gluLookAtv2(m_vPosition.x, m_vPosition.y, m_vPosition.z,
			  m_vView.x,	 m_vView.y,     m_vView.z,
			  m_vUpVector.x, m_vUpVector.y, m_vUpVector.z);
}


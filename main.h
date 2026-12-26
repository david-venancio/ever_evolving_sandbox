#ifndef _MAIN_H
#define _MAIN_H
#define _STDCALL_SUPPORTED
//#define _M_IX86
#define GLUT_NO_LIB_PRAGMA
#define GLUT_NO_WARNING_DISABLE


// Includes
#ifdef WIN32
	#include <windows.h>										// We Need The Windows Header
#else														// Otherwhise
	#include <stdio.h>											// We Only Need The Standard IO Header
	#include <fenv.h>	//Floating point exceptions management  http://www.jayconrod.com/posts/33/trapping-floating-point-exceptions-in-linux
#endif
#include <GL/gl.h>
#include <SDL2/SDL.h>											// The SDL Header Of Course :)
#define dDOUBLE
#include <ode/ode.h>

//Defines
#define		APP_NAME			"Ever_Evolving_Sandbox" // The App Name And Caption
#define		APP_VERSION			"1"
#define		LOG_FILE			"log.txt"								// The Name Of The Log File
#define		DEBUG_MODE			false
#define		DRAW_3D_GRID		true

#define		SCREEN_WIDTH		1024
#define		SCREEN_HEIGHT		768								// We want our screen height 600 pixels
#define		SCREEN_DEPTH		32									// We want 16 bits per pixel

#define 	WORD_GRAVITY 		-9.81f	//earth 9.81
#define 	MAX_WORLD_OBJECTS	10000

#define		CAMERA_POSITION_START_X	0.0f
#define		CAMERA_POSITION_START_Y 50.0f
#define		CAMERA_POSITION_START_Z	50.0f

#define		CAMERA_LOOKAT_X		0
#define		CAMERA_LOOKAT_Y		50
#define		CAMERA_LOOKAT_Z		0

#define		FULLSCREEN_ASK		1
#define		OPENGL_CAMERA_FOV	110.0f
#define		OPENGL_CAMERA_MAX_VIEW_DISTANCE		2000
#define		MESH_RESOLUTION		2.0f									// Pixels Per Vertex
#define		MESH_HEIGHTSCALE	0.4f									// Mesh Height Scale

#define		DEFAULT_MOVEMENT_SPEED	0.08f
#define		DEFAULT_KEYBOARD_DELAY	0.5f
// Data Types
typedef struct												// We Use A Struct To Hold Application Runtime Data
{
	bool Visible;											// Is The Application Visible? Or Iconified?
	bool MouseFocus;										// Is The Mouse Cursor In The Application Field?
	bool KeyboardFocus;										// Is The Input Focus On Our Application?
}
	S_AppStatus;											// We Call It S_AppStatus

const float PI = 3.14159f;							// Create a constant for PI

struct CVector3
{
public:

	CVector3() {}
	CVector3(float X, float Y, float Z) {
		x = X; y = Y; z = Z;
	}

	CVector3 operator+(CVector3 vVector) {
		return CVector3(vVector.x + x, vVector.y + y, vVector.z + z);
	}

	CVector3 operator-(CVector3 vVector)	{
		return CVector3(x - vVector.x, y - vVector.y, z - vVector.z);
	}

	CVector3 operator*(float num)	{
		return CVector3(x * num, y * num, z * num);
	}

	CVector3 operator/(float num)	{
		return CVector3(x / num, y / num, z / num);
	}

	float x, y, z;
};

extern Uint8		*Keys;														// A Pointer To An Array That Will Contain The Keyboard Snapshot

bool InitErrorLog(void);									// Initializes The Error Log
void CloseErrorLog(void);									// Closes The Error Log
int  Log(char *, ...);										// Uses The Error Log :)

bool InitTimers(Uint32 *);									// Initializes The Timers
bool InitGL();									// Performs OpenGL Scene Initialization
bool CreateWindowGL(SDL_Surface *, int, int, int, Uint32);	// Create The OpenGL Window

void ReshapeGL(int, int);									// Resize The OpenGL Scene
void ToggleFullscreen(void);								// Toggles Between Fullscreen/Windowed Modes (Linux/BeOS Only)
void TerminateApplication(void);							// Send A SDL_QUIT Event To The Queue

bool Initialize();										// Performs User Initializations
void Deinitialize(void);									// Performs User De-Initializations
void AppUpdate(Uint32, SDL_Keysym*, bool);								// Update Data
void UpdateCamera(Uint16, Uint16);
void UpdatePointer(SDL_Surface *, Uint16, Uint16);
void Draw(SDL_Renderer*, SDL_Window*, SDL_Surface*, SDL_Texture*);
void Draw2D(SDL_Surface*);
void Draw3D();								// OpenGL Drawing routine

void CalculateFrameRate(void);
CVector3 Cross(CVector3 , CVector3 );

//render_objects.h
void Draw3D_HUD(float , float , float);
void Draw3DPointer (float , float , float );
void Draw3DSGrid(void);

void DrawTexturedCube	(const dReal*, const dReal*, float , GLuint, float, float, float, float );
void DrawCube			(const dReal*, const dReal*, float, GLuint, float, float, float, float);
void DrawSphere			(const dReal*, const dReal*, float, float, float, float, float );
void DrawBranch			(float, float, float, float, float, float, float);

bool ThrowNewBullet(float, float, float);
bool BuildTower(int, float, float, float, float, int);
bool AddBrick(float);
bool GrowTree(int, int, int, float, float, float, float, float, float, float, float );
void perspectiveGL(GLdouble , GLdouble , GLdouble , GLdouble);
#endif

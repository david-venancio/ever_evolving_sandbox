/*******************************************************************************
 * Name		: ever_evolving_sandbox
 * Author	: Louis David Ferreira de Campos Venancio
 * E-mail	: sun.riders.portugal@gmail.com or dv@3dlibre.com
 * Date		: 2026.12.26 = release on github (long time effort)
 * -----------------------------------------------------------------------------
 * Goal		: (not there yet)
 *
 * Dynamic multi-heightmap landscape with realistic objects movements
 * rendered in 3D. Objects can be thrown on a map managed by
 * Open Dynamics Engine > http://ode.org
 *
 * Also Next :
 * 	- transitions between unlimited heightmaps, loaded from BMP files.
 * 	- using one heightmap at a time with morphing from previous one when loading
 * 	- up to you
 *
 *
 * Actual Functions
 * -----------------------------------------------------------------------------
 * - heightmap loaded from a BMP file and used as a terrain for ODE
 * - move with the keyboard and look around with the mouse+right clic
 * 		keys:
 *       up arrow    : move forward
 *       down arrow  : move backward
 *       left arrow  : strafe left
 *       right arrow : strafe right
 *       right Ctrl  : lower altitude
 *       right Shift  : increase altitude
 *
 * - left clic to throw a new ball using the camera direction
 * - a second image is used as a texture for the terrain (not working) (TO DO)
 * - test tower with textured bricks (linked together or not) : (bugged)
 * 		t: small tower
 *		y: medium tower
 *		u: big tower

 * - test bricks with 'v' 'b' and 'n'
 * - press 'r' to reset the scene
 * - press 'g' to show the X+Y grid
 * 		the X+Y grid is visible outside of the heightmap or under it
 * 		use right Ctrl to go under the heightmap
 *
 *
 * How-to compile
 * -----------------------------------------------------------------------------
 * Includes :
 * 		gl.h
 * 		glu.h
 * 		SDL2.h
 * 		SDL_image.h
 * 		SDL_mixer.h
 * 		SDL_opengl.h
 * 		ode.h
 *
 * Libraries :
 *   -lGL -lSDL2_image -lSDL2 -lSDL2_mixer -lGLU -lode
 *
 * This is a version developped on :
 *  OS: Linux Ubuntu (Debian based)
 *  Windowing : Wayland
 *  IDE: Eclipse CDT
 *  CPU: x86_64
 *
 * >>> I'm really an ex-French IBMer. 1999 LAN-Arena.com Paris Co-Founder <3 !
 *
 * Head to my Patreon page if you like this work and support ! Got more under
 * the hood has you can see in the screenshots.
 *
 * Links :
 *			****	https://www.patreon.com/cw/meta_4	****
 *			****	https://www.3dlibre.com		(down)	****
 *			****	http://david.venancio.free.fr		****
 *			****	https://github.com/david-venancio/ever_evolving_sandbox/
 ******************************************************************************/
#ifdef WIN32
	#include <windows.h>
	#ifdef _MSC_VER
		#pragma warning(disable:4244 4305)  // for VC++, no precision loss complaints
	#endif

	#define _STDCALL_SUPPORTED
	#define WINAPI				__stdcall
	#define LPSTR				char*
#else
	#include <stdio.h>
	#include <stdlib.h>
	#include <string.h>
	#include <math.h>
	#include <time.h>
#endif

#include <GL/gl.h>
#include <GL/glu.h>

#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>    //C:\DEV\SDL2-devel-2.0.14-VC\SDL2-2.0.14\lib\x64
#include <SDL2/SDL_opengl.h>

#define dDOUBLE
#include <ode/ode.h>

#include "main.h"

#include <iostream>		// "C++ Style" mixed with C Allowed in my world.

using namespace std;


////////////////////////////////////////////////////////////// Globals
bool 			isProgramLooping, isFullscreen = false;
S_AppStatus 	AppStatus;

SDL_Window*		sdlWindow;
SDL_Renderer*	sdlRenderer;
SDL_Texture*	sdlTexture;
SDL_GLContext 	glcontext;
SDL_Surface*	sdlSurface2DScreen;
SDL_Texture*	sdlTexture2DTexture;

char  			szGameName[256] = "ODE & HEIGHTMAP TEST by LDV";
const float 	kIncrease = PI / 16.0f;
Uint32			Vflags;

bool InitTimers(Uint32 *C){
	*C = SDL_GetTicks();
	return true;
}

void TerminateApplication(void)
{
	static SDL_Event Q;
	Q.type = SDL_QUIT;
	if(SDL_PushEvent(&Q) == -1)
	{
		if(DEBUG_MODE) printf("SDL_QUIT event can't be pushed: %s\n", SDL_GetError() );
		exit(1);
	}
	return;
}

void ToggleFullscreen(void)
{
	sprintf(szGameName, "%s v%s", APP_NAME, APP_VERSION);
	if (!isFullscreen) {
		SDL_SetWindowFullscreen(sdlWindow, SDL_WINDOW_FULLSCREEN);
		isFullscreen = true;
	}
	else {
		SDL_SetWindowFullscreen(sdlWindow, SDL_WINDOW_OPENGL);
		isFullscreen = false;
	}
	return;
}

void ReshapeGL(int width, int height)
{
	glViewport(0,0,(GLsizei)(width),(GLsizei)(height));
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	perspectiveGL(OPENGL_CAMERA_FOV,(GLfloat)(width)/(GLfloat)(height),0.1f, OPENGL_CAMERA_MAX_VIEW_DISTANCE);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	return;
}

bool CreateWindowGL(int W, int H, int B, Uint32 F)
{
	sprintf(szGameName, "%s v%s", APP_NAME, APP_VERSION);
	sdlWindow = SDL_CreateWindow(szGameName,
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		W, H,
		SDL_WINDOW_OPENGL); //SDL_WINDOW_FULLSCREEN | (utiliser 0 et 0 pour W et H)
	sdlRenderer = SDL_CreateRenderer(sdlWindow, -1, 0);
	SDL_SetRenderDrawColor(sdlRenderer, 0, 0, 0, 255);
	SDL_RenderClear(sdlRenderer);
	SDL_RenderPresent(sdlRenderer);
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");  // make the scaled rendering look smoother.
	SDL_RenderSetLogicalSize(sdlRenderer, W, H);
	sdlTexture = SDL_CreateTexture(sdlRenderer,
		SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		W, H);
	glcontext = SDL_GL_CreateContext(sdlWindow);
	ReshapeGL(W, H);

	//2D init
	sdlSurface2DScreen = SDL_CreateRGBSurface(0, W, H, 32,
		0x00FF0000,
		0x0000FF00,
		0x000000FF,
		0xFF000000);

	sdlTexture2DTexture = SDL_CreateTexture(sdlRenderer,
		SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		W, H);
	return true;
}

//int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPredInstance, LPSTR lpCmdLine, int nShowCmd)
int main(int argc, char** argv)
{
	SDL_Event	EventData;
	SDL_Keysym	sdlKey;

	Uint32		TickCount;
	Uint32		LastCount;
	bool mouselook;

	sdlWindow = NULL;
	//sdlKey = NULL;
	//Vflags = SDL_RESIZABLE|SDL_HWSURFACE|SDL_OPENGLBLIT|SDL_DOUBLEBUF;
	// |SDL_NOFRAME SDL_RESIZABLE|
	mouselook = 0;
	printf("--------------------------------------------------------\r\n");
	printf("          Welcome to Ever_Evolving_Sandbox !\r\n");
	printf("          by Louis David Ferreira de Campos Venancio\r\n");
	printf("--------------------------------------------------------\r\n\r\n");

	if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
		printf("Unable to open SDL: %s\n", SDL_GetError());
		exit(1);
	} else if (DEBUG_MODE) {
		printf("SDL Init \t\tOK\n");
	}
	atexit(SDL_Quit);

	// to-do : responsive setup
	// fullscreen and screen choosing list in the menu
	if (!CreateWindowGL(SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0)) {
		printf("Unable to open screen window: %s\n", SDL_GetError());
		exit(1);
	} else if (DEBUG_MODE) {
		printf("GL Window Creation\tOK\n");
	}

	if (!InitTimers(&LastCount)) {
		printf("Can't init the timers: %s\n", SDL_GetError());
		exit(1);
	} else if (DEBUG_MODE) {
		printf("Timers\t\t\tOK\n");
	}

	if (!InitGL()) {
		printf("Can't init GL: %s\n", SDL_GetError());
		exit(1);
	}
	if (!Initialize()) {
		printf("App init failed: %s\n", SDL_GetError());
		exit(1);
	}
	SDL_SetWindowFullscreen(sdlWindow, SDL_WINDOW_OPENGL);
	isFullscreen = false;
	ReshapeGL( SCREEN_WIDTH, SCREEN_HEIGHT );

	isProgramLooping = true;
	if(DEBUG_MODE) printf("Entering main while\r\n");
	while(isProgramLooping)
	{
		if(SDL_PollEvent( &EventData ))
		{
			switch( EventData.type )
			{

				case SDL_QUIT:		{
						isProgramLooping = false;
						if(DEBUG_MODE) printf("User input: Quit\n");
						break;
					}

				case SDL_WINDOWEVENT:
				{
					switch (EventData.window.event) {
					case SDL_WINDOWEVENT_SHOWN:
						AppStatus.Visible = true;
						if (DEBUG_MODE) printf("Window %d shown\n", EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_HIDDEN:
						AppStatus.Visible = false;
						AppStatus.MouseFocus = false;
						if (DEBUG_MODE) printf("Window %d hidden\n", EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_EXPOSED:
						AppStatus.Visible = true;
						if (DEBUG_MODE) printf("Window %d exposed\n", EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_MOVED:
						if (DEBUG_MODE) printf("Window %d moved to %d,%d\n",
							EventData.window.windowID, EventData.window.data1,
							EventData.window.data2);
						break;
					case SDL_WINDOWEVENT_RESIZED:
						ReshapeGL(EventData.window.data1, EventData.window.data2);
						if (DEBUG_MODE) printf("Window %d resized to %dx%d\n",
							EventData.window.windowID, EventData.window.data1,
							EventData.window.data2);
						break;
					case SDL_WINDOWEVENT_MINIMIZED:
						AppStatus.Visible = false;
						AppStatus.MouseFocus = false;
						if (DEBUG_MODE) printf("Window %d minimized\n", EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_MAXIMIZED:
						AppStatus.Visible = true;
						AppStatus.MouseFocus = true;
						if (DEBUG_MODE) printf("Window %d maximized\n", EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_RESTORED:
						AppStatus.Visible = true;
						AppStatus.MouseFocus = false;
						if (DEBUG_MODE) printf("Window %d restored\n", EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_ENTER:
						AppStatus.Visible = true;
						AppStatus.MouseFocus = true;
						if (DEBUG_MODE) printf("Mouse entered window %d\n",
							EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_LEAVE:
						AppStatus.Visible = true;
						AppStatus.MouseFocus = false;
						if (DEBUG_MODE) printf("Mouse left window %d\n", EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_FOCUS_GAINED:
						AppStatus.Visible = true;
						AppStatus.MouseFocus = true;
						if (DEBUG_MODE) printf("Window %d gained keyboard focus\n",
							EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_FOCUS_LOST:
						AppStatus.Visible = true;
						AppStatus.MouseFocus = false;
						if (DEBUG_MODE) printf("Window %d lost keyboard focus\n",
							EventData.window.windowID);
						break;
					case SDL_WINDOWEVENT_CLOSE:
						AppStatus.Visible = false;
						AppStatus.MouseFocus = false;
						if (DEBUG_MODE) printf("Window %d closed\n", EventData.window.windowID);
						break;
					default:
						if (DEBUG_MODE) printf("Window %d got unknown event %d\n",
							EventData.window.windowID, EventData.window.event);
						break;
					}
					break;
				}

				case SDL_KEYDOWN:	{
						AppStatus.KeyboardFocus = true;
						if (EventData.key.state == SDL_PRESSED) {
							sdlKey = EventData.key.keysym;
							if (DEBUG_MODE) printf("key pressed : %d\r\n", sdlKey);
						}
						break;
					}
				case SDL_KEYUP:	{
						AppStatus.KeyboardFocus = false;
						if (DEBUG_MODE) printf("key unpressed : %d\r\n", sdlKey);
						//sdlKey = 0;
						break;
					}

				case SDL_MOUSEBUTTONDOWN :	{
						if (DEBUG_MODE) printf("Mouse button %d pressed\r\n", EventData.button.button);
						switch( EventData.button.button ){
							case 1 :	ThrowNewBullet( 1.0f, 1.0f , 10000.0 ); //size, mass, force_multiplier
										break;
							case 3 :	mouselook = true;
										UpdateCamera(EventData.motion.x, EventData.motion.y);
										break;
							default :	break;
							}
						break;
					}
				case SDL_MOUSEBUTTONUP : {
					if (DEBUG_MODE) printf("Mouse button %d UNpressed\r\n", EventData.button.button);
					switch( EventData.button.button ){
						case 1 :	break;
						case 3 :	mouselook = false;
									break;
						default :	break;
					}
					break;
				}
				case SDL_MOUSEMOTION : {
					if (DEBUG_MODE) printf("Mouse motion : x=%d y=%d\r\n", EventData.motion.x, EventData.motion.y);
					if(mouselook){

						//not good (analyzing right now this, but it's compatible with moving a robot head... )
						//camera must move while the mouselook is ON and the pointer is not in the center (circle of 100px ?)

						UpdateCamera(EventData.motion.x, EventData.motion.y); // @suppress("Invalid arguments")
					}
					UpdatePointer(sdlSurface2DScreen, EventData.motion.x, EventData.motion.y); // @suppress("Invalid arguments")
				}
				// SDL_MOUSEWHEEL : zoom
			}
		}else{
			TickCount = SDL_GetTicks();
			AppUpdate(TickCount-LastCount, &sdlKey, AppStatus.KeyboardFocus ); // @suppress("Invalid arguments")
			LastCount = TickCount;
			Draw(sdlRenderer, sdlWindow, sdlSurface2DScreen, sdlTexture2DTexture);	// !!!!!!!!!!!!!!!!!!!!!! // @suppress("Invalid arguments")
		}
	}
	Deinitialize();
	SDL_GL_DeleteContext(glcontext);
	exit(0);
}

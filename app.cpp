// Includes
#ifdef WIN32													// If We're Under MSVC
	#include <windows.h>											// Include The Windows Header
#else															// Otherwise
	#include <stdio.h>												// Include The Standar IO Header
	#include <stdlib.h>												// And The Standard Lib (for exit())
#endif															// Then...

#include <time.h>
#include <math.h>												// We Require The Math Lib For Sin and Cos
#include <GL/gl.h>												// And Obviously The OpenGL Header
#include <GL/glu.h>												// And The GLu Heander
//#include <GL/glut.h>												// And The GLu Heander

#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>												// Finally: The SDL Header!
#include <SDL2/SDL_opengl.h>

//#include <assert.h>
#define dDOUBLE
#include "main.h"												// We're Including theHeader Where Defs And Prototypes Are
#include "camera.h"
#include "CSoundBank.h"
#include "render_objects.h"

float 		factor_3dpointer_adapt = 0.0042f;
char 		szHeightMapFile[256];

float		angle;												// Used To Rotate The Triangles
extern 		S_AppStatus AppStatus;									// We're Using This Struct As A Repository For The Application State (Visible, Focus, ecc)
float 		pointer_x,
			pointer_y,
			pointer_z,
			map_scale = 1.10f;
CCamera 	g_Camera;
bool		is_camera_attached=true;
GLuint 		texture[2];		//stockage pour une texture
float 		xrot,
			yrot,
			zrot;

float		cnt1, cnt2;											// Used To Move The Object On The Screen
float		Lx, Ly;												// We use all this variables to hold
Sint16		Ix, Iy;												// Values used for moving/rotating figures
int			rot1, rot2;											// Counter Variables
Sint16		IyOff, IxOff;										// Counter Variavles
SDL_Surface *App_Logo;											// We have 3 logo: an NeHe Logo...
SDL_Surface *SDL_Logo;											// ...an SDL Logo...
SDL_Surface *SD_Logo;											// ...and a SD Logo

char 		szCurTime[256];
time_t		curTime,
			lastkeyTime;
float		FPS, keyboard_delay=DEFAULT_KEYBOARD_DELAY;
bool		isLastKey_processed = false,
			draw_grid;

//sons
char 		*soundfile;
int 		SoundA;
int 		SoundB;

//pour les textures
GLuint		base;				// Base Display List For The Font Set
typedef struct												// Create A Structure
{
	GLubyte	*imageData;										// Image Data (Up To 32 Bits)
	GLuint	bpp;											// Image Color Depth In Bits Per Pixel.
	GLuint	width;											// Image Width
	GLuint	height;											// Image Height
	GLuint	texID;											// Texture ID Used To Select A Texture
} TextureImageTGA;
TextureImageTGA textureFonts[1];

//fog vars
GLfloat	fogColor[4] = {255.0f, 255.0f, 255.0f, 1.0f};
GLfloat density = 0.8f; //a definir pour le mode FOG GL_EXP
/* Variables Necessary For FogCoordfEXT */
#define GL_FOG_COORDINATE_SOURCE_EXT	0x8450
#define GL_FOG_COORDINATE_EXT			0x8451

////////////////////////////////////////////////////////////////// HEIGHTMAP
// Mesh Generation Paramaters

//#define NO_VBOS												// If Defined, VBOs Will Be Forced Off
// VBO Extension Definitions, From glext.h
#define GL_ARRAY_BUFFER_ARB 0x8892
#define GL_STATIC_DRAW_ARB 0x88E4
typedef void (APIENTRY * PFNGLBINDBUFFERARBPROC) (GLenum target, GLuint buffer);
typedef void (APIENTRY * PFNGLDELETEBUFFERSARBPROC) (GLsizei n, const GLuint *buffers);
typedef void (APIENTRY * PFNGLGENBUFFERSARBPROC) (GLsizei n, GLuint *buffers);
//typedef void (APIENTRY * PFNGLBUFFERDATAARBPROC) (GLenum target, int size, const GLvoid *data, GLenum usage);

// VBO Extension Function Pointers
PFNGLGENBUFFERSARBPROC glGenBuffersARB = NULL;					// VBO Name Generation Procedure
PFNGLBINDBUFFERARBPROC glBindBufferARB = NULL;					// VBO Bind Procedure
PFNGLBUFFERDATAARBPROC glBufferDataARB = NULL;					// VBO Data Loading Procedure
PFNGLDELETEBUFFERSARBPROC glDeleteBuffersARB = NULL;			// VBO Deletion Procedure

class CVert														// Vertex Class
{
public:
	GLfloat x;													// X Component
	GLfloat y;													// Y Component
	GLfloat z;													// Z Component
};
typedef CVert CVec;												// The Definitions Are Synonymous

class CTexCoord													// Texture Coordinate Class
{
public:
	GLfloat u;													// U Component
	GLfloat v;													// V Component
};

class CMesh
{
public:
	// Mesh Data
	GLuint			m_nVertexCount;								// Vertex Count
	CVert*			m_pVertices;								// Vertex Data
	CTexCoord*		m_pTexCoords;								// Texture Coordinates
	unsigned int	m_nTextureId;								// Texture ID

	// Vertex Buffer Object Names
	unsigned int	m_nVBOVertices;								// Vertex VBO Name
	unsigned int	m_nVBOTexCoords;							// Texture Coordinate VBO Name

	// Temporary Data
	SDL_Surface* m_pTextureImage;							// Heightmap Data

public:
	CMesh();													// Mesh Constructor
	~CMesh();													// Mesh Deconstructor

	// Heightmap Loader
	bool LoadHeightmap( char* szPath, float flHeightScale, float flResolution );
	// Single Point Height
	float PtHeight( int nX, int nY );
	// VBO Build Function
	void BuildVBOs();
};

bool		g_fVBOSupported = false;							// ARB_vertex_buffer_object supported?
CMesh*		g_pMesh = NULL;										// Mesh Data
float		g_flYRot = 0.0f;									// Rotation
int			g_nFPS = 0, g_nFrames = 0;							// FPS and FPS Counter
int			g_dwLastFPS = 0;									// Last FPS Check Time

/*******************************************************************************
 * User avatar
 ******************************************************************************/
class avatar{
	public:
		float	xforce;
		float	yforce;
		float	zforce;

		float	xrforce;
		float	yrforce;
		float	zrforce;

		int		lastcommand;
		float	force_timeout; //in milliseconds
		bool	isflying;		//0=on ground	1=flying
	public:
		avatar();
		~avatar();
};


/*******************************************************************************
 * Core objects class managed by ODE
 ******************************************************************************/
class metaobject {
	public:
		dBodyID 	body;
		dGeomID 	geom;
		dMass 		m;

		const dReal 		*pos;
		const dReal 		*R;

		GLuint	texture;

		char name[256];
		int type;

		float x, y, z;
		float x_look_vector, y_look_vector, z_look_vector;	// orientation
		float colorR,colorG,colorB, alpha;
		float size, speed, acceleration, mass;
		float lifetime; // en secondes (-1 = vie infinie de l'objet)
		char* effects[32];
		metaobject* ptr_sub_objects[256]; //a rendre dynamique

	public:
		metaobject();
		~metaobject();
		bool drawobject();
};



/*******************************************************************************
 * Virtual world class managed by ODE
 * @author: Louis David Venancio
 * @date: 08.01.23
 ******************************************************************************/
class metaworld {
	public:
		dWorldID 			world;
		dSpaceID 			space;
		dJointGroupID 		contactgroup;
		bool				do_quickstep;
		float				world_step;
		int					quickstep_iterations;
		int					max_contacts;
		dContact			collision_callback_contact[3];

		dHeightfieldDataID 	heightmap_dataID;
		double 				heightmap_data[512][512];
		dGeomID 			heightmap_geom;

		metaobject 			*user_avatar;
		metaobject 			*objects[MAX_WORLD_OBJECTS];		//replace by vectors
		int					active_objects_count;

		metaobject 			*bullets[MAX_WORLD_OBJECTS];		//replace by vectors
		int					bullets_count;

		struct camera{ 		float x;
							float y;
							float z;
							float x_direction;
							float y_direction;
							float z_direction; };
	public:
		bool 				update();
		void 				reset();
		metaworld();
		~metaworld();
};

metaworld 		*metaworld1;
//////////////////////////////////////////////////////////////////



bool IsExtensionSupported( char* szTargetExtension )
{
	const unsigned char *pszExtensions = NULL;
	const unsigned char *pszStart;
	unsigned char *pszWhere, *pszTerminator;

	// Extension names should not have spaces
	pszWhere = (unsigned char *) strchr( szTargetExtension, ' ' );
	if( pszWhere || *szTargetExtension == '\0' )
		return false;

	// Get Extensions String
	pszExtensions = glGetString( GL_EXTENSIONS );

	// Search The Extensions String For An Exact Copy
	pszStart = pszExtensions;
	for(;;)
	{
		pszWhere = (unsigned char *) strstr( (const char *) pszStart, szTargetExtension );
		if( !pszWhere )
			break;
		pszTerminator = pszWhere + strlen( szTargetExtension );
		if( pszWhere == pszStart || *( pszWhere - 1 ) == ' ' )
			if( *pszTerminator == ' ' || *pszTerminator == '\0' )
				return true;
		pszStart = pszTerminator;
	}
	return false;
}
bool LoadTGA(TextureImageTGA *texture3265, char *filename)			// Loads A TGA File Into Memory
{
	GLubyte		TGAheader[12]={0,0,2,0,0,0,0,0,0,0,0,0};	// Uncompressed TGA Header
	GLubyte		TGAcompare[12];								// Used To Compare TGA Header
	GLubyte		header[6];									// First 6 Useful Bytes From The Header
	GLuint		bytesPerPixel;								// Holds Number Of Bytes Per Pixel Used In The TGA File
	GLuint		imageSize;									// Used To Store The Image Size When Setting Aside Ram
	GLuint		temp;										// Temporary Variable
	GLuint		type=GL_RGBA;								// Set The Default GL Mode To RBGA (32 BPP)

	FILE *file = fopen(filename, "rb");						// Open The TGA File
	if(DEBUG_MODE) printf("Loading TGA %s\n", filename);

	if(	file==NULL ||										// Does File Even Exist?
		fread(TGAcompare,1,sizeof(TGAcompare),file)!=sizeof(TGAcompare) ||	// Are There 12 Bytes To Read?
		memcmp(TGAheader,TGAcompare,sizeof(TGAheader))!=0				||	// Does The Header Match What We Want?
		fread(header,1,sizeof(header),file)!=sizeof(header))				// If So Read Next 6 Header Bytes
	{
		if (file == NULL)									// Did The File Even Exist? *Added Jim Strong*
			return false;									// Return False
		else
		{
			fclose(file);									// If Anything Failed, Close The File
			return false;									// Return False
		}
	}
	else if (DEBUG_MODE) {
		printf("Loaded %s\t\tOK\n", filename);
	}

	texture3265->width  = header[1] * 256 + header[0];			// Determine The TGA Width	(highbyte*256+lowbyte)
	texture3265->height = header[3] * 256 + header[2];			// Determine The TGA Height	(highbyte*256+lowbyte)

 	if(	texture3265->width	<=0	||								// Is The Width Less Than Or Equal To Zero
		texture3265->height	<=0	||								// Is The Height Less Than Or Equal To Zero
		(header[4]!=24 && header[4]!=32))					// Is The TGA 24 or 32 Bit?
	{
		fclose(file);										// If Anything Failed, Close The File
		return false;										// Return False
	}

	texture3265->bpp	= header[4];							// Grab The TGA's Bits Per Pixel (24 or 32)
	bytesPerPixel	= texture3265->bpp/8;						// Divide By 8 To Get The Bytes Per Pixel
	imageSize		= texture3265->width*texture3265->height*bytesPerPixel;	// Calculate The Memory Required For The TGA Data

	texture3265->imageData=(GLubyte *)malloc(imageSize);		// Reserve Memory To Hold The TGA Data

	if(	texture3265->imageData==NULL ||							// Does The Storage Memory Exist?
		fread(texture3265->imageData, 1, imageSize, file)!=imageSize)	// Does The Image Size Match The Memory Reserved?
	{
		if(texture3265->imageData!=NULL)						// Was Image Data Loaded
			free(texture3265->imageData);						// If So, Release The Image Data

		fclose(file);										// Close The File
		return false;										// Return False
	}

	for(int i=0; i<int(imageSize); i+=bytesPerPixel)		// Loop Through The Image Data
	{														// Swaps The 1st And 3rd Bytes ('R'ed and 'B'lue)
		temp=texture3265->imageData[i];							// Temporarily Store The Value At Image Data 'i'
		texture3265->imageData[i] = texture3265->imageData[i + 2];	// Set The 1st Byte To The Value Of The 3rd Byte
		texture3265->imageData[i + 2] = temp;					// Set The 3rd Byte To The Value In 'temp' (1st Byte Value)
	}

	fclose (file);											// Close The File

	// Build A Texture From The Data
	glGenTextures(1, &texture3265->texID);					// Generate OpenGL texture IDs

	glBindTexture(GL_TEXTURE_2D, texture3265->texID);			// Bind Our Texture
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);	// Linear Filtered
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);	// Linear Filtered

	if (texture3265[0].bpp==24)									// Was The TGA 24 Bits
	{
		type=GL_RGB;										// If So Set The 'type' To GL_RGB
	}

	glTexImage2D(GL_TEXTURE_2D, 0, type, texture3265[0].width, texture3265[0].height, 0, type, GL_UNSIGNED_BYTE, texture3265[0].imageData);

	return true;											// Texture Building Went Ok, Return True
}

void BuildFont()									// Build Our Font Display List
{
	if (DEBUG_MODE) printf("Building Font from texture\n");
	base=glGenLists(256);									// Creating 256 Display Lists
	glBindTexture(GL_TEXTURE_2D, textureFonts[0].texID);		// Select Our Font Texture
	for (int loop1=0; loop1<256; loop1++)					// Loop Through All 256 Lists
	{
		float cx=float(loop1%16)/16.0f;						// X Position Of Current Character
		float cy=float(loop1/16)/16.0f;						// Y Position Of Current Character

		glNewList(base+loop1,GL_COMPILE);					// Start Building A List
			glBegin(GL_QUADS);								// Use A Quad For Each Character
				glTexCoord2f(cx,1.0f-cy-0.0625f);			// Texture Coord (Bottom Left)
				glVertex2d(0,16);							// Vertex Coord (Bottom Left)
				glTexCoord2f(cx+0.0625f,1.0f-cy-0.0625f);	// Texture Coord (Bottom Right)
				glVertex2i(16,16);							// Vertex Coord (Bottom Right)
				glTexCoord2f(cx+0.0625f,1.0f-cy-0.001f);	// Texture Coord (Top Right)
				glVertex2i(16,0);							// Vertex Coord (Top Right)
				glTexCoord2f(cx,1.0f-cy-0.001f);			// Texture Coord (Top Left)
				glVertex2i(0,0);							// Vertex Coord (Top Left)
			glEnd();										// Done Building Our Quad (Character)
			glTranslated(14,0,0);							// Move To The Right Of The Character
		glEndList();										// Done Building The Display List
	}														// Loop Until All 256 Are Built
	if (DEBUG_MODE) printf("Done Building Font from texture\n");
}

void KillFont()										// Delete The Font From Memory
{
	glDeleteLists(base,256);								// Delete All 256 Display Lists
}

GLvoid glPrint(float x, float y, int set, const char *fmt, ...)	// Where The Printing Happens
{
	char		text[1024];									// Holds Our String
	va_list		ap;											// Pointer To List Of Arguments

	if (fmt == NULL)										// If There's No Text
		return;												// Do Nothing

	va_start(ap, fmt);										// Parses The String For Variables
	    vsprintf(text, fmt, ap);							// And Converts Symbols To Actual Numbers
	va_end(ap);												// Results Are Stored In Text

	if (set>1){
		set=1;
	}
	glLoadIdentity();										// Reset The Modelview Matrix
			glTranslatef(x, y, -0.7f);									// Position The Text (0,0 - Top Left)
			glRotatef(180,1,0,0);
			glScalef(0.0015f,0.0015f,1.0f);

			glColor4f(255.0f, 255.0f, 255.0f, 1.0f);
			glBindTexture(GL_TEXTURE_2D, textureFonts[0].texID);
			glListBase(base-32+(128*set));							// Choose The Font Set (0 or 1)
			glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);
	glFlush();
}


/*******************************************************************************
 * Textures:
 ******************************************************************************/
int LoadGLTextures()
{
    int Status = false;
    SDL_Surface *TextureImage[2];

//terrain
	if (DEBUG_MODE) printf("Loading Terrain Texture from file data/heightmap00000001.bmp\n");	//hardcoded on purpose
    if ( ( TextureImage[0] = IMG_Load( "data/heightmap00000001.bmp" ) ) ){
		glGenTextures( 1, &texture[0] );
		glBindTexture( GL_TEXTURE_2D, texture[0] );
		glTexImage2D( GL_TEXTURE_2D, 0, 3, TextureImage[0]->w,
			  TextureImage[0]->h, 0, GL_RGB,
			  GL_UNSIGNED_BYTE, TextureImage[0]->pixels );
		glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST );	//voir http://www.opengl.org/sdk/docs/man/xhtml/glTexParameter.xml
		glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST );
		Status = true;
		if(DEBUG_MODE) printf("Ground Texture Loaded : data/heightmap00000001.bmp\n");
    }
    if ( TextureImage[0] )
	    SDL_FreeSurface( TextureImage[0] );

//cubes
	if (DEBUG_MODE) printf("Loading Cubes textures data/texture00000001.bmp\n");		//hardcoded on purpose
    if ( ( TextureImage[1] = IMG_Load( "data/texture00000001.bmp" ) ) ){
	    glGenTextures( 1, &texture[1] );
	    glBindTexture( GL_TEXTURE_2D, texture[1] );
	    glTexImage2D( GL_TEXTURE_2D, 0, 3, TextureImage[1]->w,
			  TextureImage[1]->h, 0, GL_RGB,
			  GL_UNSIGNED_BYTE, TextureImage[1]->pixels );
	    glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST );
	    glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST );
		Status = true;
		if(DEBUG_MODE) printf("Cubes Texture Loaded : data/texture00000001.bmp\n");
    }
    if ( TextureImage[1] )
	    SDL_FreeSurface( TextureImage[1] );


    return Status;
}
																				//fog code
int Extension_Init()
{
    char extensions[ 16384 ];
    char Extension_Name[] = "GL_EXT_fog_coord";
    char *buf;

    sprintf( extensions, "%s", (char *)glGetString( GL_EXTENSIONS ) );
    buf = strtok( extensions, " " );
    while( buf != NULL )
    {
	if( !strcmp( Extension_Name, buf ) )
	{
	    if(DEBUG_MODE) printf("%s found, great.\n", Extension_Name );
	    return true;
	}
	buf = strtok( NULL, " " );
    }

    if(DEBUG_MODE) printf("%s\n", (char *)glGetString( GL_EXTENSIONS ) );
    if(DEBUG_MODE) printf("%s not found, dammit.\n", Extension_Name );
    return false;
}



///////////////////////////////////////////////////////////////////////// INIT
bool InitGL()
{
	char szFontTarga[256];
	if(DEBUG_MODE) printf("GL glEnable GL_TEXTURE_2D");
	glEnable( GL_TEXTURE_2D );
	if (DEBUG_MODE) printf("\tOK\n");

	////////////////////////////////////////////////////////////// FONT
	sprintf( szFontTarga, "data/font_neon.tga" );
	if (!LoadTGA(&textureFonts[0], szFontTarga) )	{
		if(DEBUG_MODE) printf("Error loading Font TGA image\n");
		return false;
	}else{
		if(DEBUG_MODE) printf("Font TGA image ok : texture id = %d\n",textureFonts[0].texID);
	}
	BuildFont();
	if(DEBUG_MODE) printf("Built font ID : %d\n",textureFonts[0].texID);

	////////////////////////////////////////////////////////// TEXTURES
	if ( !LoadGLTextures() ){
		if(DEBUG_MODE) printf("Error loading textures\n");
		return false;
	}else{
		if(DEBUG_MODE) printf("Textures Loaded\n");
	}

	//////////////////////////////////////////////////////////// FOG
	if (!Extension_Init()){
		if(DEBUG_MODE) printf("Error loading FOG extension\n");
		return false;
	}

	/////////////////////////////////////////////////////// OPENGL INIT
	glClearColor(0.0f,0.0f,0.0f,0.5f);
	glClearDepth(1.0f);

	////////////////////////////////// FOG
	glEnable(GL_FOG);													// Enable Fog
	glFogi(GL_FOG_MODE, GL_LINEAR);										// Fog Fade Is Linear
	glFogi(GL_FOG_MODE, GL_EXP);
	glFogfv(GL_FOG_COLOR, fogColor);									// Set The Fog Color
	glFogf (GL_FOG_DENSITY, density);
	glFogf(GL_FOG_START,  1.0f);										// Set The Fog Start
	glFogf(GL_FOG_END,    200.0f);										// Set The Fog End
	glHint(GL_FOG_HINT, GL_NICEST);										// Per-Pixel Fog Calculation
	glFogi(GL_FOG_COORDINATE_SOURCE_EXT, GL_FOG_COORDINATE_EXT);		// Set Fog Based On Vertice Coordinates

	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);
	glShadeModel(GL_SMOOTH);
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

	GLfloat lightKa[] = {.2f, .2f, .2f, 1.0f};  // ambient light
    GLfloat lightKd[] = {.7f, .7f, .7f, 1.0f};  // diffuse light
    GLfloat lightKs[] = {1, 1, 1, 1};           // specular light

    glLightfv(GL_LIGHT0, GL_AMBIENT, lightKa);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightKd);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightKs);

    float lightPos[4] = {0, 200, 0, 1}; // positional light
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

	glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);                        // MUST enable each light source after configuration
	glEnable(GL_COLOR_MATERIAL);

	GLfloat matSpecular[] = { 1.0, 1.0, 1.0};
	GLfloat matAmbientDiffuse[] = {1.0, 1.0, 1.0};
	glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
	glMateriali(GL_FRONT, GL_SHININESS, 20);
	glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, matAmbientDiffuse);

	glBlendFunc(GL_SRC_ALPHA,GL_ONE);
	glEnable(GL_BLEND);

	SDL_ShowCursor(SDL_DISABLE);	// SDL_DISABLE

	if(DEBUG_MODE) printf("GL Initialisation OK\n");
	return true;												// Return TRUE (Initialization Successful)
}





/*******************************************************************************
	88             88         88            88 88
	88             ""   ,d    ""            88 ""
	88                  88                  88
	88 8b,dPPYba,  88 MM88MMM 88 ,adPPYYba, 88 88 888888888  ,adPPYba,
	88 88P'   `"8a 88   88    88 ""     `Y8 88 88      a8P" a8P_____88
	88 88       88 88   88    88 ,adPPPPP88 88 88   ,d8P'   8PP"""""""
	88 88       88 88   88,   88 88,    ,88 88 88 ,d8"      "8b,   ,aa
	88 88       88 88   "Y888 88 `"8bbdP"Y8 88 88 888888888  `"Ybbd8"'
 ******************************************************************************/
bool Initialize()
{
	char szExtensionName[256];
	float start_y=0;

	/*feenableexcept(FE_INVALID |
                   FE_DIVBYZERO |
                   FE_OVERFLOW  |
                   FE_UNDERFLOW);	//floating point exceptions management
				   */
	AppStatus.Visible		= true;
	AppStatus.MouseFocus	= true;
	AppStatus.KeyboardFocus = true;


	//position initiale du pointeur de souris 3D
	pointer_x = 0.0f;
	pointer_y = 0.0f;
	pointer_z = -1.2f;

	//keyboard
	lastkeyTime = time(NULL);

	/////////////////////////////////////////////////////////////// SOUND
/*	if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 4096) < 0) {
	    if(DEBUG_MODE) printf("Mix_OpenAudio Error : unable to init\n");
		return false;
	}
	sprintf( soundfile, "data/sounda.wav");
	if((SoundA = CSoundBank::SoundControl.OnLoad(soundfile)) == -1) {
		if(DEBUG_MODE) printf("Mix_OpenAudio Error : unable to load %s\n", soundfile);
		return false;
	}
	sprintf( soundfile, "data/soundb.wav");
	if((SoundB = CSoundBank::SoundControl.OnLoad(soundfile)) == -1) {
		if(DEBUG_MODE) printf("Mix_OpenAudio Error : unable to load %s\n", soundfile);
		return false;
	}
*/

	// Load The Mesh Data for the HEIGHT MAP
	/*if (argc>1) {
		sprintf( szHeightMapFile, "terrain04.bmp", argv[1]);
	}else{
		printf("No Heightmap given, please give me a 512x512 bmp file.\n");
	}*/

	if(DEBUG_MODE) printf("Initialize: heightmap CMesh\n");
	g_pMesh = new CMesh();										// Instantiate Our Mesh
	if( !g_pMesh->LoadHeightmap("data/heightmap00000001.bmp", MESH_HEIGHTSCALE,	MESH_RESOLUTION ) )	{
		if(DEBUG_MODE) printf("Error Loading Heightmap %s\n",szHeightMapFile);
		return false;
	}else{
		if(DEBUG_MODE) printf("Loaded Heightmap %s\n",szHeightMapFile);
	}

	// Check For VBOs Supported
	if(DEBUG_MODE) printf("Checking for extensions.....");
#ifndef NO_VBOS
	sprintf( szExtensionName, "GL_ARB_vertex_buffer_object");
	g_fVBOSupported = IsExtensionSupported( szExtensionName );
	if( g_fVBOSupported )
	{
		if(DEBUG_MODE) printf("VBOs supported, great!\n");
		// Get Pointers To The GL Functions
		glGenBuffersARB = (PFNGLGENBUFFERSARBPROC) SDL_GL_GetProcAddress("glGenBuffersARB");
		glBindBufferARB = (PFNGLBINDBUFFERARBPROC) SDL_GL_GetProcAddress("glBindBufferARB");
		glBufferDataARB = (PFNGLBUFFERDATAARBPROC) SDL_GL_GetProcAddress("glBufferDataARB");
		glDeleteBuffersARB = (PFNGLDELETEBUFFERSARBPROC) SDL_GL_GetProcAddress("glDeleteBuffersARB");
		// Load Vertex Data Into The Graphics Card Memory
		g_pMesh->BuildVBOs();									// Build The VBOs
	}
#else /* NO_VBOS */
	g_fVBOSupported = false;
	if(DEBUG_MODE) printf("VBOs not supported , too bad!\n");
#endif

	////////////////////////////////////////////////////////////////////////////////////////////world init !
	if(DEBUG_MODE) printf("Open Dynamics Engine Init\n");
    dInitODE ();
    metaworld1 = new metaworld();
    if(DEBUG_MODE) printf("virtual world class instanciated\n");

    /////////////////// Heighmap, transformation pour lecture par dGeomHeightfieldDataBuildDouble
    int nX, nZ;
	for( nX = 0; nX < g_pMesh->m_pTextureImage->w; nX += 1 )
	{
		for( nZ = 0; nZ < g_pMesh->m_pTextureImage->h; nZ += 1 )
		{
			metaworld1->heightmap_data[nZ][nX] = (double) (g_pMesh->PtHeight( nX, nZ ) *  MESH_HEIGHTSCALE);
		}
	}
	metaworld1->heightmap_dataID = dGeomHeightfieldDataCreate ();
    dGeomHeightfieldDataBuildDouble(metaworld1->heightmap_dataID,
    								(const double *) &metaworld1->heightmap_data,
    								0, 										//local copy?
    								g_pMesh->m_pTextureImage->w,			//width
    								g_pMesh->m_pTextureImage->h,			//depth
    								g_pMesh->m_pTextureImage->w,			//width samples
    								g_pMesh->m_pTextureImage->h,			//depth samples
    								1,										//scale
    								0.1f,									//offset
    								100000.0f,									//thikness
    								0 ); 									// int bWrap

    dGeomHeightfieldDataSetBounds (metaworld1->heightmap_dataID, 0.0f, 1000.0f);
    metaworld1->heightmap_geom = dCreateHeightfield(metaworld1->space, metaworld1->heightmap_dataID , 0);
    dGeomHeightfieldSetHeightfieldData(metaworld1->heightmap_geom, metaworld1->heightmap_dataID);
    if(DEBUG_MODE) printf("ODE Ground Heightmap OK ! > W x H = %d x %d > %d vertices\n", g_pMesh->m_pTextureImage->w, g_pMesh->m_pTextureImage->h, g_pMesh->m_nVertexCount);

	//Camera Position
    start_y = (g_pMesh->PtHeight( 128, 128 ) )+2;
	g_Camera.PositionCamera(CAMERA_POSITION_START_X, start_y, CAMERA_POSITION_START_Z,
		CAMERA_LOOKAT_X, start_y, CAMERA_LOOKAT_Z,   0, 1, 0);

	lastkeyTime=0;
	return true;
}


void Deinitialize(void)
{
	if(DEBUG_MODE) printf("closing sound\n");
	/*if (CSoundBank::SoundControl.SoundList[0] != NULL) {
		Mix_CloseAudio();
	}*/

	//ODE clean up
	if(DEBUG_MODE) printf("ODE clean up\n");
	dGeomHeightfieldDataDestroy(metaworld1->heightmap_dataID);
	dJointGroupDestroy (metaworld1->contactgroup);
	dSpaceDestroy (metaworld1->space);
	dWorldDestroy (metaworld1->world);
	dCloseODE();

	if( g_pMesh )												// Deallocate Our Mesh Data
		delete g_pMesh;											// And Delete VBOs
	g_pMesh = NULL;
	if(DEBUG_MODE) printf("App De-Init complete\n");
}





/*******************************************************************************
	88        88                      88
	88        88                      88              ,d
	88        88                      88              88
	88        88 8b,dPPYba,   ,adPPYb,88 ,adPPYYba, MM88MMM ,adPPYba,
	88        88 88P'    "8a a8"    `Y88 ""     `Y8   88   a8P_____88
	88        88 88       d8 8b       88 ,adPPPPP88   88   8PP"""""""
	Y8a.    .a8P 88b,   ,a8" "8a,   ,d88 88,    ,88   88,  "8b,   ,aa
	 `"Y8888Y"'  88`YbbdP"'   `"8bbdP"Y8 `"8bbdP"Y8   "Y888 `"Ybbd8"'
				 88
				 88
 ******************************************************************************/

void AppUpdate(Uint32 Milliseconds, SDL_Keysym* Key, bool keyboard_focus)
{
	// keyboard_focus = 1 => check keysym
	//  else animate the world !

 	float speed = DEFAULT_MOVEMENT_SPEED; // keyboard_delay= 100;
	curTime = time(NULL);
	sprintf( szCurTime, "%s", ctime(&curTime));
	//if(DEBUG_MODE) SDL_Log("%s app update", szCurTime);

	if(Milliseconds>0){
		FPS = 1000/Milliseconds;
	}

	if(keyboard_focus == true){
		//if (curTime - lastkeyTime > keyboard_delay) {
		//	lastkeyTime = curTime;
			switch (Key->scancode) {
				case SDL_SCANCODE_ESCAPE:
					TerminateApplication();
					break;
				case SDL_SCANCODE_F1:
					ToggleFullscreen();
					break;
				case SDL_SCANCODE_UP:
					g_Camera.MoveCamera(speed);
					break;
				case SDL_SCANCODE_DOWN:
					g_Camera.MoveCamera(-speed);
					break;
				case SDL_SCANCODE_LEFT:
					g_Camera.StrafeCamera(-speed);
					break;
				case SDL_SCANCODE_RIGHT:
					g_Camera.StrafeCamera(speed);
					break;
				case SDL_SCANCODE_RSHIFT:
					g_Camera.ClimbCamera(speed);
					break;
				case SDL_SCANCODE_RCTRL:
					g_Camera.LowerCamera(speed);
					break;

				case SDL_SCANCODE_R:
					metaworld1->reset();
					break;
				case SDL_SCANCODE_T:
					//BuildTower(int bricks, float brick_angle, float tower_diameter, float brick_size, float brick_mass, int bricks_per_layer)
					BuildTower(20, 0.0f, 2.0f, 0.5f, 1.0f, 5);
					break;
				case SDL_SCANCODE_Y:
					BuildTower(40, 0.0f, 2.0f, 0.5f, 1.0f, 5);
					break;
				case SDL_SCANCODE_U:
					BuildTower(80, 0.0f, 2.0f, 0.5f, 1.0f, 5);
					break;
				case SDL_SCANCODE_V:
					AddBrick(0.05f);
					break;
				case SDL_SCANCODE_B:
					AddBrick(2.0f);
					break;
				case SDL_SCANCODE_N:
					AddBrick(4.0f);
					break;
				case SDL_SCANCODE_G:
					if (draw_grid){
						draw_grid = false;
					}else{
						draw_grid = true;
					}
					break;

				default: if(DEBUG_MODE) SDL_Log("unknown input");
					break;
			}
			isLastKey_processed = true;
		//}
	}

	/* old code
		if( App_Keys[SDLK_g] && curTime - lastkeyTime > keyboard_delay) {
			lastkeyTime = curTime;
			if (draw_grid){
				draw_grid = false;
			}else{
				draw_grid = true;
			}
		}

		if( App_Keys[SDLK_F2] && curTime - lastkeyTime > keyboard_delay ) {	// SON !
			if(DEBUG_MODE) printf("sound 1\n");
			//CSoundBank::SoundControl.Play(SoundA);
			lastkeyTime = curTime;
		}
		if( App_Keys[SDLK_F3] && curTime - lastkeyTime > keyboard_delay ) {
			if(DEBUG_MODE) printf("sound 2\n");
			//CSoundBank::SoundControl.Play(SoundB);
			lastkeyTime = curTime;
		}

	}
	*/
	//if(Milliseconds>0){
		//if(DEBUG_MODE) printf("milliseconds : %d\n", Milliseconds);
		metaworld1->update();					// Call to world update (par david)
	//}
	angle += Milliseconds / 5.0f;						// Update Angle Based On The Clock
	g_Camera.Update();											// Update the camera every frame
}

void UpdateCamera(Uint16 mouse_x, Uint16 mouse_y){

	g_Camera.SetViewByMouse(mouse_x, mouse_y);				// Move the camera's view by the mouse
}

void UpdatePointer(SDL_Surface *Screen, Uint16 x, Uint16 y){
	pointer_x =  -((Screen->w / 2)-x) * factor_3dpointer_adapt;
	pointer_y =  ((Screen->h / 2)-y) * factor_3dpointer_adapt;
}

void Draw(SDL_Renderer* sdlRenderer, SDL_Window* sdlWindow, SDL_Surface* sdl2DScreen, SDL_Texture* sdl2DTexture){
	Draw2D(sdl2DScreen);
	Draw3D();
	SDL_GL_SwapWindow(sdlWindow);
}









/*******************************************************************************
  DRAW 3D !
 ******************************************************************************/
void Draw3D()
{
	int ks=0;
	CVector3 camera_m_vPosition, camera_m_vView;
	float 	hud_start_x = -0.95f,
			hud_start_y = 0.75f,
			hud_text_vertical_spacing = 0.03f;

	camera_m_vPosition = g_Camera.Position();
	camera_m_vView = g_Camera.View();

	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glLoadIdentity();
		g_Camera.Look();

		////////////////////////////// Height MAP
		glPushMatrix();
			glDisable(GL_BLEND);
			//glBindTexture( GL_TEXTURE_2D, g_pMesh->m_nTextureId );
			glBindTexture( GL_TEXTURE_2D, texture[0] );
			glEnableClientState( GL_VERTEX_ARRAY );						// Enable Vertex Arrays
			glEnableClientState( GL_TEXTURE_COORD_ARRAY );				// Enable Texture Coord Arrays
			if( g_fVBOSupported )
			{
				glBindBufferARB( GL_ARRAY_BUFFER_ARB, g_pMesh->m_nVBOVertices );
				glVertexPointer( 3, GL_FLOAT, 0, (char *) NULL );		// Set The Vertex Pointer To The Vertex Buffer
				glBindBufferARB( GL_ARRAY_BUFFER_ARB, g_pMesh->m_nVBOTexCoords );
				glTexCoordPointer( 2, GL_FLOAT, 0, (char *) NULL );		// Set The TexCoord Pointer To The TexCoord Buffer
			} else
			{
				glVertexPointer( 3, GL_FLOAT, 0, g_pMesh->m_pVertices ); // Set The Vertex Pointer To Our Vertex Data
				glTexCoordPointer( 2, GL_FLOAT, 0, g_pMesh->m_pTexCoords ); // Set The Vertex Pointer To Our TexCoord Data
			}
			// Render !!!!! <<<<<<<<
			glDrawArrays( GL_TRIANGLES, 0, g_pMesh->m_nVertexCount );	// Draw All Of The Triangles At Once
			glDisableClientState( GL_VERTEX_ARRAY );					// Disable Vertex Arrays
			glDisableClientState( GL_TEXTURE_COORD_ARRAY );				// Disable Texture Coord Arrays
			glEnable(GL_BLEND);
		glPopMatrix();

		if(draw_grid){
			Draw3DSGrid();
		}

		/***************************************************************************
		OBJETS
		***************************************************************************/
		//if(DEBUG_MODE) printf("*** Renderer: drawing objects\n");	//too much log
		for(ks=0; ks < metaworld1->active_objects_count; ks++){
			metaworld1->objects[ks]->drawobject();
		}
		//if(DEBUG_MODE) printf("*** Renderer: drawing bullets\n"); //too much log
		for(ks=0; ks < metaworld1->bullets_count; ks++){
			metaworld1->bullets[ks]->drawobject();
		}
	glFlush();

	glLoadIdentity();
		Draw3DPointer(pointer_x, pointer_y, pointer_z, angle);
		//draw direction line
		if(DEBUG_MODE){	//used to work, needs some fixing
			glDisable(GL_BLEND);
			glPushMatrix();
			glBegin(GL_LINES);
				//glBindTexture( GL_TEXTURE_2D, 0 );
				glColor4f(0.0f , 0.0f, 255.0f, 1.0f);
				//line start
				glVertex3i(camera_m_vPosition.x, camera_m_vPosition.y, camera_m_vPosition.z);
				//line end
				glVertex3i(camera_m_vView.x, camera_m_vView.y, camera_m_vView.z);
				//glVertex3i(pointer_x, pointer_y, pointer_z);
			glEnd();
			glPopMatrix();
			glEnable(GL_BLEND);
		}
		Draw3D_HUD(hud_start_x, hud_start_y+0.25f, -1.0f, angle);

		glPrint(hud_start_x, hud_start_y, 0,"%s / v%s", APP_NAME, APP_VERSION);
		glPrint(hud_start_x+1.0f, hud_start_y, 0, "FPS: %.1f", FPS);

		glPrint(hud_start_x, hud_start_y - hud_text_vertical_spacing, 0, "camera x=%.1f y=%.1f z=%.1f", camera_m_vPosition.x, camera_m_vPosition.y, camera_m_vPosition.z);
		glPrint(hud_start_x, hud_start_y - (hud_text_vertical_spacing*2), 0, "Time: %s", szCurTime);
		glPrint(hud_start_x, hud_start_y - (hud_text_vertical_spacing*3), 0, "Objects: %d", metaworld1->active_objects_count);
		glPrint(hud_start_x, hud_start_y - (hud_text_vertical_spacing*4), 0, "Bullets: %d", metaworld1->bullets_count);
	glFlush();
	return;
}


void Draw2D(SDL_Surface *S)
{
//	static SDL_Rect src1={0,0,0,0};
					//src2={0,0,0,0};

/*	SDL_FillRect(S, &src1, SDL_MapRGBA(S->format,0,0,0,0));

	src1.x = 1;
	src1.y = 1;

	src1.w = App_Logo->w;
	src1.h = App_Logo->h;

	SDL_BlitSurface(App_Logo, NULL, S, &src1);
	SDL_UpdateRects(S, 1, &src1);
*/
/*	SDL_FillRect(S, &src2, SDL_MapRGBA(S->format,0,0,0,0));		//debug heightmap
	src2.x = 1;
	src2.y = 150;
	src2.w = g_pMesh->m_pTextureImage->w;
	src2.h = g_pMesh->m_pTextureImage->h;

	SDL_BlitSurface(g_pMesh->m_pTextureImage, NULL, S, &src2);
	SDL_UpdateRects(S, 1, &src2);
*/

/*	SDL_FillRect(S, &src2, SDL_MapRGBA(S->format,0,0,0,0));


	src2.x = (Ix+=IxOff);
	src2.y = (Sint16)((SCREEN_H+SDL_Logo->h)/2+(sin(Ly)*170)-SCREEN_H/6);

	if(Ix>SCREEN_W-SDL_Logo->w || Ix<0)
	{
		IxOff = - IxOff;
	}

	src2.w = SDL_Logo->w;
	src2.h = SDL_Logo->h;

	SDL_BlitSurface(SDL_Logo, NULL, S, &src2);				// Blit and Update
	SDL_UpdateRects(S, 1, &src2);

	SDL_FillRect(S, &src3, SDL_MapRGBA(S->format,0,0,0,0));
																// Guess what?

	src3.x = (Sint16)((SCREEN_W+SD_Logo->w)/2+(sin(Lx)*170)-SCREEN_W/6);
	src3.y = (Sint16)((SCREEN_H+SD_Logo->h)/2+(cos(Ly)*170)-SCREEN_H/6);

	src3.w = SD_Logo->w;
	src3.h = SD_Logo->h;

	SDL_BlitSurface(SD_Logo, NULL, S, &src3);
	SDL_UpdateRects(S, 1, &src3);
*/
	return;
}


/////////////////////////////////////////////////////////////////////////// HeightMAP code

CMesh :: CMesh()
{
	// Set Pointers To NULL
	m_pTextureImage = NULL;
	m_pVertices = NULL;
	m_pTexCoords = NULL;
	m_nVertexCount = 0;
	m_nVBOVertices = m_nVBOTexCoords = m_nTextureId = 0;
}

CMesh :: ~CMesh()
{
	// Delete VBOs
	if( g_fVBOSupported )
	{
		unsigned int nBuffers[2] = { m_nVBOVertices, m_nVBOTexCoords };
		glDeleteBuffersARB( 2, nBuffers );						// Free The Memory
	}
	// Delete Data
	if( m_pVertices )											// Deallocate Vertex Data
		delete [] m_pVertices;
	m_pVertices = NULL;
	if( m_pTexCoords )											// Deallocate Texture Coord Data
		delete [] m_pTexCoords;
	m_pTexCoords = NULL;
	if(m_nVBOTexCoords)									// Deallocate Vertex Buffer
    	glDeleteBuffersARB( 1, &m_nVBOTexCoords);
   	if(m_nVBOVertices)
   	    glDeleteBuffersARB( 1, &m_nVBOVertices);
}

bool CMesh :: LoadHeightmap( char* szPath, float flHeightScale, float flResolution )
{
    SDL_Surface *surface;				//Surface For image pixelformat conversion
    Uint32 rmask, gmask, bmask, amask;			//Masks for conversion

#if SDL_BYTEORDER == SDL_BIG_ENDIAN		//Check Endianess and set rgba masks accordingly
	if(DEBUG_MODE) printf("RGBA mask = SDL_BIG_ENDIAN\n");
    rmask = 0xff000000;
    gmask = 0x00ff0000;
    bmask = 0x0000ff00;
    amask = 0x00000000;
#else
	if(DEBUG_MODE) printf("RGBA mask != SDL_BIG_ENDIAN\n");
	rmask = 0x000000ff;
    gmask = 0x0000ff00;
    bmask = 0x00ff0000;
    amask = 0x00000000;
#endif


	// Load Texture Data
	m_pTextureImage = IMG_Load( "data/heightmap00000001.bmp" );				// Utilize SDL's Load Routine
    surface = SDL_CreateRGBSurface(SDL_SWSURFACE, m_pTextureImage->w, m_pTextureImage->h, 24,
                                  rmask, gmask, bmask, amask);		// Create a 24bit RGB surface with the same dimensions as the heightmap image
    m_pTextureImage = SDL_ConvertSurface(m_pTextureImage, surface->format , SDL_SWSURFACE ); 	// Convert the heightmap image to 24bit RGB


// Generate Vertex Field
	m_nVertexCount = (int) ( m_pTextureImage->w * m_pTextureImage->h * 6 / ( flResolution * flResolution ) );
	m_pVertices = new CVec[m_nVertexCount];						// Allocate Vertex Data
	m_pTexCoords = new CTexCoord[m_nVertexCount];				// Allocate Tex Coord Data
	int nX, nZ, nTri, nIndex=0;									// Create Variables
	float flX, flZ;
	for( nZ = 0; nZ < m_pTextureImage->h; nZ += (int) flResolution )
	{
		for( nX = 0; nX < m_pTextureImage->w; nX += (int) flResolution )
		{
			for( nTri = 0; nTri < 6; nTri++ )
			{
				// Using This Quick Hack, Figure The X,Z Position Of The Point
				flX = (float) nX + ( ( nTri == 1 || nTri == 2 || nTri == 5 ) ? flResolution : 0.0f );
				flZ = (float) nZ + ( ( nTri == 2 || nTri == 4 || nTri == 5 ) ? flResolution : 0.0f );

				// Set The Data, Using PtHeight To Obtain The Y Value
				m_pVertices[nIndex].x = flX - ( m_pTextureImage->w / 2 );
				m_pVertices[nIndex].y = PtHeight( (int) flX, (int) flZ ) *  flHeightScale;
				m_pVertices[nIndex].z = flZ - ( m_pTextureImage->h / 2 );

				// Stretch The Texture Across The Entire Mesh
				m_pTexCoords[nIndex].u = flX / m_pTextureImage->w;
				m_pTexCoords[nIndex].v = flZ / m_pTextureImage->h;

				// Increment Our Index
				nIndex++;
			}
		}
	}

	// Load The Texture Into OpenGL
	glGenTextures( 1, &m_nTextureId );							// Get An Open ID
	glBindTexture( GL_TEXTURE_2D, m_nTextureId );				// Bind The Texture
	if(DEBUG_MODE) printf("Binded heightmap texture %s with ID %d\n",szPath, m_nTextureId);

	glTexImage2D( GL_TEXTURE_2D, 0, 3, m_pTextureImage->w, m_pTextureImage->h, 0, GL_RGB, GL_UNSIGNED_BYTE, m_pTextureImage->pixels );

	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
//	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
//	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);

	// Free The Texture Data
/*	if( m_pTextureImage ){
		SDL_FreeSurface( m_pTextureImage );
	}
*/
	if( surface ){
		SDL_FreeSurface( surface );
	}
	return true;
}

float CMesh :: PtHeight( int nX, int nY ){
   SDL_Color color;			// Used to store R,G,B components of pixel
   Uint32 col=0;				// Temporary pixel value storage

  char* offset = ( char* ) m_pTextureImage->pixels ;		// Pointer to the first pixel of image
  offset += ( m_pTextureImage->pitch * nY ) ;					// Select Row
  offset += ( m_pTextureImage->format->BytesPerPixel * nX ) ;		// Select column
  memcpy ( &col , offset , m_pTextureImage->format->BytesPerPixel ) ;		// Copy pixel value into col
  SDL_GetRGB ( col , m_pTextureImage->format , &color.r , &color.g , &color.b ) ;			// Get R,G,B components of value
  return ( 0.299f * color.r + 0.587f * color.g + 0.114f * color.b );   // Calculate The Height Using The Luminance Algorithm
}

void CMesh :: BuildVBOs(){
	// Generate And Bind The Vertex Buffer
	glGenBuffersARB( 1, &m_nVBOVertices );							// Get A Valid Name
	glBindBufferARB( GL_ARRAY_BUFFER_ARB, m_nVBOVertices );			// Bind The Buffer
	// Load The Data
	glBufferDataARB( GL_ARRAY_BUFFER_ARB, m_nVertexCount*3*sizeof(float), m_pVertices, GL_STATIC_DRAW_ARB );
	// Generate And Bind The Texture Coordinate Buffer
	glGenBuffersARB( 1, &m_nVBOTexCoords );							// Get A Valid Name
	glBindBufferARB( GL_ARRAY_BUFFER_ARB, m_nVBOTexCoords );		// Bind The Buffer
	// Load The Data
	glBufferDataARB( GL_ARRAY_BUFFER_ARB, m_nVertexCount*2*sizeof(float), m_pTexCoords, GL_STATIC_DRAW_ARB );
	// Our Copy Of The Data Is No Longer Necessary, It Is Safe In The Graphics Card
	delete [] m_pVertices; m_pVertices = NULL;
	delete [] m_pTexCoords; m_pTexCoords = NULL;
}









/*******************************************************************************
 * User avatar methods
 ******************************************************************************/
avatar :: avatar(){
	//init
}
avatar :: ~avatar(){

}
//to do: update & special effects animation around the avatar






/*******************************************************************************
 * metaobject methods
 * 		abstraction layer to enable complex objects
 ******************************************************************************/
metaobject :: metaobject(){
	this->type = 0;
}
metaobject :: ~metaobject(){

}
bool metaobject :: drawobject (){
	//if(DEBUG_MODE) printf("draw object type %d\n", this->type);
	switch( this->type ){
		case 1:	DrawSphere(this->pos, this->R, this->size, this->colorR, this->colorG, this->colorB, this->alpha);
		//case 1:	DrawSphere(&this->pos, &this->R, dGeomSphereGetRadius (this->geom), this->colorR, this->colorG, this->colorB, this->alpha);
				break;
		case 2: DrawTexturedCube(this->pos, this->R, this->size, this->texture, this->colorR, this->colorG, this->colorB, this->alpha);
				break;
		case 3: DrawCube(this->pos, this->R, this->size, this->texture, this->colorR, this->colorG, this->colorB, this->alpha);
				break;
/*		case 4: DrawBranch(this->pos, this->R, this->size, this->texture, this->colorR, this->colorG, this->colorB, this->alpha);
				break;*/
		default:DrawSphere(this->pos, this->R, this->size, this->colorR, this->colorG, this->colorB, this->alpha);
				break;
	}
	return true;
}






// ODE Collision CallBack : à passer à valgrind / gdb
static void nearCallback (void *data, dGeomID o1, dGeomID o2)
{
/*	int numc;
    dBodyID b1 = dGeomGetBody(o1);
    dBodyID b2 = dGeomGetBody(o2);
    if (numc = dCollide (o1,o2,1,&metaworld1->collision_callback_contact.geom,sizeof(dContact))) {
        dJointID c = dJointCreateContact (metaworld1->world,metaworld1->contactgroup,&metaworld1->collision_callback_contact);
        dJointAttach (c,b1,b2);
    }
*/

	int numc;
	dJointID c;
    //dContact contact[3]; //peut varier entre 1 et ce qu'on veut //moved in world class
    dBodyID b1 = dGeomGetBody(o1);
    dBodyID b2 = dGeomGetBody(o2);

	//if(DEBUG_MODE) printf("collision callback: detecting contacts\n");
	numc = dCollide (o1, o2, 1, &metaworld1->collision_callback_contact[0].geom, sizeof(dContact));
	if(numc>1){
		if(DEBUG_MODE) printf("collision callback: more than 1 contacts = %d", numc);
		for(int kount=0; kount < numc && kount < metaworld1->max_contacts; kount++){
			c = dJointCreateContact (metaworld1->world, metaworld1->contactgroup, &metaworld1->collision_callback_contact[kount]);
			dJointAttach (c,b1,b2);
		}
	}else{
		if(numc == 1){
			if(DEBUG_MODE) printf("collision callback: %d contact detected\n", numc);
			c = dJointCreateContact (metaworld1->world, metaworld1->contactgroup, &metaworld1->collision_callback_contact[0]);
			dJointAttach (c,b1,b2);
		//	if(DEBUG_MODE) printf("collision callback: joint attached\n");
		}
	}
	//if(DEBUG_MODE) printf("collision callback: contacts done\n");
}


/*******************************************************************************
		I8,        8        ,8I                      88          88
		`8b       d8b       d8'                      88          88
		 "8,     ,8"8,     ,8"                       88          88
		  Y8     8P Y8     8P  ,adPPYba,  8b,dPPYba, 88  ,adPPYb,88
		  `8b   d8' `8b   d8' a8"     "8a 88P'   "Y8 88 a8"    `Y88
		   `8a a8'   `8a a8'  8b       d8 88         88 8b       88
			`8a8'     `8a8'   "8a,   ,a8" 88         88 "8a,   ,d88
			 `8'       `8'     `"YbbdP"'  88         88  `"8bbdP"Y8
		acts as a bridge between ODE and the rendering engine (openGL)
 ******************************************************************************/
metaworld :: metaworld(){
	int k_joints=0, k_contacts=0;

	this->active_objects_count = 0;
	this->bullets_count = 0;
	this->world_step = 0.005f;
	this->do_quickstep = true;
	this->quickstep_iterations = 20;
    this->world = dWorldCreate ();
    this->space = dHashSpaceCreate (0);
    this->contactgroup = dJointGroupCreate (0);
	dWorldSetGravity (this->world, 0, WORD_GRAVITY, 0);	//terre -9.8
    dWorldSetCFM (this->world, 1e-5);	//1e-5
	dWorldSetERP(this->world, 0.1f);
	dWorldSetContactMaxCorrectingVel(this->world, 0.1f);
	dWorldSetContactSurfaceLayer(this->world, 0.1f);
	dWorldSetAutoDisableFlag(this->world, 1);
	dWorldSetQuickStepNumIterations(this->world, this->quickstep_iterations); //20 par defaut

	////////////////////////////// collision callback setup goes here
    //dContact collision_callback_contact;
    //contact.surface.mode = dContactBounce | dContactSoftCFM;
	//setup
	this->max_contacts = 3; //doit correspondre au tableau de collision_callback_contact
	for(k_joints=0; k_joints < this->max_contacts; k_joints++){
		this->collision_callback_contact[k_joints].surface.mode = dContactBounce | dContactSlip1 | dContactSoftERP ;//| dContactSoftCFM;
		//contact.surface.mode = dContactBounce;

		this->collision_callback_contact[k_joints].surface.mu = 0.5; //dInfinity; //glissement infini
		this->collision_callback_contact[k_joints].surface.bounce = 0; //1e-20;
		this->collision_callback_contact[k_joints].surface.bounce_vel = 1000.0;
		// constraint force mixing parameter
		this->collision_callback_contact[k_joints].surface.soft_cfm = 1e-10; //0.00001; //1e-10;
		this->collision_callback_contact[k_joints].surface.soft_erp = 0.01; // 0 = pas de correction des joints
	}

	if(DEBUG_MODE) printf("New Virtual World Initialized\n");
	if(DEBUG_MODE) printf("ODE Configuration : %s\n",dGetConfiguration());
}


void metaworld :: reset() {
	dJointGroupEmpty(this->contactgroup);
	for(int ktest=0; ktest < this->active_objects_count; ktest++){
		dGeomDestroy(this->objects[ktest]->geom);
		dBodyDestroy(this->objects[ktest]->body);
	}
	for(int ktest=0; ktest < this->bullets_count; ktest++){
		dGeomDestroy(this->bullets[ktest]->geom);
		dBodyDestroy(this->bullets[ktest]->body);
	}
	this->active_objects_count = 0;
	this->bullets_count = 0;
}


metaworld :: ~metaworld(){
	//clear all objects
}


bool metaworld::update()
{
    //if(DEBUG_MODE) printf("metaworld::update\n");

	int k=0;
    ////////////////////////////////////////////////////// ODE
    //if(DEBUG_MODE) printf("metaworld::update : calling dSpaceCollide \n");
	dSpaceCollide (this->space, 0, &nearCallback);

	if(this->do_quickstep){
		//if(DEBUG_MODE) printf("metaworld::update : calling dWorldQuickStep with %f step and %d iterations\n", this->world_step, dWorldGetQuickStepNumIterations(this->world) );
		dWorldQuickStep (this->world, this->world_step);
	}else{
		//if(DEBUG_MODE) printf("metaworld::update : world step\n");
		dWorldStep(this->world, this->world_step);
	}

    //if(DEBUG_MODE) printf("metaworld::update : calling dJointGroupEmpty\n");
	dJointGroupEmpty (this->contactgroup);

	//if(DEBUG_MODE) printf("metaworld::update : this->active_objects_count = %d\n",this->active_objects_count);
    for(k=0; k < this->active_objects_count; k++){
		this->objects[k]->pos = dGeomGetPosition ( this->objects[k]->geom );	//update des infos de chaque objet pour affichage en 3D // metabaron
		this->objects[k]->R = 	dGeomGetRotation ( this->objects[k]->geom );
	}
	//if(DEBUG_MODE) printf("metaworld::update : active objects ok\n");
	k=0;
	//if(DEBUG_MODE) printf("metaworld::update : this->bullets_count = %d\n",this->bullets_count);
	for(k=0; k < this->bullets_count; k++){
		this->bullets[k]->pos = dGeomGetPosition ( this->bullets[k]->geom );	//update des infos de chaque objet pour affichage en 3D // metabaron
    	this->bullets[k]->R = 	dGeomGetRotation ( this->bullets[k]->geom );
	}
	//if(DEBUG_MODE) printf("metaworld::update : done\n");

    return true;
}
/******************************************************************************/







bool ThrowNewBullet( float size, float mass, float force_multipl ){
	float xforce=0, yforce=0, zforce=0;
	CVector3 cam_pos, cam_view, cam_upvector, vAxis;
	int idx=0;

	cam_pos = g_Camera.Position();					//direction de la force appliquée
	cam_view = g_Camera.View();
	cam_upvector = g_Camera.UpVector();
	vAxis = cam_view - cam_pos;
	vAxis = Normalize(vAxis);

	xforce = (vAxis.x) * force_multipl ;
	yforce = (vAxis.y) * force_multipl ;
/*	if(yforce<0){
		yforce = 0;
	}*/
	zforce = (vAxis.z) * force_multipl ;

	idx = metaworld1->bullets_count;				//index du nouvel objet
	metaworld1->bullets[idx] = new metaobject();
	metaworld1->bullets[idx]->type = 1;
	metaworld1->bullets[idx]->size = size;
	metaworld1->bullets[idx]->mass = mass;
	//metaworld1->bullets[idx]->texture = texture[1];
	metaworld1->bullets[idx]->colorR = 0.0f;
    metaworld1->bullets[idx]->colorG = 0.0f;
	metaworld1->bullets[idx]->colorB = 255.0f;
	metaworld1->bullets[idx]->alpha = 1.0f;

	metaworld1->bullets[idx]->x = cam_pos.x;	//mouse pointer
	metaworld1->bullets[idx]->y = cam_pos.y;
	metaworld1->bullets[idx]->z = cam_pos.z;

	metaworld1->bullets[idx]->body = dBodyCreate ( metaworld1->world );
	metaworld1->bullets[idx]->geom = dCreateSphere ( metaworld1->space, metaworld1->bullets[idx]->size ); //radius

	dMassSetBox (	&metaworld1->bullets[idx]->m, metaworld1->bullets[idx]->mass,
					metaworld1->bullets[idx]->size,
					metaworld1->bullets[idx]->size,
					metaworld1->bullets[idx]->size);

	dMassAdjust (	&metaworld1->bullets[idx]->m,
					metaworld1->bullets[idx]->mass);

	dBodySetMass (metaworld1->bullets[idx]->body, &metaworld1->bullets[idx]->m);
	dGeomSetBody (metaworld1->bullets[idx]->geom,metaworld1->bullets[idx]->body);
	dBodySetPosition (metaworld1->bullets[idx]->body,
			metaworld1->bullets[idx]->x, 	//x
			metaworld1->bullets[idx]->y, 	//y
			metaworld1->bullets[idx]->z);	//z

	dBodyAddForce ( metaworld1->bullets[idx]->body,
                      xforce,
                      yforce,
                      zforce);

	metaworld1->bullets[idx]->pos = dGeomGetPosition ( metaworld1->bullets[idx]->geom );	//update des infos de chaque objet pour affichage en 3D // metabaron
	metaworld1->bullets[idx]->R = dGeomGetRotation ( metaworld1->bullets[idx]->geom );

	metaworld1->bullets_count++;
	if(DEBUG_MODE) printf( "bullet fired : count = %d\n", metaworld1->bullets_count);
	return true;
}
/*******************************************************************************
 *
	//grande tour
	//float brick_angle = 0, tower_diameter = 30.0f, brick_size=4.0, brick_mass=1.0;
	//int bricks_per_layer = 20, layer_count=1;

	//moyenne tour
	//float brick_angle = 0, tower_diameter = 10.0f, brick_size=0.5, brick_mass=1.0;
	//int bricks_per_layer = 25, layer_count=1;

	//petite tour
	//float brick_angle = 0, tower_diameter = 2.0f, brick_size=0.5, brick_mass=1.0;
	//int bricks_per_layer = 10, layer_count=1;

	//tube qui tombe
	//float brick_angle = 0, tower_diameter = 0.5f, brick_size=0.1, brick_mass=1.0;
	//int bricks_per_layer = 6, layer_count=1;
 *
 ******************************************************************************/
bool BuildTower(int bricks, float brick_angle, float tower_diameter, float brick_size, float brick_mass, int bricks_per_layer){
	dJointID joint;

	int layer_count=1;
	float xstart=0, ystart=0, zstart=0, xoffset=0, yoffset=0, zoffset=0;
	float xforce, yforce, zforce;

	CVector3 cam_pos, cam_view, cam_upvector;
	cam_pos = g_Camera.Position();
	cam_view = g_Camera.View();
	cam_upvector = g_Camera.UpVector();

	CVector3 vAxis = cam_view-cam_pos;
	vAxis = Normalize(vAxis);

	xforce = cam_pos.x + (vAxis.x) * 1;
	yforce = cam_pos.y + (vAxis.y) * 1;
	if(yforce<0){
		yforce = 0;
	}
	zforce = cam_pos.z + (vAxis.z) * 1;

	if(DEBUG_MODE) printf("---------- Build Tower called\n");

	dMatrix3 brick_rotation;
	dRSetIdentity( brick_rotation );

	xstart = xforce;
	ystart = yforce;
	zstart = zforce;
	xoffset=0;
	yoffset=0;
	zoffset=0;

	int array_offset;
	array_offset = metaworld1->active_objects_count;
	for(int ktest=0; ktest < bricks; ktest++){
		metaworld1->objects[array_offset+ktest] = new metaobject();
    	metaworld1->objects[array_offset+ktest]->type = 2;
    	metaworld1->objects[array_offset+ktest]->size = brick_size;
    	metaworld1->objects[array_offset+ktest]->mass = brick_mass;
    	metaworld1->objects[array_offset+ktest]->texture = NULL; //texture[1]; //NULL pour aucune texture
    	metaworld1->objects[array_offset+ktest]->colorR = 255.0f;
    	metaworld1->objects[array_offset+ktest]->colorG = 255.0f;
    	metaworld1->objects[array_offset+ktest]->colorB = 255.0f;
    	metaworld1->objects[array_offset+ktest]->alpha = 0.5f;

    	if((ktest%bricks_per_layer)==0){
			layer_count++;
			brick_angle = ( ((2*PI/bricks_per_layer)/2) * layer_count );	//start angle
    		yoffset+=metaworld1->objects[array_offset+ktest]->size-0.0f;
    	}else{
			brick_angle += (2*PI/bricks_per_layer);
    	}
		xoffset =  cos(brick_angle)*(tower_diameter/2);
		zoffset =  sin(brick_angle)*(tower_diameter/2);

    	metaworld1->objects[array_offset+ktest]->x = xstart+xoffset;
    	metaworld1->objects[array_offset+ktest]->y = ystart+yoffset;
    	metaworld1->objects[array_offset+ktest]->z = zstart+zoffset;

    	//object orientation
    	/*metaworld1->objects[array_offset+ktest]->x_look_vector = xstart;
    	metaworld1->objects[array_offset+ktest]->y_look_vector = ystart;
    	metaworld1->objects[array_offset+ktest]->z_look_vector = zstart;
*/
		dRFromAxisAndAngle( brick_rotation , 0, 1, 0, -brick_angle );

    	metaworld1->objects[array_offset+ktest]->body = dBodyCreate (metaworld1->world);
    	metaworld1->objects[array_offset+ktest]->geom = dCreateBox ( metaworld1->space,
    			metaworld1->objects[array_offset+ktest]->size,	//lx
    			metaworld1->objects[array_offset+ktest]->size,	//ly
    			metaworld1->objects[array_offset+ktest]->size);	//lz
    	dMassSetBox (&metaworld1->objects[array_offset+ktest]->m, metaworld1->objects[array_offset+ktest]->mass,
    			metaworld1->objects[array_offset+ktest]->size,
    			metaworld1->objects[array_offset+ktest]->size,
    			metaworld1->objects[array_offset+ktest]->size);

        dBodySetMass (metaworld1->objects[array_offset+ktest]->body,&metaworld1->objects[array_offset+ktest]->m);
        dGeomSetBody (metaworld1->objects[array_offset+ktest]->geom,metaworld1->objects[array_offset+ktest]->body);
		dGeomSetRotation(metaworld1->objects[array_offset+ktest]->geom, brick_rotation);
        dBodySetPosition (metaworld1->objects[array_offset+ktest]->body,
        		metaworld1->objects[array_offset+ktest]->x, 	//x
        		metaworld1->objects[array_offset+ktest]->y, 	//y
        		metaworld1->objects[array_offset+ktest]->z);	//z

		//test de joint entre briques
		if(ktest>0){
			  //attacher la brique avec la précédente
			 joint = dJointCreateFixed (metaworld1->world,0);
			 dJointAttach (joint,metaworld1->objects[array_offset+ktest]->body,metaworld1->objects[array_offset+ktest-1]->body);
			 dJointSetFixed (joint);
		}

		if(layer_count>2){
			 //attacher avec celle d'en dessous
			 joint = dJointCreateFixed (metaworld1->world,0);
			 dJointAttach (joint,metaworld1->objects[array_offset+ktest]->body,metaworld1->objects[array_offset+ktest-bricks_per_layer]->body);
			 dJointSetFixed (joint);
		}

		metaworld1->objects[array_offset+ktest]->pos = dGeomGetPosition ( metaworld1->objects[array_offset+ktest]->geom );	//update des infos de chaque objet pour affichage en 3D // metabaron
		metaworld1->objects[array_offset+ktest]->R = dGeomGetRotation ( metaworld1->objects[array_offset+ktest]->geom );

		metaworld1->active_objects_count++;
    }
	if(DEBUG_MODE) printf( "build tower ok: active objects %d\n", metaworld1->active_objects_count);
	return true;
}


bool AddBrick( float dynamic_size ){
	float xforce, yforce, zforce;

	CVector3 cam_pos, cam_view, cam_upvector;
	cam_pos = g_Camera.Position();
	cam_view = g_Camera.View();
	cam_upvector = g_Camera.UpVector();

	if(DEBUG_MODE) printf("---------- AddBrick called\n");

	CVector3 vAxis = cam_view-cam_pos;
	vAxis = Normalize(vAxis);

	xforce = (vAxis.x) * 0.5;
	yforce = (vAxis.y) * 0.5;
	if(yforce<0){
		yforce = 0;
	}
	zforce = (vAxis.z) * 0.5;

	//dMatrix3 brick_rotation;
	//dRSetIdentity( brick_rotation );

	if(DEBUG_MODE) printf("active objects : %d\n", metaworld1->active_objects_count);

	metaworld1->objects[metaworld1->active_objects_count] = new metaobject();
	metaworld1->objects[metaworld1->active_objects_count]->type = 3;
	metaworld1->objects[metaworld1->active_objects_count]->size = dynamic_size;
	metaworld1->objects[metaworld1->active_objects_count]->mass = 1.0f;
	metaworld1->objects[metaworld1->active_objects_count]->texture = texture[1];
	metaworld1->objects[metaworld1->active_objects_count]->colorR = 255.0f;
	metaworld1->objects[metaworld1->active_objects_count]->colorG = 255.0f;
	metaworld1->objects[metaworld1->active_objects_count]->colorB = 255.0f;
	metaworld1->objects[metaworld1->active_objects_count]->alpha = 0.7f;

	metaworld1->objects[metaworld1->active_objects_count]->x = cam_pos.x + xforce;
	metaworld1->objects[metaworld1->active_objects_count]->y = cam_pos.y + yforce;
	metaworld1->objects[metaworld1->active_objects_count]->z = cam_pos.z + zforce;

	/*metaworld1->objects[metaworld1->active_objects_count+ktest]->x_look_vector = xstart;
	metaworld1->objects[metaworld1->active_objects_count+ktest]->y_look_vector = ystart;
	metaworld1->objects[metaworld1->active_objects_count+ktest]->z_look_vector = zstart;
*/
	//dRFromAxisAndAngle( brick_rotation , 0, 1, 0, 0); //dernier arg = angle

	metaworld1->objects[metaworld1->active_objects_count]->body = dBodyCreate (metaworld1->world);
	metaworld1->objects[metaworld1->active_objects_count]->geom = dCreateBox ( metaworld1->space,
			metaworld1->objects[metaworld1->active_objects_count]->size,	//lx
			metaworld1->objects[metaworld1->active_objects_count]->size,	//ly
			metaworld1->objects[metaworld1->active_objects_count]->size);	//lz
	dMassSetBox (&metaworld1->objects[metaworld1->active_objects_count]->m, metaworld1->objects[metaworld1->active_objects_count]->mass,
			metaworld1->objects[metaworld1->active_objects_count]->size,
			metaworld1->objects[metaworld1->active_objects_count]->size,
			metaworld1->objects[metaworld1->active_objects_count]->size);

	dBodySetMass (metaworld1->objects[metaworld1->active_objects_count]->body,&metaworld1->objects[metaworld1->active_objects_count]->m);
	dGeomSetBody (metaworld1->objects[metaworld1->active_objects_count]->geom,metaworld1->objects[metaworld1->active_objects_count]->body);

//	dGeomSetRotation(metaworld1->objects[metaworld1->active_objects_count]->geom, brick_rotation);
	dBodySetPosition (metaworld1->objects[metaworld1->active_objects_count]->body,
			metaworld1->objects[metaworld1->active_objects_count]->x, 	//x
			metaworld1->objects[metaworld1->active_objects_count]->y, 	//y
			metaworld1->objects[metaworld1->active_objects_count]->z);	//z

	metaworld1->objects[metaworld1->active_objects_count]->pos = dGeomGetPosition ( metaworld1->objects[metaworld1->active_objects_count]->geom );	//update des infos de chaque objet pour affichage en 3D // metabaron
	metaworld1->objects[metaworld1->active_objects_count]->R = dGeomGetRotation ( metaworld1->objects[metaworld1->active_objects_count]->geom );

	metaworld1->active_objects_count++;
	if(DEBUG_MODE) printf("brick added\nactive objects=%d\n",metaworld1->active_objects_count);
    return true;
}

bool GrowTree(	int iterations, int branch_number, int master_branch_index, float branch_size, float branch_mass,
				float x_start, float y_start, float z_start, float x_angle, float y_angle, float z_angle)
{
	dJointID master_branch_joint;
	float 	xoffset=0,
			yoffset=0,
			zoffset=0;
	float 	xforce,
			yforce,
			zforce;
	int 	branches_count;

	CVector3 	cam_pos,
				cam_view,
				cam_upvector;

	cam_pos 	= g_Camera.Position();
	cam_view 	= g_Camera.View();
	cam_upvector = g_Camera.UpVector();

	CVector3 vAxis  = cam_view-cam_pos;
	vAxis 			= Normalize(vAxis);

	xforce = cam_pos.x + (vAxis.x) * 1;
	yforce = cam_pos.y + (vAxis.y) * 1;

	if(yforce<0){
		yforce = 0;
	}
	zforce = cam_pos.z + (vAxis.z) * 1;

	if(DEBUG_MODE) printf("---------- Grow Tree called\n");

	dMatrix3 brick_rotation;
	dRSetIdentity( brick_rotation );

	metaworld1->objects[metaworld1->active_objects_count] = new metaobject();
	metaworld1->objects[metaworld1->active_objects_count]->type = 4;
	metaworld1->objects[metaworld1->active_objects_count]->size = branch_size;
	metaworld1->objects[metaworld1->active_objects_count]->mass = branch_mass;
	metaworld1->objects[metaworld1->active_objects_count]->texture = texture[1];
	metaworld1->objects[metaworld1->active_objects_count]->colorR = 10.0f;
	metaworld1->objects[metaworld1->active_objects_count]->colorG = 10.0f;
	metaworld1->objects[metaworld1->active_objects_count]->colorB = 255.0f;
	metaworld1->objects[metaworld1->active_objects_count]->alpha = 1.0f;
	metaworld1->objects[metaworld1->active_objects_count]->x = x_start;
	metaworld1->objects[metaworld1->active_objects_count]->y = y_start;
	metaworld1->objects[metaworld1->active_objects_count]->z = z_start;

	/*metaworld1->objects[metaworld1->active_objects_count]->x_look_vector = xstart;
	metaworld1->objects[metaworld1->active_objects_count]->y_look_vector = ystart;
	metaworld1->objects[metaworld1->active_objects_count]->z_look_vector = zstart;
*/
	//dRFromAxisAndAngle( brick_rotation , 0, 1, 0, -brick_angle );

	metaworld1->objects[metaworld1->active_objects_count]->body = dBodyCreate (metaworld1->world);

//à modifier => dCreateBox avec un paralépipède en longueur (base carrée)
	metaworld1->objects[metaworld1->active_objects_count]->geom = dCreateBox ( metaworld1->space,
			metaworld1->objects[metaworld1->active_objects_count]->size,	//lx
			metaworld1->objects[metaworld1->active_objects_count]->size,	//ly
			metaworld1->objects[metaworld1->active_objects_count]->size);	//lz
	dMassSetBox (&metaworld1->objects[metaworld1->active_objects_count]->m, metaworld1->objects[metaworld1->active_objects_count]->mass,
			metaworld1->objects[metaworld1->active_objects_count]->size,
			metaworld1->objects[metaworld1->active_objects_count]->size,
			metaworld1->objects[metaworld1->active_objects_count]->size);

	dBodySetMass (metaworld1->objects[metaworld1->active_objects_count]->body,&metaworld1->objects[metaworld1->active_objects_count]->m);
	dGeomSetBody (metaworld1->objects[metaworld1->active_objects_count]->geom,metaworld1->objects[metaworld1->active_objects_count]->body);
	dGeomSetRotation(metaworld1->objects[metaworld1->active_objects_count]->geom, brick_rotation);
	dBodySetPosition (metaworld1->objects[metaworld1->active_objects_count]->body,
			metaworld1->objects[metaworld1->active_objects_count]->x, 	//x
			metaworld1->objects[metaworld1->active_objects_count]->y, 	//y
			metaworld1->objects[metaworld1->active_objects_count]->z);	//z

	//attacher la branche avec la principale (pas la précédente)
	master_branch_joint = dJointCreateFixed (metaworld1->world,0);
	dJointAttach (master_branch_joint, metaworld1->objects[ metaworld1->active_objects_count ]->body, metaworld1->objects[ master_branch_index ]->body);
	dJointSetFixed (master_branch_joint);

	metaworld1->objects[metaworld1->active_objects_count]->pos = dGeomGetPosition ( metaworld1->objects[metaworld1->active_objects_count]->geom );	//update des infos de chaque objet pour affichage en 3D // metabaron
	metaworld1->objects[metaworld1->active_objects_count]->R = dGeomGetRotation ( metaworld1->objects[metaworld1->active_objects_count]->geom );

	metaworld1->active_objects_count++;

	if(DEBUG_MODE) printf( "grow tree ok: active objects %d\n", metaworld1->active_objects_count);
	if(iterations>0){
		for(branches_count=1; branches_count < branch_number; branches_count++){
			// zint iterations, int branch_number, int master_branch_index, float branch_size, float branch_mass,
			// float x_start, float y_start, float z_start, float x_angle, float y_angle, float z_angle
//calculer x_start ...
			GrowTree(	iterations-1, branch_number, metaworld1->active_objects_count-1, branch_size-0.1 , branch_mass-0.1,
						x_start, y_start, z_start, x_angle, y_angle, z_angle);
		}
	}
	return true;
}

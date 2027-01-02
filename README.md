![Playground](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/last_heightmap_playground.png)

/*******************************************************************************
 * Name		: ever_evolving_sandbox
 * Author	: Louis David Ferreira de Campos Venancio
 * E-mail	: meta_4@3dlibre.com
 * Date		: 2026.12.26 = release on github (long time effort)
 * -----------------------------------------------------------------------------

 Screenshots   :
 ![Eclipse CDT Setup](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/eclipse_cdt_IDE.png)

 ![Eclipse CDT Project Setup: Linker](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/eclipse_cdt_project_setup.linker.png)
 
 ![Start Screen](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/start_screen.png)

 ![Throwing Blue Balls](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/throwing_blue_balls.png)
 
 ![Climbing](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/climbing.png)
 
 ![Fullscreen](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/fullscreen_from_up_there.png)
  
 * Goal		     : "Almost there."
 *
 * Dynamic multi-heightmap landscape with realistic objects movements
 * rendered in 3D. Objects can be thrown on a map managed by
 * Open Dynamics Engine > http://ode.org
 * Also Next  :
 * 	- transitions between unlimited heightmaps, loaded from BMP files.
 * 	- using one heightmap at a time with morphing from previous one when loading
 * 	. up to you
 *
 *
 * Actual Functions :
 * - heightmap loaded from a BMP file and used as a terrain for ODE
 * - move with the keyboard and look around with the mouse+right clic
 * 		keys:
 *       up arrow    : move forward
 *       down arrow  : move backward
 *       left arrow  : strafe left
 *       right arrow : strafe right
 *       right Ctrl  : lower altitude
 *       right Shift : increase altitude
 * - left clic to throw a new ball using the camera direction
 * - a second image is used as a texture for the terrain (not working) (TO DO)
 * - test tower with textured bricks (linked together or not) : (bugged)
 *       t: small tower
 *       y: medium tower
 *       u: big tower
 * - test bricks with 'v' 'b' and 'n'
 * - press 'r' to reset the scene
 * - press 'g' to show the X+Y grid
 * 		    the X+Y grid is visible outside of the heightmap or under it
 * 		    use 'lower altitude' to go under the heightmap
 *
 ![Complex Objects](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/complex_objects.png)
 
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
 * Install : uncompress the data archives in a directory called "data"
 * Actual version : EES_1-02b_data.zip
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

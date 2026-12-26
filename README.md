/*******************************************************************************
 * Name        : ever_evolving_sandbox
 * Author      : Louis David Ferreira de Campos Venancio
 *				 sun.riders.portugal@gmail.com or dv@3dlibre.com
 *
 * Goal		   : (not there yet)
 *
 * Dynamic multi-heightmap landscape with realistic objects movements
 * rendered in 3D. Objects can be thrown on a map managed by
 * Open Dynamics Engine > http://ode.org
 * Also:
 * 	- transitions between unlimited heightmaps, loaded from BMP files.
 * 	- using one heightmap at a time with morphing from previous one when loading
 * 	. up to you
 *
 *
 * Actual Functions 4 now :
 * - move with the keyboard and look around with the mouse+right clic
 * 		keys:
 *       up arrow    : move forward
 *       down arrow  : move backward
 *       left arrow  : strafe left
 *       right arrow : strafe right
 *       right Ctrl  : lower altitude
 *       left Shift  : increase altitude
 *
 * - left clic to throw a new ball using the camera direction
 *
 * - heihtmap loaded from a BMP file and used as a terrain for ODE
 *
 * - a second image is used as a texture for the terrain (not working) (TO DO)
 *
 * - test tower with textured bricks (linked together or not) : (bugged)
 * 		t: small tower
 *		y: medium tower
 *		u: big tower
 *
 * - test bricks with 'v' 'b' and 'n'
 *
 * - press 'r' to reset the scene
 *
 * I'm really an ex-French IBMer. <3 !
 ******************************************************************************/

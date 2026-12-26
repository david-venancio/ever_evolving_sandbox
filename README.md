/*******************************************************************************
 * Name        : ever_evolving_sandbox (NOT "vibe coded" with AI)
 * Author      : Louis David Ferreira de Campos Venancio
 *				 sun.riders.portugal@gmail.com or dv@3dlibre.com
 
 ![Eclipse Setup](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/Screenshot_From_2026-12-26_21-41-26.png)
 
 ![#1 screenshot](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/Screenshot_From_2026-12-26_02-52-36.png)
 
 ![#2 screenshot](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/Screenshot_From_2026-12-26_02-53-48.png)
 
 ![#3 screenshot](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/Screenshot_From_2026-12-26_02-54-04.png)
 
 ![#4 screenshot](https://github.com/david-venancio/ever_evolving_sandbox/blob/main/Screenshot_From_2026-12-26_02-54-16.png)
 
 * Goal		   : (not there yet)
 *
 * Dynamic multi-heightmap landscape with realistic objects movements
 * rendered in 3D. Objects can be thrown on a map managed by
 * Open Dynamics Engine > http://ode.org
 * Also Next :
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
 * - press 'g' to show the X+Y grid
 *
 * I'm really an ex-French IBMer. <3 !
 ******************************************************************************/

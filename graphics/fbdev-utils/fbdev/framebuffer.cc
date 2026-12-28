/*
	framebuffer.cc
	--------------
*/

#include "fbdev/framebuffer.hh"

// Standard C
#include <stdlib.h>


#ifdef __ANDROID__
#define DEFAULT_FB_PATH  "/dev/graphics/fb0"
#else
#define DEFAULT_FB_PATH  "/dev/fb0"
#endif


namespace fbdev
{

const char* getenv_framebuffer()
{
	const char* framebuffer = getenv( "FRAMEBUFFER" );
	
	return framebuffer ? framebuffer : DEFAULT_FB_PATH;
}

}

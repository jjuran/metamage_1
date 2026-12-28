/*
	unblank.cc
	----------
*/

// Linux
#include <linux/fb.h>

// POSIX
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>

// Standard C
#include <stdio.h>

// fbdev-utils
#include "fbdev/framebuffer.hh"


static
void check_nok( const char* s, int nok )
{
	if ( nok )
	{
		perror( s );
		
		_exit( 1 );
	}
}

int main( int argc, char** argv )
{
	const char* framebuffer = fbdev::getenv_framebuffer();
	
	int fb0 = open( framebuffer, O_WRONLY );
	
	check_nok( framebuffer, fb0 < 0 );
	
	check_nok( "FB_BLANK_UNBLANK", ioctl( fb0, FBIOBLANK, FB_BLANK_UNBLANK ) );
	
	return 0;
}

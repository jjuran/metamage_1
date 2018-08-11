/*
	close_without_errno.cc
	----------------------
*/

#include "posix/close_without_errno.hh"

// POSIX
#include <unistd.h>

// Standard C
#include <errno.h>


namespace posix
{

int close_without_errno( int fd )
{
	int saved_errno = errno;
	
	close( fd );
	
	errno = saved_errno;
	
	return -1;
}

}

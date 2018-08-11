/*
	listen_unix.cc
	--------------
*/

#include "posix/listen_unix.hh"

// compat
#include "sockets/socket.h"

// posix-utils
#include "posix/bind_unix.hh"
#include "posix/close_without_errno.hh"


#pragma exceptions off


namespace posix
{

int listen_unix( const char* path, int backlog )
{
	int s = bind_unix( path );
	
	if ( s < 0 )
	{
		return s;
	}
	
	if ( backlog == 0 )
	{
		backlog = 5;
	}
	
	if ( listen( s, backlog ) != 0 )
	{
		return close_without_errno( s );
	}
	
	return s;
}

}

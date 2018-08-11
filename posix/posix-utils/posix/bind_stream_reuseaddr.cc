/*
	bind_stream_reuseaddr.cc
	------------------------
*/

#include "posix/bind_stream_reuseaddr.hh"

// posix-utils
#include "posix/close_without_errno.hh"


namespace posix
{

int bind_stream_reuseaddr( int pf, const sockaddr* addr, socklen_t size )
{
	int s = socket( pf, SOCK_STREAM, 0 );
	
	if ( s < 0 )
	{
		return s;
	}
	
	int on = 1;
	setsockopt( s, SOL_SOCKET, SO_REUSEADDR, &on, sizeof on );
	
	int nok = bind( s, addr, size );
	
	if ( nok )
	{
		return close_without_errno( s );
	}
	
	return s;
}

}

/*
	bind_stream_reuseaddr.hh
	------------------------
*/

#ifndef POSIX_BINDSTREAMREUSEADDR_HH
#define POSIX_BINDSTREAMREUSEADDR_HH

// compat
#include "sockets/socket.h"


namespace posix
{
	
	int bind_stream_reuseaddr( int pf, const sockaddr* addr, socklen_t size );
	
}

#endif

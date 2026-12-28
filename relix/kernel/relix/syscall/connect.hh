/*
	connect.hh
	----------
*/

#ifndef RELIX_SYSCALL_CONNECT_HH
#define RELIX_SYSCALL_CONNECT_HH

// compat
#include "sockets/socket.h"


namespace relix
{
	
	int connect( int fd, const struct sockaddr* serv_addr, socklen_t addrlen );
	
}

#endif

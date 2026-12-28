/*
	sockets/socket.h
	----------------
*/

#ifndef SOCKETS_SOCKET_H
#define SOCKETS_SOCKET_H

/*
	Include <sys/types.h> before <sys/socket.h>
	for compatibility with Mac OS X 10.3's SDK.
*/

#ifdef __APPLE__
#include <sys/types.h>
#endif

// POSIX
#include <sys/socket.h>

/*
	Define socklen_t if <sys/socket.h> didn't,
	for compatibility with Mac OS X 10.2's SDK.
*/

#ifdef __APPLE__
#ifndef _SOCKLEN_T
typedef int socklen_t;
#endif
#endif

#endif

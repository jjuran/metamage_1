/*
	rle1-info.cc
	------------
*/

// POSIX
#include <fcntl.h>
#include <unistd.h>

// Standard C
#include <errno.h>
#include <stdint.h>

// more-posix
#include "more/perror.hh"

// rle1
#include "rle1/rle1.hh"


#define PROGRAM  "rle1-info"


static rle1::header rle1_header;


static inline
void report_error( const char* path, int err )
{
	more::perror( PROGRAM, path, err );
}

static
char* inscribe_backwards( unsigned short x, char* p )
{
	enum
	{
		base = 10,
	};
	
	while ( x )
	{
		*--p = '0' + x % base;
		
		x /= base;
	}
	
	return p;
}

static
int open_rle1( const char* path )
{
	int fd = open( path, O_RDONLY );
	
	if ( fd < 0 )
	{
		report_error( path, errno );
	}
	else
	{
		ssize_t n_read = read( fd, &rle1_header, sizeof rle1_header );
		
		int errnum = errno;
		
		close( fd );
		
		if ( n_read < 0 )
		{
			report_error( path, errnum );
		}
		else if ( n_read != sizeof rle1_header )
		{
			report_error( path, ENOSPC );  // our convention for a short read
		}
		else
		{
			return 0;
		}
	}
	
	return -1;
}

static
void print_info()
{
	char buffer[ sizeof "12345x54321" ];
	
	char* q = buffer + sizeof buffer;
	char* p = buffer + sizeof buffer;
	
	*--p = '\n';
	
	uint16_t width  = rle1_header.width;
	uint16_t height = rle1_header.height;
	
	p = inscribe_backwards( height, p );
	
	*--p = 'x';
	
	p = inscribe_backwards( width, p );
	
	write( STDOUT_FILENO, p, q - p );
}

int main( int argc, char** argv )
{
	if ( *argv++ == NULL )
	{
		return 0;
	}
	
	int errors = 0;
	
	while ( const char* path = *argv++ )
	{
		int nok = open_rle1( path );
		
		errors |= nok;
		
		if ( ! nok )
		{
			print_info();
		}
	}
	
	return errors ? 1 : 0;
}

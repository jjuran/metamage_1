/*
	bits2rle1.cc
	------------
*/

// POSIX
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

// Standard C
#include <stdlib.h>
#include <string.h>

// more-libc
#include "more/string.h"

// more-posix
#include "more/perror.hh"

// transcodex
#include "transcode/1bpp_to_8bpp.hh"

// bits
#include "bits/bits.hh"

// rle1
#include "rle1/bytes.hh"
#include "rle1/rle1.hh"


#pragma exceptions off


#define PROGRAM  "bits2rle1"

#define MISSING_INPUT   "input file required"

#define STR_LEN( s )  "" s, (sizeof s - 1)


static inline
void report_error( const char* path, unsigned err )
{
	more::perror( PROGRAM, path, err );
}

static inline
void transcode_8x_1bpp_to_8bpp( const uint8_t* src, uint8_t* dst, int n )
{
	using transcode::_8x_1bpp_to_8bpp;
	using transcode::straight_1_to_8;
	
	_8x_1bpp_to_8bpp( src, dst, n, straight_1_to_8 );
}

static
rle1::header* rle1_from_bytes( const rle1::byte_t* bytes, size_t pixel_count )
{
	using rle1::codon_t;
	using rle1::compress_bytes;
	using rle1::compressed_bytes_size;
	
	size_t rle1_size = compressed_bytes_size( bytes, pixel_count );
	
	size_t full_size = sizeof (::rle1::header) + rle1_size;
	
	::rle1::header* rle1 = (::rle1::header*) malloc( full_size );
	
	if ( rle1 )
	{
		rle1->magic_num = ::rle1::signature;
		rle1->data_size = rle1_size;
		
		rle1->reserved = 0;
		
		codon_t* codons = (codon_t*) &rle1[ 1 ];
		
		compress_bytes( codons, bytes, pixel_count );
	}
	
	return rle1;
}

static
rle1::header* rle1_from_bits( const char* path )
{
	int fd = open( path, O_RDONLY );
	
	if ( fd < 0 )
	{
		report_error( path, errno );
		
		return NULL;
	}
	
	rle1::header* rle1 = NULL;
	
	struct stat st;
	
	int nok = fstat( fd, &st );
	
	size_t size = st.st_size;
	
	if ( nok  ||  (! S_ISREG( st.st_mode )  &&  (errno = ESPIPE)) )
	{
		report_error( path, errno );
	}
	else if ( void* buffer = malloc( size ) )
	{
		ssize_t n = read( fd, buffer, size );
		
		const bits::header& bits = *(const bits::header*) buffer;
		
		if ( n < 0 )
		{
			report_error( path, errno );
		}
		else if ( n != size )
		{
			report_error( path, ENOSPC );
		}
		else if ( ! valid( bits, size ) )
		{
			report_error( path, EINVAL );
		}
		else
		{
			using rle1::byte_t;
			
			const int stride = bits.stride;
			const int height = bits.height;
			const int width  = bits.width;
			
			size_t packed_size = stride * height;
			size_t pixel_count = packed_size * 8;
			
			if ( byte_t* bytes_buffer = (byte_t*) malloc( pixel_count ) )
			{
				const uint8_t* src = (const uint8_t*) (&bits + 1);
				
				transcode_8x_1bpp_to_8bpp( src, bytes_buffer, packed_size );
				
				free( buffer );
				
				buffer = bytes_buffer;
				
				if ( (rle1 = rle1_from_bytes( bytes_buffer, pixel_count )) )
				{
					rle1->flags = 0;
					rle1->align = 4;  // 2^4 == 16-bit alignment per row
					
					rle1->width  = width;
					rle1->height = height;
				}
			}
		}
		
		free( buffer );
	}
	else
	{
		report_error( "malloc", errno );
	}
	
	close( fd );
	
	return rle1;
}

int main( int argc, char** argv )
{
	const char* output_path = NULL;
	
	char** args = argv + 1;
	
	const char* src = *args;
	
	if ( src == NULL )
	{
		write( STDERR_FILENO, STR_LEN( PROGRAM ": " MISSING_INPUT "\n" ) );
		return 2;
	}
	
	if ( argc >= 3  &&  strcmp( *args, "-o" ) == 0 )
	{
		++args;
		output_path = *args++;
		
		src = *args;
	}
	else
	{
		size_t len = strlen( src );
		
		void* p = alloca( len + sizeof ".rle1" );
		
		output_path = (char*) p;
		
		p = mempcpy( p, src,     len            );
		p = mempcpy( p, ".rle1", sizeof ".rle1" );  // includes final NUL byte
	}
	
	rle1::header* rle1 = rle1_from_bits( src );
	
	if ( ! rle1 )
	{
		report_error( "rle1_from_bits", errno );
		return 1;
	}
	
	size_t size = sizeof (::rle1::header) + rle1->data_size;
	
	ssize_t wrote = 0;
	
	int write_errnum = 0;
	
	int closed = 0;
	
	int fd = open( output_path, O_WRONLY | O_CREAT | O_TRUNC, 0666 );
	
	if ( fd >= 0 )
	{
		wrote = write( fd, rle1, size );
		
		write_errnum = errno;
		
		closed = close( fd );
	}
	
	free( rle1 );
	
	int errnum = fd < 0        ? errno
	           : wrote < 0     ? write_errnum
	           : wrote != size ? ENOSPC
	           : closed < 0    ? errno
	           :                 0;
	
	if ( errnum )
	{
		report_error( output_path, errnum );
		
		return 1;
	}
	
	return 0;
}

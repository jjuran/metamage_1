/*
	rle12bits.cc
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
#include "transcode/8bpp_to_1bpp.hh"

// bits
#include "bits/bits.hh"

// rle1
#include "rle1/bytes.hh"
#include "rle1/rle1.hh"


#pragma exceptions off


#define PROGRAM  "rle12bits"

#define MISSING_INPUT   "input file required"

#define STR_LEN( s )  "" s, (sizeof s - 1)


typedef unsigned char Byte;

static inline
void report_error( const char* path, unsigned err )
{
	more::perror( PROGRAM, path, err );
}

static
bits::header* bits_from_bytes( const Byte* bytes, size_t pixel_count )
{
	size_t bits_size = pixel_count / 8;
	
	size_t full_size = sizeof (::bits::header) + bits_size;
	
	::bits::header* bits = (::bits::header*) malloc( full_size );
	
	if ( bits )
	{
		bits->magic = ::bits::magic;
		
		Byte* dst = (Byte*) &bits[ 1 ];
		
		transcode::_8bpp_to_8x_1bpp( bytes, dst, bits_size );
	}
	
	return bits;
}

static
bits::header* bits_from_rle1( const char* path )
{
	int fd = open( path, O_RDONLY );
	
	if ( fd < 0 )
	{
		report_error( path, errno );
		
		return NULL;
	}
	
	bits::header* bits = NULL;
	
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
		
		const rle1::header& rle1 = *(const rle1::header*) buffer;
		
		uint16_t rowpix;
		
		if ( n < 0 )
		{
			report_error( path, errno );
		}
		else if ( n != size )
		{
			report_error( path, ENOSPC );
		}
		else if ( ! (rowpix = valid_rowpix( rle1, size )) )
		{
			report_error( path, EINVAL );
		}
		else
		{
			using rle1::byte_t;
			using rle1::codon_t;
			using rle1::decompress_bytes;
			using rle1::uncompressed_bytes_size;
			
			const codon_t* codons = (const codon_t*) (&rle1 + 1);
			
			const uint32_t n_codons = rle1.data_size;
			
			size_t pixel_count = uncompressed_bytes_size( codons, n_codons );
			
			if ( byte_t* bytes_buffer = (byte_t*) malloc( pixel_count ) )
			{
				decompress_bytes( bytes_buffer, codons, n_codons );
				
				uint16_t height = rle1.height;
				uint16_t width  = rle1.width;
				
				free( buffer );
				
				buffer = bytes_buffer;
				
				if ( (bits = bits_from_bytes( bytes_buffer, pixel_count )) )
				{
					bits->stride = rowpix / 8;
					bits->height = height;
					bits->width  = width;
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
	
	return bits;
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
		
		void* p = alloca( len + sizeof ".bits" );
		
		output_path = (char*) p;
		
		p = mempcpy( p, src,     len            );
		p = mempcpy( p, ".bits", sizeof ".bits" );  // includes final NUL byte
	}
	
	bits::header* bits = bits_from_rle1( src );
	
	if ( ! bits )
	{
		report_error( "bits_from_rle1", errno );
		return 1;
	}
	
	size_t size = sizeof (::bits::header) + bits->stride * bits->height;
	
	ssize_t wrote = 0;
	
	int write_errnum = 0;
	
	int closed = 0;
	
	int fd = open( output_path, O_WRONLY | O_CREAT | O_TRUNC, 0666 );
	
	if ( fd >= 0 )
	{
		wrote = write( fd, bits, size );
		
		write_errnum = errno;
		
		closed = close( fd );
	}
	
	free( bits );
	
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

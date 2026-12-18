/*
	CreateImage.cc
	--------------
*/

#include "CreateImage.hh"

// POSIX
#include <fcntl.h>
#include <sys/stat.h>

// bits
#include "bits/bits.hh"

// rle1
#include "rle1/bytes.hh"
#include "rle1/rle1.hh"

// mac-cg-utils
#include "mac_cg/images.hh"


static
CGImageRef CreateImageFromPath( const char* path )
{
	using mac::cg::create_gray_paint_image;
	
	CGImageRef image = NULL;
	
	int fd = open( path, O_RDONLY | O_NONBLOCK );
	
	if ( fd < 0 )
	{
		return NULL;
	}
	
	struct stat st;
	
	int nok = fstat( fd, &st );
	
	size_t size = st.st_size;
	
	void* buffer;
	
	if ( nok == 0  &&  S_ISREG( st.st_mode )  &&  (buffer = malloc( size )) )
	{
		ssize_t n = read( fd, buffer, size );
		
		if ( n == size )
		{
			const bits::header& bits = *(const bits::header*) buffer;
			const rle1::header& rle1 = *(const rle1::header*) buffer;
			
			if ( valid( bits, size ) )
			{
				const int stride = bits.stride;
				const int height = bits.height;
				const int width  = bits.width;
				
				char* p = (char*) buffer + sizeof (bits::header);
				
				image = create_gray_paint_image( width, height, 1, stride, p );
			}
			else if ( uint16_t rowpix = valid_rowpix( rle1, size ) )
			{
				using rle1::byte_t;
				using rle1::codon_t;
				using rle1::decompress_bytes;
				using rle1::uncompressed_bytes_size;
				
				const codon_t* codons = (const codon_t*) (&rle1 + 1);
				
				const uint32_t n_codons = rle1.data_size;
				
				size_t n_pixels = uncompressed_bytes_size( codons, n_codons );
				
				if ( byte_t* bytes_buffer = (byte_t*) malloc( n_pixels ) )
				{
					decompress_bytes( bytes_buffer, codons, n_codons );
					
					int h = rle1.height;
					int w = rle1.width;
					
					free( buffer );
					
					buffer = bytes_buffer;
					
					char* p = (char*) bytes_buffer;
					
					image = create_gray_paint_image( w, h, 8, rowpix, p );
				}
			}
		}
		
		free( buffer );
	}
	
	close( fd );
	
	return image;
}

CGImageRef CreateImageFromURL( CFURLRef url )
{
	const CFStringEncoding encoding = kCFStringEncodingUTF8;
	
	CFStringRef string = CFURLCopyFileSystemPath( url, kCFURLPOSIXPathStyle );
	
	const char* path = CFStringGetCStringPtr( string, encoding );
	
	char buffer[ PATH_MAX ];
	
	if ( path == NULL )
	{
		if ( ! CFStringGetCString( string, buffer, sizeof buffer, encoding ) )
		{
			return NULL;
		}
		
		path = buffer;
	}
	
	CGImageRef image = CreateImageFromPath( path );
	
	CFRelease( string );
	
	return image;
}

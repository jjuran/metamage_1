/*
	rle1-test-unpack.cc
	-------------------
*/

// POSIX
#include <unistd.h>

// Standard C
#include <stdlib.h>
#include <string.h>

// gear
#include "gear/hexadecimal.hh"

// rle1
#include "rle1/bytes.hh"


#pragma exceptions off


using rle1::byte_t;
using rle1::codon_t;

static
void test_unpack( char* hex, size_t n_hex )
{
	size_t n_codons = n_hex / 2;
	
	codon_t* codons = (codon_t*) hex;
	
	for ( int i = 0;  i < n_codons;  ++i )
	{
		codons[ i ] = gear::decode_8_bit_hex( hex );
		
		hex += 2;
	}
	
	size_t n_bits = rle1::uncompressed_bytes_size( codons, n_codons );
	
	if ( byte_t* bits = (byte_t*) malloc( n_bits + 1 ) )
	{
		rle1::decompress_bytes( bits, codons, n_codons );
		
		for ( int i = 0;  i < n_bits;  ++i )
		{
			bits[ i ] = '0' + (bits[ i ] & 0x01);
		}
		
		bits[ n_bits ] = '\n';
		
		write( STDOUT_FILENO, bits, n_bits + 1 );
		
		free( bits );
	}
}

int main( int argc, char** argv )
{
	char** args = argv + 1;
	
	while ( char* arg = *args++ )
	{
		test_unpack( arg, strlen( arg ) );
	}
	
	return 0;
}

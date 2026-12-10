/*
	rle1-test-pack.cc
	-----------------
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
void test_pack( byte_t* bits, size_t n_bits )
{
	for ( int i = 0;  i < n_bits;  ++i )
	{
		bits[ i ] = -(bits[ i ] & 0x01);
	}
	
	size_t n_codons = rle1::compressed_bytes_size( bits, n_bits );
	
	if ( codon_t* codons = (codon_t*) malloc( n_codons * 3 + 1 ) )
	{
		rle1::compress_bytes( codons, bits, n_bits );
		
		char* hex = (char*) codons + n_codons;
		
		char* end = gear::hexpcpy_lower( hex, codons, n_codons );
		
		*end = '\n';
		
		write( STDOUT_FILENO, hex, n_codons * 2 + 1 );
		
		free( codons );
	}
}

int main( int argc, char** argv )
{
	char** args = argv + 1;
	
	while ( char* arg = *args++ )
	{
		test_pack( (byte_t*) arg, strlen( arg ) );
	}
	
	return 0;
}

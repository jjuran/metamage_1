/*
	t/4bpp_to_8bpp.cc
	-----------------
*/

// transcodex
#include "transcode/4bpp_to_8bpp.hh"

// tap-out
#include "tap/test.hh"


#define PROGRAM  "4bpp_to_8bpp"

#define COUNT(array)  (sizeof (array) / sizeof (array)[0])

#define PALETTE  "0123456789ABCDEF"

#define CASE( xx )  { 0x##xx, #xx }


struct test_case_2px
{
	char input;
	char output[ 3 ];  // trailing NUL
};

static const test_case_2px test_cases[] =
{
	CASE( 00 ),
	CASE( 01 ),
	CASE( 32 ),
	CASE( 45 ),
	CASE( 76 ),
	CASE( 89 ),
	CASE( BA ),
	CASE( CD ),
	CASE( FE ),
	CASE( FF ),
	
	CASE( 7F ),
	CASE( 80 ),
	
	CASE( 3D ),
	CASE( A5 ),
};

static const unsigned n_tests = COUNT( test_cases ) + 1;


static
void transcode_4bpp_to_8bpp()
{
	using namespace transcode;
	
	enum
	{
		multiplier = 2,
	};
	
	for ( int i = 0;  i < COUNT( test_cases );  ++i )
	{
		enum
		{
			len_in  = 1,
			len_out = len_in * multiplier,
		};
		
		Byte output[ len_out ];
		
		_2x_4bpp_to_8bpp( &test_cases[ i ].input, output, len_in, PALETTE );
		
		EXPECT_CMP( output, len_out, test_cases[ i ].output, len_out );
	}
	
	enum
	{
		len_in  = 2,
		len_out = len_in * multiplier,
	};
	
	Byte output[ len_out ];
	
	_2x_4bpp_to_8bpp( "\x3A\xC5", output, len_in, PALETTE );
	
	EXPECT_CMP( output, len_out, "3AC5", len_out );
}

int main( int argc, const char *const *argv )
{
	tap::start( PROGRAM, n_tests );
	
	transcode_4bpp_to_8bpp();
	
	return 0;
}

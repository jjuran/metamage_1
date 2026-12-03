/*
	t/2bpp_to_8bpp.cc
	-----------------
*/

// transcodex
#include "transcode/2bpp_to_8bpp.hh"

// tap-out
#include "tap/test.hh"


#define PROGRAM  "2bpp_to_8bpp"

#define COUNT(array)  (sizeof (array) / sizeof (array)[0])


struct test_case_4px
{
	char input;
	char output[ 5 ];  // trailing NUL
};

static const test_case_4px test_cases[] =
{
	{ 0x00, "    " },
	{ 0x01, "   _" },
	{ 0x32, " X +" },
	{ 0x45, "_ __" },
	{ 0x76, "_X_+" },
	{ 0x89, "+ +_" },
	{ 0xBA, "+X++" },
	{ 0xCD, "X X_" },
	{ 0xFE, "XXX+" },
	{ 0xFF, "XXXX" },
	
	{ 0x7F, "_XXX" },
	{ 0x80, "+   " },
	
	{ 0x3D, " XX_" },
	{ 0xA5, "++__" },
};

static const unsigned n_tests = COUNT( test_cases ) + 1;


static
void transcode_2bpp_to_8bpp()
{
	using namespace transcode;
	
	enum
	{
		multiplier = 4,
	};
	
	for ( int i = 0;  i < COUNT( test_cases );  ++i )
	{
		enum
		{
			len_in  = 1,
			len_out = len_in * multiplier,
		};
		
		Byte output[ len_out ];
		
		_4x_2bpp_to_8bpp( &test_cases[ i ].input, output, len_in, " _+X" );
		
		EXPECT_CMP( output, len_out, test_cases[ i ].output, len_out );
	}
	
	enum
	{
		len_in  = 2,
		len_out = len_in * multiplier,
	};
	
	Byte output[ len_out ];
	
	_4x_2bpp_to_8bpp( "\x3A\xC5", output, len_in, " _+X" );
	
	EXPECT_CMP( output, len_out, " X++" "X __", len_out );
}

int main( int argc, const char *const *argv )
{
	tap::start( PROGRAM, n_tests );
	
	transcode_2bpp_to_8bpp();
	
	return 0;
}

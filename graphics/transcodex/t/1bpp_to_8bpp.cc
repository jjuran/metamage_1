/*
	t/1bpp_to_8bpp.cc
	-----------------
*/

// transcodex
#include "transcode/1bpp_to_8bpp.hh"

// tap-out
#include "tap/test.hh"


#define PROGRAM  "1bpp_to_8bpp"

#define COUNT(array)  (sizeof (array) / sizeof (array)[0])


struct test_case_8px
{
	char input;
	char output[ 9 ];  // trailing NUL
};

static const test_case_8px test_cases[] =
{
	{ 0x00, "________" },
	{ 0x01, "_______X" },
	{ 0x03, "______XX" },
	{ 0x07, "_____XXX" },
	{ 0x0F, "____XXXX" },
	{ 0x1F, "___XXXXX" },
	{ 0x3F, "__XXXXXX" },
	{ 0x7F, "_XXXXXXX" },
	{ 0xFF, "XXXXXXXX" },
	{ 0xFE, "XXXXXXX_" },
	{ 0xFC, "XXXXXX__" },
	{ 0xF8, "XXXXX___" },
	{ 0xF0, "XXXX____" },
	{ 0xE0, "XXX_____" },
	{ 0xC0, "XX______" },
	{ 0x80, "X_______" },
	
	{ 0x3D, "__XXXX_X" },
	{ 0xA5, "X_X__X_X" },
};

static const unsigned n_tests = COUNT( test_cases ) + 1;


static
void transcode_1bpp_to_8bpp()
{
	using namespace transcode;
	
	enum
	{
		multiplier = 8,
	};
	
	for ( int i = 0;  i < COUNT( test_cases );  ++i )
	{
		enum
		{
			len_in  = 1,
			len_out = len_in * multiplier,
		};
		
		Byte output[ len_out ];
		
		_8x_1bpp_to_8bpp( &test_cases[ i ].input, output, len_in, '_', 'X' );
		
		EXPECT_CMP( output, len_out, test_cases[ i ].output, len_out );
	}
	
	enum
	{
		len_in  = 2,
		len_out = len_in * multiplier,
	};
	
	Byte output[ len_out ];
	
	_8x_1bpp_to_8bpp( "\x3A\xC5", output, len_in, '_', 'X' );
	
	EXPECT_CMP( output, len_out, "__XX" "X_X_" "XX__" "_X_X", len_out );
}

int main( int argc, const char *const *argv )
{
	tap::start( PROGRAM, n_tests );
	
	transcode_1bpp_to_8bpp();
	
	return 0;
}

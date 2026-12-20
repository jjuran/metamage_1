/*
	t/8bpp_to_1bpp.cc
	-----------------
*/

// transcodex
#include "transcode/8bpp_to_1bpp.hh"

// tap-out
#include "tap/test.hh"


#define PROGRAM  "8bpp_to_1bpp"

#define COUNT(array)  (sizeof (array) / sizeof (array)[0])

#define _ "\x00"
#define X "\xFF"


struct test_case_8px
{
	char input[ 9 ];  // trailing NUL
	char output;
};

static const test_case_8px test_cases[] =
{
	{ _ _ _ _  _ _ _ _, 0x00 },
	{ _ _ _ _  _ _ _ X, 0x01 },
	{ _ _ _ _  _ _ X X, 0x03 },
	{ _ _ _ _  _ X X X, 0x07 },
	{ _ _ _ _  X X X X, 0x0F },
	{ _ _ _ X  X X X X, 0x1F },
	{ _ _ X X  X X X X, 0x3F },
	{ _ X X X  X X X X, 0x7F },
	{ X X X X  X X X X, 0xFF },
	{ X X X X  X X X _, 0xFE },
	{ X X X X  X X _ _, 0xFC },
	{ X X X X  X _ _ _, 0xF8 },
	{ X X X X  _ _ _ _, 0xF0 },
	{ X X X _  _ _ _ _, 0xE0 },
	{ X X _ _  _ _ _ _, 0xC0 },
	{ X _ _ _  _ _ _ _, 0x80 },
	{ _ _ X X  X X _ X, 0x3D },
	{ X _ X _  _ X _ X, 0xA5 },
};

static const unsigned n_tests = COUNT( test_cases ) + 1;


static
void transcode_8bpp_to_1bpp()
{
	using namespace transcode;
	
	for ( int i = 0;  i < COUNT( test_cases );  ++i )
	{
		enum
		{
			len_out = 1,
		};
		
		Byte output;
		
		_8bpp_to_8x_1bpp( test_cases[ i ].input, &output, len_out );
		
		EXPECT_CMP( &output, len_out, &test_cases[ i ].output, len_out );
	}
	
	enum
	{
		len_out = 2,
	};
	
	const char* input = "\x01\x13\xFE\xEC" "\xDA\x25\xC8\x37"
	                    "\xB6\xA4\x49\x5B" "\x6D\x92\x7F\x80";
	
	Byte output[ len_out ];
	
	_8bpp_to_8x_1bpp( input, output, len_out );
	
	EXPECT_CMP( output, len_out, "\x3A\xC5", len_out );
}

int main( int argc, const char *const *argv )
{
	tap::start( PROGRAM, n_tests );
	
	transcode_8bpp_to_1bpp();
	
	return 0;
}

/*
	t/find.cc
	---------
*/

// Standard C
#include <string.h>

// iota
#include "iota/byte_range.hh"

// gear
#include "gear/find.hh"

// tap-out
#include "tap/test.hh"


#define PROGRAM  "find"

static const unsigned n_tests = 23 + 34 + 34;


static
void char_matches()
{
	using gear::char_matches;
	
	EXPECT_EQ( char_matches( '\0', '\0' ), true  );
	EXPECT_EQ( char_matches( '\0', '\7' ), false );
	EXPECT_EQ( char_matches( '\7', '\0' ), false );
	EXPECT_EQ( char_matches( '\7', '\7' ), true  );
	
	EXPECT_EQ( char_matches( '\0', iota::Byterange_empty ), false );
	EXPECT_EQ( char_matches( '\0', iota::Byterange_all   ), true  );
	EXPECT_EQ( char_matches( '\0', iota::Byterange_max   ), false );
	
	EXPECT_EQ( char_matches( 'x', iota::Byterange_empty ), false );
	EXPECT_EQ( char_matches( 'x', iota::Byterange_all   ), true  );
	EXPECT_EQ( char_matches( 'x', iota::Byterange_max   ), false );
	EXPECT_EQ( char_matches( '\xFF', iota::Byterange_max ), true );
	
	iota::byte_range br_1_8 = iota::make_byte_range( '1', '8' );
	
	EXPECT_EQ( char_matches( '\0', br_1_8 ), false );
	EXPECT_EQ( char_matches( '0',  br_1_8 ), false );
	EXPECT_EQ( char_matches( '1',  br_1_8 ), true  );
	EXPECT_EQ( char_matches( '8',  br_1_8 ), true  );
	EXPECT_EQ( char_matches( '9',  br_1_8 ), false );
	
	const unsigned char charset[] = { 3, 'b', 'c', 'e' };
	
	EXPECT_EQ( char_matches( '\0', charset ), false );
	EXPECT_EQ( char_matches( 'a',  charset ), false );
	EXPECT_EQ( char_matches( 'b',  charset ), true  );
	EXPECT_EQ( char_matches( 'c',  charset ), true  );
	EXPECT_EQ( char_matches( 'd',  charset ), false );
	EXPECT_EQ( char_matches( 'e',  charset ), true  );
	EXPECT_EQ( char_matches( 'f',  charset ), false );
}

static
void find_first_match()
{
	using gear::find_first_match;
	using gear::find_first_nonmatch;
	
	const char* nope = "NOPE";
	const char* test = "This is a test.";
	
	size_t n = strlen( test );
	
	const char* end = test + n;
	
	EXPECT_EQ( find_first_match( test, test, 'T', nope ), nope );
	EXPECT_EQ( find_first_match( test, 1, 'T', nope ), test );
	EXPECT_EQ( find_first_match( test, n, 'i', nope ), test + 2 );
	EXPECT_EQ( find_first_match( test, n, '.', nope ), end  - 1 );
	
	EXPECT_EQ( find_first_nonmatch( test, test, 'T', nope ), nope );
	EXPECT_EQ( find_first_nonmatch( test, 1, 'T', nope ), nope );
	EXPECT_EQ( find_first_nonmatch( test, 3, 'T', nope ), test + 1 );
	EXPECT_EQ( find_first_nonmatch( test, n, 'i', nope ), test );
	
	iota::byte_range upper = iota::make_byte_range( 'A', 'Z' );
	iota::byte_range lower = iota::make_byte_range( 'a', 'z' );
	
	EXPECT_EQ( find_first_match( test, test, upper, nope ), nope );
	EXPECT_EQ( find_first_match( test, test, lower, nope ), nope );
	EXPECT_EQ( find_first_match( test, 1, upper, nope ), test );
	EXPECT_EQ( find_first_match( test, 1, lower, nope ), nope );
	EXPECT_EQ( find_first_match( test, 2, upper, nope ), test );
	EXPECT_EQ( find_first_match( test, 2, lower, nope ), test + 1 );
	EXPECT_EQ( find_first_match( test, n, lower, nope ), test + 1 );
	
	EXPECT_EQ( find_first_nonmatch( test, test, upper, nope ), nope );
	EXPECT_EQ( find_first_nonmatch( test, test, lower, nope ), nope );
	EXPECT_EQ( find_first_nonmatch( test, 1, upper, nope ), nope );
	EXPECT_EQ( find_first_nonmatch( test, 1, lower, nope ), test );
	EXPECT_EQ( find_first_nonmatch( test, 2, upper, nope ), test + 1 );
	EXPECT_EQ( find_first_nonmatch( test, n, upper, nope ), test + 1 );
	EXPECT_EQ( find_first_nonmatch( test, n, lower, nope ), test );
	
	const unsigned char isa[] = {3, 'i', 's', 'a' };
	
	EXPECT_EQ( find_first_match( test, test, isa, nope ), nope );
	EXPECT_EQ( find_first_match( test, 2, isa, nope ), nope );
	EXPECT_EQ( find_first_match( test, n, isa, nope ), test + 2 );
	
	EXPECT_EQ( find_first_nonmatch( test, test,     isa, nope ), nope );
	EXPECT_EQ( find_first_nonmatch( test, test + 1, isa, nope ), test );
	EXPECT_EQ( find_first_nonmatch( test, test + n, isa, nope ), test );
	EXPECT_EQ( find_first_nonmatch( test + 2, end,  isa, nope ), test + 4 );
	
	const char* is = "is ";
	
	EXPECT_EQ( find_first_match( test, test,   is, 3, nope ), nope );
	EXPECT_EQ( find_first_match( end - 2, 2, "t.", 3, nope ), nope );
	EXPECT_EQ( find_first_match( end - 5, end, is, 3, nope ), nope );
	EXPECT_EQ( find_first_match( test, 2,    "Th", 2, nope ), test );
	EXPECT_EQ( find_first_match( test, n,      is, 3, nope ), test + 2 );
}

static
void find_last_match()
{
	using gear::find_last_match;
	using gear::find_last_nonmatch;
	
	const char* nope = "NOPE";
	const char* test = "This is a test.";
	
	size_t n = strlen( test );
	
	const char* end = test + n;
	
	EXPECT_EQ( find_last_match( test, test, 'T', nope ), nope );
	EXPECT_EQ( find_last_match( test, 1, 'T', nope ), test );
	EXPECT_EQ( find_last_match( test, n, 'i', nope ), test + 5 );
	EXPECT_EQ( find_last_match( test, n, '.', nope ), end  - 1 );
	
	EXPECT_EQ( find_last_nonmatch( test, test, 'T', nope ), nope );
	EXPECT_EQ( find_last_nonmatch( test, 1, 'T', nope ), nope );
	EXPECT_EQ( find_last_nonmatch( test, 3, 'T', nope ), test + 2 );
	EXPECT_EQ( find_last_nonmatch( test, n, 'i', nope ), end  - 1 );
	
	iota::byte_range upper = iota::make_byte_range( 'A', 'Z' );
	iota::byte_range lower = iota::make_byte_range( 'a', 'z' );
	
	EXPECT_EQ( find_last_match( test, test, upper, nope ), nope );
	EXPECT_EQ( find_last_match( test, test, lower, nope ), nope );
	EXPECT_EQ( find_last_match( test, 1, upper, nope ), test );
	EXPECT_EQ( find_last_match( test, 1, lower, nope ), nope );
	EXPECT_EQ( find_last_match( test, 4, upper, nope ), test );
	EXPECT_EQ( find_last_match( test, 4, lower, nope ), test + 3 );
	EXPECT_EQ( find_last_match( test, n, lower, nope ), end  - 2 );
	
	EXPECT_EQ( find_last_nonmatch( test, test, upper, nope ), nope );
	EXPECT_EQ( find_last_nonmatch( test, test, lower, nope ), nope );
	EXPECT_EQ( find_last_nonmatch( test, 1, upper, nope ), nope );
	EXPECT_EQ( find_last_nonmatch( test, 1, lower, nope ), test );
	EXPECT_EQ( find_last_nonmatch( test, 4, upper, nope ), test + 3 );
	EXPECT_EQ( find_last_nonmatch( test, 5, lower, nope ), test + 4 );
	EXPECT_EQ( find_last_nonmatch( test, n, upper, nope ), end  - 1 );
	
	const unsigned char isa[] = {3, 'i', 's', 'a' };
	
	EXPECT_EQ( find_last_match( test, test, isa, nope ), nope );
	EXPECT_EQ( find_last_match( test, 2, isa, nope ), nope );
	EXPECT_EQ( find_last_match( test, n, isa, nope ), end - 3 );
	
	EXPECT_EQ( find_last_nonmatch( test, test, isa, nope ), nope );
	EXPECT_EQ( find_last_nonmatch( test, 1, isa, nope ), test );
	EXPECT_EQ( find_last_nonmatch( test, n, isa, nope ), end  - 1 );
	EXPECT_EQ( find_last_nonmatch( test, 7, isa, nope ), test + 4 );
	
	const char* is = "is ";
	
	EXPECT_EQ( find_last_match( test, test,   is, 3, nope ), nope );
	EXPECT_EQ( find_last_match( end - 2, 2, "t.", 3, nope ), nope );
	EXPECT_EQ( find_last_match( end - 5, end, is, 3, nope ), nope );
	EXPECT_EQ( find_last_match( test, 2,    "Th", 2, nope ), test );
	EXPECT_EQ( find_last_match( test, n,      is, 3, nope ), test + 5 );
}

#if 0

#define Xx24 "xxxxxxxx" "xxxxxxxx" "xxxxxxxx"

static void fill()
{
	using gear::fill_unsigned;
	
	char buffer[] = Xx24;
	
	fill_unsigned< 10 >( 0, buffer, buffer );
	
	EXPECT_CMP( buffer, sizeof buffer, Xx24, sizeof Xx24 );
	
	fill_unsigned< 10 >( 0, buffer + 3, buffer + 7 );
	
	EXPECT_CMP( buffer, 8, "xxx0000x", 8 );
	
	fill_unsigned< 10 >( 12345, buffer + 2, buffer + 6 );
	
	EXPECT_CMP( buffer, 8, "xx23450x", 8 );
	
	fill_unsigned< 10 >( 12345, buffer + 1, buffer + 7 );
	
	EXPECT_CMP( buffer, 8, "x012345x", 8 );
}

#endif

int main( int argc, const char *const *argv )
{
	tap::start( PROGRAM, n_tests );
	
	char_matches();
	
	find_first_match();
	find_last_match();
	
	return 0;
}

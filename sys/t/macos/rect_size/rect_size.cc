/*
	rect_size.cc
	------------
*/

// Mac OS X
#ifdef __APPLE__
#include <CoreServices/CoreServices.h>
#endif

// Mac OS
#ifndef __MACTYPES__
#include <MacTypes.h>
#endif

// mac-qd-utils
#include "mac_qd/rect_size.hh"

// tap-out
#include "tap/test.hh"


#pragma exceptions off


#define COUNT( array )  (sizeof (array) / sizeof *(array))


static const unsigned n_tests = 20;


struct test_case
{
	SInt32  size;
	Rect    rect;
};

static const test_case test_cases[] =
{
	{ 0x00000000, { 0, 0, 0, 0 } },
	{ 0x00000000, { 1, 5, 9, 2 } },
	{ 0x00000000, { 5, 3, 0, 9 } },
	
	{ 0x00000000, { 1,  0,  0,  0 } },
	{ 0x00000000, { 0,  1,  0,  0 } },
	{ 0x00000000, { 0,  0, -1,  0 } },
	{ 0x00000000, { 0,  0,  0, -1 } },
	
	{ 0x00000000, { -1,  0,  0,  0 } },
	{ 0x00000000, {  0, -1,  0,  0 } },
	{ 0x00000000, {  0,  0,  1,  0 } },
	{ 0x00000000, {  0,  0,  0,  1 } },
	
	{ 0x00000000, { 32767, 32767, -32767, -32767 } },
	
	{ 0x013e01fc, { 22, 2, 340, 510 } },
	
	{ 0x05fd0018, { -1984, -66, -451, -42 } },
	
	{ 0x0005000f, {  8,  8, 13, 23 } },
	{ 0x0015000f, { -8,  8, 13, 23 } },
	{ 0x0005001f, {  8, -8, 13, 23 } },
	{ 0x0015001f, { -8, -8, 13, 23 } },
	
	{ 0xfffefffe, { -32767, -32767, 32767, 32767 } },
	
	{ 0x00880117, { -19, -16385, 117, -16106 } },
};

static
void rect_size()
{
	using mac::qd::rect_size;
	
	for ( int i = 0;  i < COUNT( test_cases );  ++i )
	{
		const test_case& test = test_cases[ i ];
		
		EXPECT_EQ( rect_size( test.rect ), test.size );
	}
}


int main( int argc, char** argv )
{
	tap::start( "rect_size", n_tests );
	
	rect_size();
	
	return 0;
}

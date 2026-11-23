/*
	CopyMask.cc
	-----------
*/

// Mac OS
#ifndef __QUICKDRAW__
#include <Quickdraw.h>
#endif

// iota
#include "iota/bits.hh"

// tap-out
#include "tap/test.hh"


#pragma exceptions off


static const unsigned n_tests = 15;


#define EXPECT_BITS( a, b )  EXPECT_CMP( a, bits_bytes, b, bits_bytes )


GrafPtr WMgrPort : 0x09DE;

static inline
int rowBytes_from_bitwidth( int n_bits )
{
	return (n_bits + 15) / 16u * 2;
}

typedef UInt16 bits_row;

const int bits_width  = 16;
const int bits_height = 16;

const int bits_px = bits_width * bits_height;  // 256
const int bits_bytes = bits_px / 8;  // 32;

const int bits_rowBytes = rowBytes_from_bitwidth( bits_width );  // 2

struct bits
{
	bits_row rows[ bits_height ];
};

static const bits face[] =
{
	BIG16( _,X,_,_,_,_,X,X,X,X,_,_,_,_,X,_ ),
	BIG16( X,X,X,_,_,_,X,X,X,X,_,_,_,X,X,X ),
	BIG16( _,X,X,X,_,_,X,X,X,X,_,_,X,X,X,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,X,X,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,X,X,_,_ ),
	BIG16( _,X,X,X,_,_,X,X,X,X,_,_,X,X,X,_ ),
	BIG16( X,X,X,_,_,_,X,X,X,X,_,_,_,X,X,X ),
	BIG16( _,X,_,_,_,_,X,X,X,X,_,_,_,_,X,_ ),
	
};

static const bits mask[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits copy[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,X,X,_,_,_,X,X,X,X,_,_,_,X,X,_ ),
	BIG16( _,X,X,X,_,_,X,X,X,X,_,_,X,X,X,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,X,X,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,X,X,_,_ ),
	BIG16( _,X,X,X,_,_,X,X,X,X,_,_,X,X,X,_ ),
	BIG16( _,X,X,_,_,_,X,X,X,X,_,_,_,X,X,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits copy_4_0_0_0_0_0[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,_,_,_,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,_,_,X,X,X,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,_,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,_,_,_,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,_,_,_,_,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,_,_,_,_,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits copy_0_4_0_0_0_0[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,_,_,_,_ ),
	BIG16( _,X,X,X,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,X,X,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,X,_,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits copy_0_0_0_4_0_0[] =
{
	BIG16( _,X,_,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,X,X,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,X,X,X,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits copy_0_0_0_0_0_4[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,X,X,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,X,X,X,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
};

static const bits clip[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,_,_,X,X,X,X,_,_,X,X,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,X,X,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,X,X,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,X,X,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,X,X,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,X,X,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,X,X,_,_ ),
	BIG16( _,_,X,X,_,_,X,X,X,X,_,_,X,X,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	
};

static const bits clip_4_0_0_0_0_0[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,_,_,X,X,X,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,_,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits clip_0_4_0_0_0_0[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,_,_,_,_ ),
	BIG16( _,_,X,X,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits clip_0_0_0_4_0_0[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits clip_0_0_0_0_0_4[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits crgn[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,X,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,X,X,_,_ ),
	BIG16( _,_,_,_,_,_,X,X,X,X,_,_,X,X,X,_ ),
	BIG16( _,_,_,_,_,_,X,X,X,X,_,_,_,X,X,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	
};

static const bits crgn_4_0_0_0_0_0[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,_,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits crgn_0_4_0_0_0_0[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,_,_,_,_ ),
	BIG16( _,_,X,X,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits crgn_0_0_0_4_0_0[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const bits crgn_0_0_0_0_0_4[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,X,_,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,_,_,X,X,X,X,_,_,_,_,_,_ ),
	BIG16( _,_,X,X,X,_,X,X,X,X,_,X,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,X,X,X,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,_,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,_,X,X,X,X,X,X,X,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static short region[] =
{
	22 * 2,
	3, 2, 15, 15,
	
	3,  2,    13,     0x7FFF,
	6,        13, 15, 0x7FFF,
	13, 2, 5,         0x7FFF,
	15,    5,     15, 0x7FFF,
	
	0x7FFF
};


QDGlobals qd;

static GrafPort testing_grafPort;

static
void init()
{
	InitGraf( &qd.thePort );
	
	OpenPort( &testing_grafPort );
	
	char* mem = NewPtr( bits_bytes );
	
	BitMap bitmap = { mem, bits_rowBytes, { 0, 0, bits_height, bits_width } };
	
	SetPortBits( &bitmap );
}

static
void term()
{
	if ( WMgrPort )
	{
		SetPort( WMgrPort );
	}
	
	DisposePtr( testing_grafPort.portBits.baseAddr );
	
	ClosePort( &testing_grafPort );
}

static
void copymask( const bits* expected )
{
	const BitMap& dstBits = testing_grafPort.portBits;
	
	const Rect& bounds = dstBits.bounds;
	
	const Rect& srcRect  = bounds;
	const Rect& maskRect = bounds;
	const Rect& dstRect  = bounds;
	
	BitMap srcBits  = { (Ptr) face, bits_rowBytes, bounds };
	BitMap maskBits = { (Ptr) mask, bits_rowBytes, bounds };
	
	EraseRect( &bounds );
	
	CopyMask( &srcBits, &maskBits, &dstBits, &srcRect, &maskRect, &dstRect );
	
	EXPECT_BITS( dstBits.baseAddr, expected );
}

static
void copymask_subrect( int s_dh, int s_dv,
                       int m_dh, int m_dv,
                       int d_dh, int d_dv,
                       const bits* expected )
{
	const BitMap& dstBits = testing_grafPort.portBits;
	
	Rect bounds = dstBits.bounds;
	
	bounds.bottom -= 4;
	bounds.right  -= 4;
	
	Rect srcRect  = bounds;
	Rect maskRect = bounds;
	Rect dstRect  = bounds;
	
	OffsetRect( &srcRect,  s_dh, s_dv );
	OffsetRect( &maskRect, m_dh, m_dv );
	OffsetRect( &dstRect,  d_dh, d_dv );
	
	BitMap srcBits  = { (Ptr) face, bits_rowBytes, bounds };
	BitMap maskBits = { (Ptr) mask, bits_rowBytes, bounds };
	
	EraseRect( &dstBits.bounds );
	
	CopyMask( &srcBits, &maskBits, &dstBits, &srcRect, &maskRect, &dstRect );
	
	EXPECT_BITS( dstBits.baseAddr, expected );
}


int main( int argc, char** argv )
{
	tap::start( "CopyMask", n_tests );
	
	init();
	
	copymask( copy );
	
	copymask_subrect( 4, 0, 0, 0, 0, 0, copy_4_0_0_0_0_0 );
	copymask_subrect( 0, 4, 0, 0, 0, 0, copy_0_4_0_0_0_0 );
	copymask_subrect( 0, 0, 0, 4, 0, 0, copy_0_0_0_4_0_0 );
	copymask_subrect( 0, 0, 0, 0, 0, 4, copy_0_0_0_0_0_4 );
	
	EraseRect( &testing_grafPort.portBits.bounds );
	
	testing_grafPort.clipRgn[0]->rgnBBox = testing_grafPort.portBits.bounds;
	
	InsetRect( &testing_grafPort.clipRgn[0]->rgnBBox, 2, 2 );
	
	copymask( clip );
	
	copymask_subrect( 4, 0, 0, 0, 0, 0, clip_4_0_0_0_0_0 );
	copymask_subrect( 0, 4, 0, 0, 0, 0, clip_0_4_0_0_0_0 );
	copymask_subrect( 0, 0, 0, 4, 0, 0, clip_0_0_0_4_0_0 );
	copymask_subrect( 0, 0, 0, 0, 0, 4, clip_0_0_0_0_0_4 );
	
	EraseRect( &testing_grafPort.portBits.bounds );
	
	PtrToXHand( region, (Handle) testing_grafPort.clipRgn, sizeof region );
	
	copymask( crgn );
	
	copymask_subrect( 4, 0, 0, 0, 0, 0, crgn_4_0_0_0_0_0 );
	copymask_subrect( 0, 4, 0, 0, 0, 0, crgn_0_4_0_0_0_0 );
	copymask_subrect( 0, 0, 0, 4, 0, 0, crgn_0_0_0_4_0_0 );
	copymask_subrect( 0, 0, 0, 0, 0, 4, crgn_0_0_0_0_0_4 );
	
	term();
	
	return 0;
}

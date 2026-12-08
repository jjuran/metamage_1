/*
	StdBits.cc
	----------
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


static const unsigned n_tests = 7 + 1 + 3;


#define EXPECT_BITS( a, b )  EXPECT_CMP( a, bits_bytes, b, bits_bytes )


GrafPtr WMgrPort : 0x09DE;

static inline
int rowBytes_from_bitwidth( int n_bits )
{
	return (n_bits + 15) / 16u * 2;
}

static inline
void fast_memcpy( void* dst, const void* src, unsigned len )
{
	BlockMoveData( src, dst, len );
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

static const bits desktop[] =
{
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,_,_,_,_,_,_,_,_,_,_,_,_,_,_,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,X ),
	BIG16( X,X,_,X,_,X,_,X,_,X,_,X,_,X,X,X ),
};

static const short grayrgn[] =
{
	26 * 2,
	3, 0, 16, 16,
	
	3,  0,               16, 0x7FFF,
	14, 0, 1,        15, 16, 0x7FFF,
	15,    1, 2, 14, 15,     0x7FFF,
	16,       2, 14,         0x7FFF,
	
	0x7FFF
};

static const bits window[] =
{
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,_,_,_ ),
	BIG16( _,_,_,X,_,_,_,_,_,_,_,_,X,X,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,X,_,_ ),
	BIG16( _,_,_,X,_,_,_,_,_,_,_,_,X,X,_,_ ),
	BIG16( _,_,_,X,_,_,_,_,_,_,_,_,X,X,_,_ ),
	BIG16( _,_,_,X,_,_,_,_,_,_,_,_,X,X,_,_ ),
	BIG16( _,_,_,X,_,_,_,_,_,_,_,_,X,X,_,_ ),
	BIG16( _,_,_,X,_,_,_,_,_,_,_,_,X,X,_,_ ),
	BIG16( _,_,_,X,_,_,_,_,_,_,_,_,X,X,_,_ ),
	BIG16( _,_,_,X,X,X,X,X,X,X,X,X,X,X,_,_ ),
	BIG16( _,_,_,_,X,X,X,X,X,X,X,X,X,X,_,_ ),
	BIG16( _,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_ ),
};

static const short strucrgn[] =
{
	22 * 2,
	4, 3, 15, 14,
	
	4,  3,    13,     0x7FFF,
	5,        13, 14, 0x7FFF,
	14, 3, 4,         0x7FFF,
	15,    4,     14, 0x7FFF,
	
	0x7FFF
};

static const bits blit[] =
{
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,_,_,_,_,_,_,_,_,_,_,_,_,_,_,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,X,X,X,X,X,X,X,X,X,X,_,X,_ ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,_,_,_,_,_,_,_,_,X,X,X,_ ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,_,_,_,_,_,_,_,_,X,X,X,_ ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,_,_,_,_,_,_,_,_,X,X,X,_ ),
	BIG16( _,X,_,X,X,X,X,X,X,X,X,X,X,X,_,X ),
	BIG16( X,_,X,_,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,X,_,X,_,X,_,X,_,X,_,X,_,X,X,X ),
};

static const bits blit_1_0_0_0[] =
{
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,_,_,_,_,_,_,_,_,_,_,_,_,_,_,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,X,X,X,X,X,X,X,X,X,X,_,X,_ ),
	BIG16( _,X,X,_,_,_,_,_,_,_,_,X,X,X,_,X ),
	BIG16( X,_,X,X,X,X,X,X,X,X,X,X,X,_,X,_ ),
	BIG16( _,X,X,_,_,_,_,_,_,_,_,X,X,X,_,X ),
	BIG16( X,_,X,_,_,_,_,_,_,_,_,X,X,_,X,_ ),
	BIG16( _,X,X,_,_,_,_,_,_,_,_,X,X,X,_,X ),
	BIG16( X,_,X,_,_,_,_,_,_,_,_,X,X,_,X,_ ),
	BIG16( _,X,X,_,_,_,_,_,_,_,_,X,X,X,_,X ),
	BIG16( X,_,X,_,_,_,_,_,_,_,_,X,X,_,X,_ ),
	BIG16( _,X,X,X,X,X,X,X,X,X,X,X,X,X,_,X ),
	BIG16( X,_,X,X,X,X,X,X,X,X,X,X,X,_,X,X ),
	BIG16( X,X,_,X,_,X,_,X,_,X,_,X,_,X,X,X ),
};

static const bits blit_8_0_0_0[] =
{
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,_,_,_,_,_,_,_,_,_,_,_,_,_,_,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,X,X,X,X,_,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,_,_,_,X,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,X,X,X,X,X,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,_,_,_,X,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( _,_,_,_,X,X,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,_,_,_,X,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( _,_,_,_,X,X,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,_,_,_,X,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( _,_,_,_,X,X,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( X,X,X,X,X,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,X,X,X,X,X,X,_,X,_,X,_,X,_,X,X ),
	BIG16( X,X,_,X,_,X,_,X,_,X,_,X,_,X,X,X ),
};

static const bits blit_0_4_0_0[] =
{
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,_,_,_,_,_,_,_,_,_,_,_,_,_,_,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,_,_,_,_,_,_,_,_,X,X,X,_ ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,_,_,_,_,_,_,_,_,X,X,X,_ ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,_,_,_,_,_,_,_,_,X,X,X,_ ),
	BIG16( _,X,_,X,X,X,X,X,X,X,X,X,X,X,_,X ),
	BIG16( X,_,X,_,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,X ),
	BIG16( X,X,_,X,_,X,_,X,_,X,_,X,_,X,X,X ),
};

static const bits blit_0_0_1_0[] =
{
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,_,_,_,_,_,_,_,_,_,_,_,_,_,_,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,_,X,X,_,_,_,_,_,_,_,_,X,X,X ),
	BIG16( X,_,X,_,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,_,X,X,_,_,_,_,_,_,_,_,X,X,X ),
	BIG16( X,_,X,_,X,_,_,_,_,_,_,_,_,X,X,_ ),
	BIG16( _,X,_,X,X,_,_,_,_,_,_,_,_,X,X,X ),
	BIG16( X,_,X,_,X,_,_,_,_,_,_,_,_,X,X,_ ),
	BIG16( _,X,_,X,X,_,_,_,_,_,_,_,_,X,X,X ),
	BIG16( X,_,X,_,X,_,_,_,_,_,_,_,_,X,X,_ ),
	BIG16( _,X,_,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,_,X,_,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,X,_,X,_,X,_,X,_,X,_,X,_,X,X,X ),
};

static const bits blit_0_0_8_0[] =
{
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,_,_,_,_,_,_,_,_,_,_,_,_,_,_,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,_,_,_ ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,_,_,_ ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,X,_,_,_,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,_,_,_ ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,X,_,_,_,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,_,_,_ ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,X,_,_,_,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,X,X,X,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,X,X,X ),
	BIG16( X,X,_,X,_,X,_,X,_,X,_,X,_,X,X,X ),
};

static const bits blit_0_0_0_4[] =
{
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( X,_,_,_,_,_,_,_,_,_,_,_,_,_,_,X ),
	BIG16( X,X,X,X,X,X,X,X,X,X,X,X,X,X,X,X ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,_,X,_,X,_,X,_,X,_,X,_,X,_ ),
	BIG16( _,X,_,X,_,X,_,X,_,X,_,X,_,X,_,X ),
	BIG16( X,_,X,X,X,X,X,X,X,X,X,X,X,_,X,_ ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,X,X,X,X,X,X,X,X,X,X,X,_ ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,_,_,_,_,_,_,_,_,X,X,X,_ ),
	BIG16( _,X,_,X,_,_,_,_,_,_,_,_,X,X,_,X ),
	BIG16( X,_,X,X,_,_,_,_,_,_,_,_,X,X,X,X ),
	BIG16( X,X,_,X,_,_,_,_,_,_,_,_,X,X,X,X ),
};


QDGlobals qd;

static GrafPort testing_grafPort;

static RgnHandle maskRgn;

static
void init()
{
	InitGraf( &qd.thePort );
	
	OpenPort( &testing_grafPort );
	
	char* mem = NewPtr( bits_bytes );
	
	BitMap bitmap = { mem, bits_rowBytes, { 0, 0, bits_height, bits_width } };
	
	SetPortBits( &bitmap );
	
	maskRgn = NewRgn();
	
	PtrToXHand( grayrgn, (Handle) testing_grafPort.visRgn, sizeof grayrgn );
	
	PtrToXHand( strucrgn, (Handle) maskRgn, sizeof strucrgn );
}

static
void term()
{
	DisposeRgn( maskRgn );
	
	if ( WMgrPort )
	{
		SetPort( WMgrPort );
	}
	
	DisposePtr( testing_grafPort.portBits.baseAddr );
	
	ClosePort( &testing_grafPort );
}

static
void stdbits( const bits* expected )
{
	const BitMap& dstBits = testing_grafPort.portBits;
	
	const Rect& bounds = dstBits.bounds;
	
	const Rect& srcRect = bounds;
	const Rect& dstRect = bounds;
	
	BitMap srcBits = { (Ptr) window, bits_rowBytes, bounds };
	
	fast_memcpy( dstBits.baseAddr, desktop, sizeof desktop );
	
	StdBits( &srcBits, &srcRect, &dstRect, srcCopy, maskRgn );
	
	EXPECT_BITS( dstBits.baseAddr, expected );
}

static
void stdbits_subrect( int s_dh, int s_dv,
                      int d_dh, int d_dv,
                      const bits* expected )
{
	const BitMap& dstBits = testing_grafPort.portBits;
	
	const Rect& bounds = dstBits.bounds;
	
	Rect srcRect = bounds;
	Rect dstRect = bounds;
	
	OffsetRect( &srcRect, s_dh, s_dv );
	OffsetRect( &dstRect, d_dh, d_dv );
	
	BitMap srcBits = { (Ptr) window, bits_rowBytes, bounds };
	
	fast_memcpy( dstBits.baseAddr, desktop, sizeof desktop );
	
	OffsetRgn( maskRgn, d_dh - s_dh, d_dv - s_dv );
	
	StdBits( &srcBits, &srcRect, &dstRect, srcCopy, maskRgn );
	
	OffsetRgn( maskRgn, s_dh - d_dh, s_dv - d_dv );
	
	EXPECT_BITS( dstBits.baseAddr, expected );
}

static
void ultrawide()
{
	enum
	{
		rowBytes = 8192,
	};
	
	Ptr alloc = NewPtrClear( rowBytes * 2 );
	
	Ptr p = alloc;
	Ptr q = alloc + rowBytes;
	
	for ( int i = 0;  i < rowBytes;  ++i )
	{
		p[ i ] = i;
	}
	
	BitMap wide = { alloc, rowBytes, { 0, -32767, 2, 32767 } };
	
	Rect srcRect = { 0, -32767, 1, 32767 };
	Rect dstRect = { 1, -32767, 2, 32767 };
	
	CopyBits( &wide, &wide, &srcRect, &dstRect, srcCopy, NULL );
	
	p[ rowBytes - 1 ] = 0xFC;
	
	EXPECT_CMP( q, rowBytes, p, rowBytes );
	
	DisposePtr( alloc );
}

static
void ultratall()
{
	enum
	{
		rowBytes = 2,
		
		byte_size = rowBytes * 65534,
	};
	
	Ptr alloc = NewPtrClear( byte_size );
	
	Ptr p = alloc;
	
	for ( int i = 0;  i < byte_size;  ++i )
	{
		p[ i ] = i;
	}
	
	/*
		Rect height is apparently signed.  If the
		height exceeds 32767, no blitting occurs.
	*/
	
	BitMap tall = { alloc, rowBytes, { -32767, 0, 32767, 16 } };
	
	Rect srcRect = { -32767, 0, 32767,  8 };
	Rect dstRect = { -32767, 8, 32767, 16 };
	
	CopyBits( &tall, &tall, &srcRect, &dstRect, srcCopy, NULL );
	
	EXPECT_CMP( p, 8, "\x00\x01\x02\x03\x04\x05\x06\x07", 8 );
	
	srcRect.bottom = 1;
	dstRect.bottom = 1;
	
	EXPECT_CMP( p, 8, "\x00\x01\x02\x03\x04\x05\x06\x07", 8 );
	
	srcRect.bottom = 0;
	dstRect.bottom = 0;
	
	CopyBits( &tall, &tall, &srcRect, &dstRect, srcCopy, NULL );
	
	EXPECT_CMP( p, 8, "\x00\x00\x02\x02\x04\x04\x06\x06", 8 );
	
	DisposePtr( alloc );
}

int main( int argc, char** argv )
{
	tap::start( "StdBits", n_tests );
	
	init();
	
	stdbits( blit );
	
	stdbits_subrect( 1, 0, 0, 0, blit_1_0_0_0 );
	stdbits_subrect( 8, 0, 0, 0, blit_8_0_0_0 );
	stdbits_subrect( 0, 4, 0, 0, blit_0_4_0_0 );
	stdbits_subrect( 0, 0, 1, 0, blit_0_0_1_0 );
	stdbits_subrect( 0, 0, 8, 0, blit_0_0_8_0 );
	stdbits_subrect( 0, 0, 0, 4, blit_0_0_0_4 );
	
	ultrawide();
	ultratall();
	
	term();
	
	return 0;
}

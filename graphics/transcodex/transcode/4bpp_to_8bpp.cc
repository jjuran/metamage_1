/*
	transcode/4bpp_to_8bpp.cc
	-------------------------
*/

#include "transcode/4bpp_to_8bpp.hh"


namespace transcode
{

const Byte straight_4_to_8[ 16 ] =
{
	0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
	0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF,
};

const Byte inverted_4_to_8[ 16 ] =
{
	0xFF, 0xEE, 0xDD, 0xCC, 0xBB, 0xAA, 0x99, 0x88,
	0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x00,
};


#ifdef __MC68K__

static inline
asm
Byte* _2x_4bpp_to_8bpp( Byte* p : __A0, Byte px2 : __D0, const Byte* t : __A1 )
{
	MOVEQ    #1,D2
	
loop:
	ROL.B    #4,D0
	MOVEQ    #0xF,D1
	AND.W    D0,D1
	MOVE.B   (A1,D1.W),(A0)+
	DBRA     D2,loop
}

#else

static inline
Byte* _2x_4bpp_to_8bpp( Byte* p, Byte octet, const Byte* table )
{
	*p++ = table[ octet >>  4 ];
	*p++ = table[ octet & 0xF ];
	
	return p;
}

#endif

void _2x_4bpp_to_8bpp( const Byte* src, Byte* dst, long n, const Byte* table )
{
	while ( n-- > 0 )
	{
		dst = _2x_4bpp_to_8bpp( dst, *src++, table );
	}
}

}

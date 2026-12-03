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


static inline
Byte* _2x_4bpp_to_8bpp( Byte* p, Byte octet, const Byte* table )
{
	*p++ = table[ octet >>  4 ];
	*p++ = table[ octet & 0xF ];
	
	return p;
}

void _2x_4bpp_to_8bpp( const Byte* src, Byte* dst, long n, const Byte* table )
{
	while ( n-- > 0 )
	{
		dst = _2x_4bpp_to_8bpp( dst, *src++, table );
	}
}

}

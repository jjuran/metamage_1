/*
	transcode/2bpp_to_8bpp.cc
	-------------------------
*/

#include "transcode/2bpp_to_8bpp.hh"


namespace transcode
{

const Byte straight_2_to_8[ 4 ] = { 0x00, 0x55, 0xAA, 0xFF };
const Byte inverted_2_to_8[ 4 ] = { 0xFF, 0xAA, 0x55, 0x00 };

static inline
Byte* _4x_2bpp_to_8bpp( Byte* p, Byte octet, const Byte* table )
{
	*p++ = table[ octet >> 6       ];
	*p++ = table[ octet >> 4 & 0x3 ];
	*p++ = table[ octet >> 2 & 0x3 ];
	*p++ = table[ octet      & 0x3 ];
	
	return p;
}

void _4x_2bpp_to_8bpp( const Byte* src, Byte* dst, long n, const Byte* table )
{
	while ( n-- > 0 )
	{
		dst = _4x_2bpp_to_8bpp( dst, *src++, table );
	}
}

}

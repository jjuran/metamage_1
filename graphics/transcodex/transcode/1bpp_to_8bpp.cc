/*
	transcode/1bpp_to_8bpp.cc
	-------------------------
*/

#include "transcode/1bpp_to_8bpp.hh"


namespace transcode
{

const Byte straight_1_to_8[ 2 ] = { 0x00, 0xFF };
const Byte inverted_1_to_8[ 2 ] = { 0xFF, 0x00 };

static inline
Byte* _8x_1bpp_to_8bpp( Byte* p, Byte octet, const Byte* table )
{
	typedef signed char int8_t;
	
	*p++ = table[ (int8_t) octet < 0 ];  octet <<= 1;
	*p++ = table[ (int8_t) octet < 0 ];  octet <<= 1;
	*p++ = table[ (int8_t) octet < 0 ];  octet <<= 1;
	*p++ = table[ (int8_t) octet < 0 ];  octet <<= 1;
	*p++ = table[ (int8_t) octet < 0 ];  octet <<= 1;
	*p++ = table[ (int8_t) octet < 0 ];  octet <<= 1;
	*p++ = table[ (int8_t) octet < 0 ];  octet <<= 1;
	*p++ = table[ (int8_t) octet < 0 ];
	
	return p;
}

void _8x_1bpp_to_8bpp( const Byte* src, Byte* dst, long n, const Byte* table )
{
	while ( n-- > 0 )
	{
		dst = _8x_1bpp_to_8bpp( dst, *src++, table );
	}
}

}

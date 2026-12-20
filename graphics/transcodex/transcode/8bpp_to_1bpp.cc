/*
	transcode/8bpp_to_1bpp.cc
	-------------------------
*/

#include "transcode/8bpp_to_1bpp.hh"


namespace transcode
{

void _8bpp_to_8x_1bpp( const Byte* src_1px, Byte* dst_8px, long n )
{
	while ( n-- > 0 )
	{
		Byte octet = 0;
		
		for ( int i = 0;  i < 8;  ++i )
		{
			octet |= *src_1px++ & 0x80;
			
			octet = octet << 1 | octet >> 7;
		}
		
		*dst_8px++ = octet;
	}
}

}

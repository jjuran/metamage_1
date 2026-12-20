/*
	transcode/8bpp_to_1bpp.cc
	-------------------------
*/

#include "transcode/8bpp_to_1bpp.hh"


namespace transcode
{

#ifdef __MC68K__

asm
void _8bpp_to_8x_1bpp( const Byte* src : __A0, Byte* dst : __A1, long n : __D0 )
{
	MOVEM.L   D3-D4,-(SP)
	
	MOVE.L    D0,D1
	SWAP      D1
	BRA.S     start
	
outer_loop:
	
	MOVEQ     #7,D2
	MOVEQ     #0,D3
	
inner_loop:
	MOVE.B    (A0)+,D4
	ANDI.B    #0x80,D4
	OR.B      D4,D3
	ROL.B     #1,D3
	DBRA      D2,inner_loop
	
	MOVE.B    D3,(A1)+
	
start:
	DBRA      D0,outer_loop
	DBRA      D1,outer_loop
	
	MOVEM.L   (SP)+,D3-D4
	RTS
}

#else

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

#endif

}

/*
	rect_size.cc
	------------
*/

#include "mac_qd/rect_size.hh"

// mac-types
#include "mac_types/Rect.hh"


#pragma exceptions off


namespace mac {
namespace qd  {

#ifdef __MC68K__

asm
rect_size_t rect_size( const Rect& r : __A0 )
{
	MOVEQ    #0,D0
	
	MOVE.L   (A0)+,D1  // topLeft
	MOVE.L   (A0)+,D2  // bottomRight
	
	SUB.W    D1,D2
	BLE.S    empty
	
	SWAP     D1
	SWAP     D2
	SUB.W    D1,D2
	BLE.S    empty
	
	SWAP     D2
	MOVE.L   D2,D0
	
empty:
	
	RTS
}

#else

rect_size_t rect_size( const Rect& rect )
{
	typedef unsigned short UInt16;
	
	const mac::types::Rect& r = *(const mac::types::Rect*) &rect;
	
	if ( r.bottom <= r.top  ||  r.right <= r.left )
	{
		return 0;
	}
	
	return   (UInt16) (r.bottom - r.top) << 16
	       | (UInt16) (r.right - r.left);
}

#endif

}
}

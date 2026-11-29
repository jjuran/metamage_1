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

rect_size_t rect_size( const Rect& rect )
{
	typedef unsigned short UInt16;
	
	const mac::types::Rect& r = *(const mac::types::Rect*) &rect;
	
	if ( r.bottom <= r.top  ||  r.right <= r.left )
	{
		return 0;
	}
	
	return   ((UInt16) r.bottom - r.top) << 16
	       | ((UInt16) r.right - r.left);
}

}
}

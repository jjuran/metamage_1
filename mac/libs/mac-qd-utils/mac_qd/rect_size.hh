/*
	rect_size.hh
	------------
*/

#ifndef MACQD_RECTSIZE_HH
#define MACQD_RECTSIZE_HH


struct Rect;


namespace mac {
namespace qd  {
	
	typedef long rect_size_t;
	
	rect_size_t rect_size( const Rect& rect );
	
	inline
	rect_size_t rect_size( const Rect* rect )
	{
		return rect_size( *rect );
	}
	
	inline
	unsigned short rect_width( rect_size_t size )
	{
		return size;
	}
	
	inline
	short rect_height( rect_size_t size )
	{
		return size >> 16;
	}
	
}
}

#endif

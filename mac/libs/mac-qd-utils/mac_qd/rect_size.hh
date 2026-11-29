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
	
#ifdef __MC68K__
	#pragma parameter rect_size( __A0 )
#endif
	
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

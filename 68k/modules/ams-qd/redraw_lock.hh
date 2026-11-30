/*
	redraw_lock.hh
	--------------
*/

#ifndef REDRAWLOCK_HH
#define REDRAWLOCK_HH

// iota
#include "iota/class.hh"


struct BitMap;
struct Rect;


class redraw_lock
{
	NON_COPYABLE( redraw_lock )
	NO_NEW_DELETE
	
	private:
		bool locked;
	
	public:
		redraw_lock( const BitMap& bitmap, const Rect& workArea );
		
		~redraw_lock();
};

#endif

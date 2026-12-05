/*
	raster_lock.hh
	--------------
*/

#ifndef RASTERLOCK_HH
#define RASTERLOCK_HH

// iota
#include "iota/class.hh"

// ams-common
#include "cursor_jump.hh"
#include "screen_lock.hh"


void JShieldCursor_CrsrPin();

class raster_lock
{
	NON_COPYABLE( raster_lock )
	NO_NEW_DELETE
	
	public:
		raster_lock()
		{
			lock_screen();
			
			JShieldCursor_CrsrPin();
		}
		
		~raster_lock()
		{
			JShowCursor();
			
			unlock_screen();
		}
};

#endif

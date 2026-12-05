/*
	redraw_lock.cc
	--------------
*/

#include "redraw_lock.hh"

// Mac OS
#ifndef __QUICKDRAW__
#include <Quickdraw.h>
#endif

// ams-common
#include "cursor_jump.hh"
#include "screen_lock.hh"


char* ScrnBase : 0x0824;
Rect  CrsrPin  : 0x0834;


static inline
bool onscreen( const BitMap& bitmap )
{
	return bitmap.baseAddr == ScrnBase;
}

redraw_lock::redraw_lock( const BitMap& bitmap, const Rect& workArea )
:
	locked( onscreen( bitmap ) )
{
	if ( locked )
	{
		lock_screen();
		
		JShieldCursor( &workArea, *(const Point*) &bitmap.bounds );
	}
}

redraw_lock::redraw_lock( const BitMap& bits1, const Rect& rect1,
                          const BitMap& bits2, const Rect& rect2 )
:
	locked( onscreen( bits1 )  ||  onscreen( bits2 ) )
{
	if ( locked )
	{
		lock_screen();
		
		if ( ! onscreen( bits2 ) )
		{
			// Blitting to screen
			
			JShieldCursor( &rect1, *(const Point*) &bits1.bounds );
		}
		else if ( ! onscreen( bits1 ) )
		{
			// Blitting from screen
			
			JShieldCursor( &rect2, *(const Point*) &bits2.bounds );
		}
		else
		{
			// Blitting within screen
			
			Point no_offset = {};
			
			JShieldCursor( &CrsrPin, no_offset );
		}
	}
}

redraw_lock::~redraw_lock()
{
	if ( locked )
	{
		JShowCursor();
		
		unlock_screen();
	}
}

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

redraw_lock::~redraw_lock()
{
	if ( locked )
	{
		JShowCursor();
		
		unlock_screen();
	}
}

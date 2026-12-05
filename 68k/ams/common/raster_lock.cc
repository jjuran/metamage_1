/*
	raster_lock.cc
	--------------
*/

#include "raster_lock.hh"

// ams-common
#include "cursor_jump.hh"
#include "screen_lock.hh"


Rect CrsrPin : 0x0834;

static inline
asm
void JShieldCursor_CrsrPin()
{
	PEA      CrsrPin
	CLR.L    -(SP)
	MOVEA.L  JShieldCursor,A0
	JSR      (A0)
}

raster_lock::raster_lock( bool cursor, bool screen )
:
	cursor_locked( cursor ),
	screen_locked( screen )
{
	if ( screen )
	{
		lock_screen();
	}
	
	if ( cursor )
	{
		JShieldCursor_CrsrPin();
	}
}

raster_lock::~raster_lock()
{
	if ( cursor_locked )
	{
		JShowCursor();
	}
	
	if ( screen_locked )
	{
		unlock_screen();
	}
}

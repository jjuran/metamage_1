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

raster_lock::raster_lock()
{
	lock_screen();
	
	JShieldCursor_CrsrPin();
}

raster_lock::~raster_lock()
{
	JShowCursor();
	
	unlock_screen();
}

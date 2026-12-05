/*
	raster_lock.cc
	--------------
*/

#include "raster_lock.hh"


Rect CrsrPin : 0x0834;

asm
void JShieldCursor_CrsrPin()
{
	PEA      CrsrPin
	CLR.L    -(SP)
	MOVEA.L  JShieldCursor,A0
	JSR      (A0)
	RTS
}

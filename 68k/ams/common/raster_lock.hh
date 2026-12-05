/*
	raster_lock.hh
	--------------
*/

#ifndef RASTERLOCK_HH
#define RASTERLOCK_HH

// iota
#include "iota/class.hh"


class raster_lock
{
	NON_COPYABLE( raster_lock )
	NO_NEW_DELETE
	
	public:
		raster_lock();
		
		~raster_lock();
};

#endif

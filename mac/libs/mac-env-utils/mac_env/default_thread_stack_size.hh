/*
	default_thread_stack_size.hh
	----------------------------
*/

#ifndef MACENV_DEFAULTTHREADSTACKSIZE_HH
#define MACENV_DEFAULTTHREADSTACKSIZE_HH

// Mac OS X
#ifdef __APPLE__
#include <CoreServices/CoreServices.h>
#endif

// Mac OS
#ifndef __THREADS__
#include <Threads.h>
#endif

// mac-env-utils
#include "mac_env/has/ThreadManager.hh"


namespace mac {
namespace env {
	
	inline
	long default_thread_stack_size()
	{
		using mac::env::has_broken_GetDefaultThreadStackSize;
		
		::Size size = 0;
		
		/*
			In Mac OS X 10.2, GetDefaultThreadStackSize() emits console
			log noise and returns an error, so just don't call it at all.
		*/
		
		if ( ! has_broken_GetDefaultThreadStackSize() )
		{
			GetDefaultThreadStackSize( kCooperativeThread, &size );
		}
		
		return size;
	}
	
}
}

#endif

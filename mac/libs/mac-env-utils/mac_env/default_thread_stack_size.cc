/*
	default_thread_stack_size.hh
	----------------------------
*/

#include "mac_env/default_thread_stack_size.hh"

// Mac OS X
#ifdef __APPLE__
#include <CoreServices/CoreServices.h>
#endif

// Mac OS
#ifndef __THREADS__
#include <Threads.h>
#endif


namespace mac {
namespace env {
	
	long default_thread_stack_size()
	{
		::Size size = 0;
		
		// Jaguar returns paramErr
		OSStatus err = ::GetDefaultThreadStackSize( kCooperativeThread, &size );
		
		return size;
	}
	
}
}

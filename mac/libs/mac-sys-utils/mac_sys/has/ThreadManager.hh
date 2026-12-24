/*
	ThreadManager.hh
	----------------
*/

#ifndef MACSYS_HAS_THREADMANAGER_HH
#define MACSYS_HAS_THREADMANAGER_HH

// Mac OS
#ifndef __TARGETCONDITIONALS__
#include <TargetConditionals.h>
#endif

// mac-glue-utils
#include "mac_glue/Gestalt.hh"


#define mac_sys_LOWMEM( addr, type )  (*(type*) (addr))

#define mac_sys_SysVersion  mac_sys_LOWMEM( 0x015A, short )


namespace mac {
namespace sys {
	
	inline
	bool has_ThreadManager()
	{
		using mac::glue::gestalt;
		
		enum
		{
			gestaltThreadMgrAttr = 'thds',
		};
		
		return (! TARGET_CPU_68K       ||  mac_sys_SysVersion >= 0x0700   )  &&
		       (TARGET_API_MAC_CARBON  ||  gestalt( gestaltThreadMgrAttr ));
	}
	
}
}

#endif

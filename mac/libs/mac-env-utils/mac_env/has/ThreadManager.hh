/*
	ThreadManager.hh
	----------------
*/

#ifndef MACENV_HAS_THREADMANAGER_HH
#define MACENV_HAS_THREADMANAGER_HH

// Mac OS
#ifndef __TARGETCONDITIONALS__
#include <TargetConditionals.h>
#endif

// mac-glue-utils
#include "mac_glue/Gestalt.hh"


#define mac_env_LOWMEM( addr, type )  (*(type*) (addr))

#define mac_env_SysVersion  mac_env_LOWMEM( 0x015A, short )


namespace mac {
namespace env {
	
	inline
	bool has_ThreadManager()
	{
		using mac::glue::gestalt;
		
		enum
		{
			gestaltThreadMgrAttr = 'thds',
		};
		
		return (! TARGET_CPU_68K       ||  mac_env_SysVersion >= 0x0700   )  &&
		       (TARGET_API_MAC_CARBON  ||  gestalt( gestaltThreadMgrAttr ));
	}
	
}
}

#endif

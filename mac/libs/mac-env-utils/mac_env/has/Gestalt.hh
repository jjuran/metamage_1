/*
	Gestalt.hh
	----------
*/

#ifndef MACENV_HAS_GESTALT_HH
#define MACENV_HAS_GESTALT_HH

// Mac OS
#ifndef __TARGETCONDITIONALS__
#include <TargetConditionals.h>
#endif


#define mac_env_LOWMEM( addr, type )  (*(type*) (addr))

#define mac_env_SysVersion  mac_env_LOWMEM( 0x015A, short )


namespace mac {
namespace env {

inline
bool has_Gestalt()
{
	return ! TARGET_CPU_68K  ||  mac_env_SysVersion >= 0x0604;
}

}
}

#endif

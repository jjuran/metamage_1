/*
	v68k.hh
	-------
*/

#ifndef MACENV_HAS_V68K_HH
#define MACENV_HAS_V68K_HH

// Mac OS
#ifndef __CONDITIONALMACROS__
#include <ConditionalMacros.h>
#endif


#define LOWMEM( addr, type )  (*(type*) (addr))

#define SonyVars  LOWMEM( 0x0134, UInt32 )


namespace mac {
namespace env {
	
	inline
	bool has_v68k()
	{
		return TARGET_CPU_68K  &&  SonyVars == 'v68k';
	}
	
}
}

#endif

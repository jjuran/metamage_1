/*
	base64_encode.hh
	----------------
*/

#ifndef VXOSTRING_LIB_BASE64ENCODE_HH
#define VXOSTRING_LIB_BASE64ENCODE_HH

// vxo
#include "vxo/box.hh"


namespace vxo
{
	
	Box base64_encode( const char* data, size_t size );
	
	template < class Data >
	inline
	Box base64_encode( const Data& s )
	{
		return base64_encode( get_string_data( s ), get_string_size( s ) );
	}
	
}

#endif

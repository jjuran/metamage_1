/*
	base64_encode.cc
	----------------
*/

#include "vxo-string/lib/base64_encode.hh"

// vxo
#include "vxo/error.hh"

// vxo-string
#include "vxo-string/string.hh"


#pragma exceptions off


#define B64 "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/="


namespace vxo
{

Box base64_encode( const char* data, size_t size )
{
	size_t n_encoded_units = (size + 2) / 3;
	size_t n_encoded_bytes = n_encoded_units * 4;
	
	plus::string result;
	
	char* p = result.reset_nothrow( n_encoded_bytes );
	
	if ( p == NULL )
	{
		return Error( out_of_memory );
	}
	
	size_t n = size;
	
	for ( ;  n > 2;  n -= 3 )
	{
		uint8_t a = *data++;
		uint8_t b = *data++;
		uint8_t c = *data++;
		
		uint32_t unit = a << 16 | b << 8 | c;
		
		c = unit & 0x3f;  unit >>= 6;
		b = unit & 0x3f;  unit >>= 6;
		a = unit & 0x3f;  unit >>= 6;
		
		*p++ = B64[ unit ];
		*p++ = B64[ a ];
		*p++ = B64[ b ];
		*p++ = B64[ c ];
	}
	
	if ( n > 0 )
	{
		uint8_t a = *data++;
		uint8_t b = (a & 0x03) << 4;
		uint8_t c = 64;
		uint8_t d = 64;
		
		a >>= 2;
		
		if ( n > 1 )
		{
			c = *data++;
			
			b |= c >> 4;
			
			c = (c & 0x0f) << 2;
		}
		
		*p++ = B64[ a ];
		*p++ = B64[ b ];
		*p++ = B64[ c ];
		*p++ = B64[ d ];
	}
	
	return String( result );
}

}

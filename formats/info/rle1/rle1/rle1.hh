/*
	rle1.hh
	-------
*/

#ifndef RLE1_RLE1_HH
#define RLE1_RLE1_HH

// Standard
#include <stdint.h>

// iota
#include "iota/endian.hh"


namespace rle1
{
	
	typedef iota::big_endian_conversion< uint16_t >::type U_16;
	typedef iota::big_endian_conversion< uint32_t >::type U_32;
	
	const uint32_t signature = iota::big_u32( ( 'R' << 24) |
	                                          ( 'L' << 16) |
	                                          (0xE1 <<  8) );
	
	struct header
	{
		uint32_t magic_num;
		U_32     data_size;  // byte size of data, excluding the header
		
		uint16_t reserved;
		
		uint8_t flags;  // none defined yet
		uint8_t align;  // see below
		
		U_16 width;
		U_16 height;
	};
	
	/*
		The physical pixel length of a row is the
		width rounded up to a multiple of 2^align.
	*/
	
	uint16_t valid_rowpix( const header& h, uint32_t full_size );
	
}

#endif

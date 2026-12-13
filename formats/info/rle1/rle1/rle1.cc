/*
	rle1.cc
	-------
*/

#include "rle1/rle1.hh"


namespace rle1
{

uint16_t valid_rowpix( const header& h, uint32_t full_size )
{
	if ( full_size < sizeof h )
	{
		return 0;
	}
	
	const uint32_t max_data_size = full_size - sizeof h;
	
	const int16_t align  = h.align;
	const int16_t width  = h.width;
	const int16_t height = h.height;
	
	const int16_t mask = (1 << (align & 0x7)) - 1;
	
	const uint16_t rowpix = (width + mask) & ~mask;
	
	bool ok = h.magic_num == rle1::signature  &&
	          align  < 8                      &&
	          width  > 0                      &&
	          height > 0                      &&
	          h.data_size <= max_data_size;
	
	return ok ? rowpix : 0;
}

}

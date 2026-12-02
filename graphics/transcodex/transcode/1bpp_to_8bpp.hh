/*
	transcode/1bpp_to_8bpp.hh
	-------------------------
*/

#ifndef TRANSCODE_1BPPTO8BPP_HH
#define TRANSCODE_1BPPTO8BPP_HH


namespace transcode
{
	
	typedef unsigned char Byte;
	
	
	void _8x_1bpp_to_8bpp( const Byte* src, Byte* dst, long n, Byte z, Byte o );
	
	inline
	void _8x_1bpp_to_8bpp( const void* src, void* dst, long n, Byte z, Byte o )
	{
		_8x_1bpp_to_8bpp( (const Byte*) src, (Byte*) dst, n, z, o );
	}
	
}

#endif

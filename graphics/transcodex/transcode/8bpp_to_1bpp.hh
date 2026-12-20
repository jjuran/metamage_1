/*
	transcode/8bpp_to_1bpp.hh
	-------------------------
*/

#ifndef TRANSCODE_8BPPTO1BPP_HH
#define TRANSCODE_8BPPTO1BPP_HH


namespace transcode
{
	
	typedef unsigned char Byte;
	
	
#ifdef __MC68K__
	
	#pragma parameter _8bpp_to_8x_1bpp( __A0, __A1, __D0 )
	
#endif
	
	void _8bpp_to_8x_1bpp( const Byte* src, Byte* dst, long n );
	
	inline
	void _8bpp_to_8x_1bpp( const void* src, void* dst, long n )
	{
		_8bpp_to_8x_1bpp( (const Byte*) src, (Byte*) dst, n );
	}
	
}

#endif

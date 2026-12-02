/*
	transcode/1bpp_to_8bpp.hh
	-------------------------
*/

#ifndef TRANSCODE_1BPPTO8BPP_HH
#define TRANSCODE_1BPPTO8BPP_HH


namespace transcode
{
	
	typedef unsigned char Byte;
	
	
	extern const Byte straight_1_to_8[ 2 ];
	extern const Byte inverted_1_to_8[ 2 ];
	
	void _8x_1bpp_to_8bpp( const Byte* src, Byte* dst, long n, const Byte* t );
	
	inline
	void _8x_1bpp_to_8bpp( const void* src, void* dst, long n, const void* t )
	{
		_8x_1bpp_to_8bpp( (const Byte*) src, (Byte*) dst, n, (const Byte*) t );
	}
	
}

#endif

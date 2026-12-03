/*
	transcode/4bpp_to_8bpp.hh
	-------------------------
*/

#ifndef TRANSCODE_4BPPTO8BPP_HH
#define TRANSCODE_4BPPTO8BPP_HH


namespace transcode
{
	
	typedef unsigned char Byte;
	
	
	extern const Byte straight_4_to_8[ 16 ];
	extern const Byte inverted_4_to_8[ 16 ];
	
	void _2x_4bpp_to_8bpp( const Byte* src, Byte* dst, long n, const Byte* t );
	
	inline
	void _2x_4bpp_to_8bpp( const void* src, void* dst, long n, const void* t )
	{
		_2x_4bpp_to_8bpp( (const Byte*) src, (Byte*) dst, n, (const Byte*) t );
	}
	
}

#endif

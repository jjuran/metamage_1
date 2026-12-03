/*
	transcode/2bpp_to_8bpp.hh
	-------------------------
*/

#ifndef TRANSCODE_2BPPTO8BPP_HH
#define TRANSCODE_2BPPTO8BPP_HH


namespace transcode
{
	
	typedef unsigned char Byte;
	
	
	extern const Byte straight_2_to_8[ 4 ];
	extern const Byte inverted_2_to_8[ 4 ];
	
	void _4x_2bpp_to_8bpp( const Byte* src, Byte* dst, long n, const Byte* t );
	
	inline
	void _4x_2bpp_to_8bpp( const void* src, void* dst, long n, const void* t )
	{
		_4x_2bpp_to_8bpp( (const Byte*) src, (Byte*) dst, n, (const Byte*) t );
	}
	
}

#endif

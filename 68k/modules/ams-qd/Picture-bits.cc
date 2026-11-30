/*
	Picture-bits.cc
	---------------
*/

#include "Picture-bits.hh"

// Mac OS
#ifndef __QUICKDRAW__
#include <Quickdraw.h>
#endif

// Standard C
#include <stdlib.h>  // for alloca()

// mac-glue-utils
#include "mac_glue/Memory.hh"

// mac-qd-utils
#include "mac_qd/rect_size.hh"

// log-of-war
#include "logofwar/report.hh"

// quickdraw
#include "qd/pack_bits.hh"

// ams-common
#include "callouts.hh"
#include "math.hh"
#include "redraw_lock.hh"

// ams-qd
#include "palette.hh"
#include "Pictures-common.hh"
#include "transcode.hh"


#pragma exceptions off


short MemErr : 0x0220;

static inline
int rowBytes_from_bitwidth( int bits )
{
	return (bits + 15) / 16u * 2;
}

struct Picture_PixMap
{
//	short rowBytes;
//	Rect  bounds;
	short pmVersion;
	short packType;
	long  packSize;
	Fixed hRes;
	Fixed vRes;
	short pixelType;
	short pixelSize;
	short cmpCount;
	short cmpSize;
};

const Byte* draw_bits( const Byte* p, bool has_region )
{
	Picture_PixMap pixmap;
	
	BitMap bitmap;
	
	Byte polarized_palette[ 256 ];
	
	short rowBytes = read_word( p );
	
	bitmap.bounds = read_Rect( p );
	
	const bool color = rowBytes < 0;
	
	if ( color )
	{
		rowBytes &= 0x3FFF;
		
		fast_memcpy( &pixmap, p, sizeof (Picture_PixMap) );
		
		p += sizeof (Picture_PixMap) + 18;  // 24 + 18 = 42
		
		UInt16 n_colors = read_word( p ) + 1;
		
		const ColorSpec* color_palette = (const ColorSpec*) p;
		
		polarize_palette( color_palette, n_colors, polarized_palette );
		
		p += 8 * n_colors;
	}
	
	bitmap.rowBytes = rowBytes;
	
	Rect srcRect = read_Rect( p );
	Rect dstRect = read_Rect( p );
	
	const short mode = read_word( p );
	
	if ( has_region )
	{
		short rgnSize = read_word( p );
		
		WARNING = "DrawPicture:  Ignoring bits region of size ", rgnSize;
		
		p += rgnSize - sizeof rgnSize;
	}
	
	short n_rows = bitmap.bounds.bottom - bitmap.bounds.top;
	
	if ( rowBytes < 8 )
	{
		bitmap.baseAddr = (Ptr) p;
		
		p += rowBytes * n_rows;
		
		StdBits( &bitmap, &srcRect, &dstRect, mode, NULL );
		
		return p;
	}
	
	bitmap.bounds.top    = 0;
	bitmap.bounds.bottom = 1;
	
	srcRect.top    = 0;
	srcRect.bottom = 1;
	
	dstRect.bottom = dstRect.top;
	
	UInt8* buffer = (UInt8*) alloca( rowBytes );
	
	bitmap.baseAddr = (Ptr) buffer;
	
	const int increment = 1 + (rowBytes > 250);
	
	do
	{
		p += increment;  // skip count
		
		UInt8* dst = buffer;
		
		quickdraw::unpack_bits( p, dst, rowBytes );
		
		if ( color  &&  pixmap.pixelSize == 8 )
		{
			apply_palette( bitmap, polarized_palette );
			
			downsample_8_to_1( buffer, buffer, rowBytes );
		}
		
		++dstRect.bottom;
		
		StdBits( &bitmap, &srcRect, &dstRect, mode, NULL );
		
		++dstRect.top;
	}
	while ( --n_rows > 0 );
	
	return p;
}

struct PICT_bitmap_header
{
	uint8_t skip;
	// actual header starts here
	uint8_t opcode;
	short rowBytes;
	Rect bounds;
	Rect srcRect;
	Rect dstRect;
	short mode;
	
	/*
		Following the header:
		
		for each of $height rows:
			if rowBytes < 8:
				$rowBytes literal data bytes
			else if rowBytes <= 250:
				u8 count
				$count bytes of PackBits output
			else:
				u16 count
				$count bytes of PackBits output
	*/
};

enum
{
	true_header_size = sizeof (PICT_bitmap_header) - 1,
};

static inline
size_t adequate_pack_buffer_size( size_t size )
{
	/*
		  1 -  63: n + 1
		 64 - 127: n + 2
		128 - 191: n + 3
		192 - 255: n + 4
		...
	*/
	
	return 1 + size + size / 64u;
}

void save_bits_to_picture( Handle         picSave,
                           const BitMap*  srcBits,
                           const Rect*    srcRect,
                           const Rect*    dstRect,
                           short          mode,
                           MacRegion**    maskRgn )
{
	using mac::qd::rect_height;
	using mac::qd::rect_size;
	using mac::qd::rect_size_t;
	using mac::qd::rect_width;
	
	const rect_size_t srcSize = rect_size( srcRect );
	const rect_size_t dstSize = rect_size( dstRect );
	
	if ( srcSize != dstSize )
	{
		ERROR = "Ignoring blit with incongruent rects during Picture recording";
		return;
	}
	
	const UInt16 height = rect_height( srcSize );
	const UInt16 width  = rect_width ( srcSize );
	
	const short rowBytes = rowBytes_from_bitwidth( width );
	
	if ( rowBytes != srcBits->rowBytes )
	{
		ERROR = "Ignoring partial-row blit during Picture recording";
		return;
	}
	
	if ( rowBytes > 250 )
	{
		ERROR = "Ignoring extra-wide blit during Picture recording";
		return;
	}
	
	PICT_bitmap_header header;
	
	header.opcode   = 0x90;
	header.rowBytes = rowBytes;
	header.bounds   = srcBits->bounds;
	header.srcRect  = *srcRect;
	header.dstRect  = *dstRect;
	header.mode     = mode;
	
	Size data_size = mulu_w( height, rowBytes );
	
	const bool loose = rowBytes < 8;
	
	if ( ! loose )
	{
		data_size = adequate_pack_buffer_size( data_size );
	}
	
	Size size = mac::glue::GetHandleSize_raw( picSave );
	
	SetHandleSize( picSave, size + true_header_size + data_size );
	
	if ( MemErr )
	{
		return;
	}
	
	SetHandleSize( picSave, size );
	
	PtrAndHand( &header.opcode, picSave, true_header_size );
	
	Ptr src = srcBits->baseAddr - srcBits->rowBytes * srcBits->bounds.top;
	
	if ( loose )
	{
		/*
			This can't possibly be the screen (since rowBytes < 8),
			so we don't need a cursor-hiding raster lock.
		*/
		
		PtrAndHand( src, picSave, data_size );
		
		return;
	}
	
	picSave[0][ size ] = 0x98;
	
	redraw_lock lock( *srcBits, *srcRect );
	
	Str255 buffer;
	
	Ptr start = (Ptr) buffer + 1;
	
	for ( int i = 0;  i < height;  ++i )
	{
		Ptr dst = start;
		
		PackBits( &src, &dst, rowBytes );
		
		short count = dst - start;
		
		buffer[ 0 ] = count++;
		
		PtrAndHand( buffer, picSave, count );
	}
}

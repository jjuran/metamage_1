/*
	StdBits.cc
	----------
*/

#include "StdBits.hh"

// Mac OS
#ifndef __QUICKDRAW__
#include <Quickdraw.h>
#endif

// mac-qd-utils
#include "mac_qd/rect_size.hh"

// ams-common
#include "callouts.hh"
#include "math.hh"
#include "QDGlobals.hh"
#include "redraw_lock.hh"
#include "scoped_zone.hh"

// ams-qd
#include "blit.hh"
#include "draw.hh"
#include "Picture-bits.hh"
#include "stretch.hh"


#pragma exceptions off


pascal void StdBits_patch( const BitMap*  srcBits,
                           const Rect*    srcRect,
                           const Rect*    dstRect,
                           short          mode,
                           RgnHandle      maskRgn )
{
	using mac::qd::rect_height;
	using mac::qd::rect_size;
	using mac::qd::rect_size_t;
	using mac::qd::rect_width;
	
	rect_size_t srcSize = rect_size( srcRect );
	rect_size_t dstSize = rect_size( dstRect );
	
	if ( srcSize <= 0  ||  dstSize <= 0 )
	{
		return;
	}
	
	const GrafPort& port = *get_thePort();
	
	/*
		If we're drawing against a non-white background, swap Or and Bic.
		
		The low bit is clear for white and set for all non-white colors;
		srcOr and srcBic are 1 and 3 respectively.  So if the low bit of
		the port's bkColor and the low bit of the mode are both set,
		then we need to toggle bit 2 of the mode.
	*/
	
	short inverse_masking = (short) port.bkColor & mode & 0x1;
	
	mode ^= inverse_masking << 1;
	
	if ( Handle h = port.picSave )
	{
		save_bits_to_picture( h, srcBits, srcRect, dstRect, mode, maskRgn );
	}
	
	if ( port.pnVis < 0 )
	{
		return;
	}
	
	const bool congruent  = dstSize == srcSize;
	const bool stretching = ! congruent;
	
	static RgnHandle clipRgn = (scoped_zone(), NewRgn());
	
	BitMap stretched_bits;
	
	if ( stretching )
	{
		static Handle buffer = (scoped_zone(), NewHandle( 0 ));
		
		const UInt16 dstWidth  = rect_width ( dstSize );
		const UInt16 dstHeight = rect_height( dstSize );
		
		const short rowBytes = (dstWidth + 15) / 16u * 2;
		
		Size size = mulu_w( rowBytes, dstHeight );
		
		SetHandleSize( buffer, size );
		
		fast_memset( *buffer, '\0', size );
		
		const Rect bounds = { 0, 0, dstHeight, dstWidth };
		
		stretched_bits.baseAddr = *buffer;  // no locking needed yet
		stretched_bits.rowBytes = rowBytes;
		stretched_bits.bounds   = bounds;
		
		stretch_bits( *srcBits, stretched_bits, *srcRect, bounds );
		
		srcBits = &stretched_bits;
		srcRect = &stretched_bits.bounds;
	}
	
	Rect clippedSrcRect = *srcRect;
	Rect clippedDstRect = *dstRect;
	
	SectRect( &srcBits->bounds, &clippedSrcRect, &clippedSrcRect );
	
	clippedDstRect.top  += clippedSrcRect.top  - srcRect->top;
	clippedDstRect.left += clippedSrcRect.left - srcRect->left;
	
	clippedDstRect.right  += clippedSrcRect.right  - srcRect->right;
	clippedDstRect.bottom += clippedSrcRect.bottom - srcRect->bottom;
	
	srcRect = &clippedSrcRect;
	dstRect = &clippedDstRect;
	
	get_refined_clip_region( port, *dstRect, clipRgn );
	
	if ( maskRgn )
	{
		SectRgn( maskRgn, clipRgn, clipRgn );
	}
	
	const bool clipping_to_rect = clipRgn[0]->rgnSize <= sizeof (MacRegion);
	
	const Rect clipRect = clipRgn[0]->rgnBBox;
	
	dstSize = rect_size( clipRect );
	
	if ( dstSize <= 0 )
	{
		return;
	}
	
	UInt16 n_rows = rect_height( dstSize );
	UInt16 width  = rect_width ( dstSize );
	
	const BitMap* const dstBits = &port.portBits;
	
	redraw_lock dst_lock( *dstBits, *dstRect );
	redraw_lock src_lock( *srcBits, *srcRect );
	
	const uint16_t clippedTop  = clipRect.top  - dstRect->top;
	const uint16_t clippedLeft = clipRect.left - dstRect->left;
	
	const short srcTop = srcRect->top + clippedTop - srcBits->bounds.top;
	const short dstTop = dstRect->top + clippedTop - dstBits->bounds.top;
	
	const short srcLeft = srcRect->left + clippedLeft - srcBits->bounds.left;
	const short dstLeft = dstRect->left + clippedLeft - dstBits->bounds.left;
	
	short srcRowBytes = srcBits->rowBytes;
	short dstRowBytes = dstBits->rowBytes;
	
	Ptr src = srcBits->baseAddr;
	Ptr dst = dstBits->baseAddr;
	
	src += mulu_w( srcTop, srcRowBytes );
	dst += mulu_w( dstTop, dstRowBytes );
	
	src += srcLeft / 8u;
	dst += dstLeft / 8u;
	
	const short srcSkip = srcLeft & 0x7;
	const short dstSkip = dstLeft & 0x7;
	
	bool buffering = false;
	
	if ( srcSkip != dstSkip )
	{
		buffering = true;
	}
	else if ( const bool same_bitmap = srcBits->baseAddr == dstBits->baseAddr )
	{
		// Overlapping graphics
		
		buffering = dstTop  < srcTop  + n_rows  &&
		            srcTop  < dstTop  + n_rows  &&
		            dstLeft < srcLeft + width   &&
		            srcLeft < dstLeft + width;
	}
	
	BitMap buffered_bits;
	Rect   buffered_bits_rect;
	
	if ( buffering )
	{
		static Handle buffer = (scoped_zone(), NewHandle( 0 ));
		
		const int tmpRowBytes = width / 16u * 2 + 4;  // include a 2-byte margin
		
		Size size = mulu_w( tmpRowBytes, n_rows );
		
		SetHandleSize( buffer, size );
		
		Ptr tmp = *buffer;
		
		fast_memset( tmp, '\0', size );
		
		int skip_delta = srcSkip - dstSkip;
		
		Ptr tmp1 = tmp + (skip_delta < 0);
		
		int readable_src_row_bytes = srcRowBytes - srcLeft / 8u;
		
		int blit_width = tmpRowBytes - 1;
		
		if ( blit_width > readable_src_row_bytes )
		{
			blit_width = readable_src_row_bytes;
		}
		
		blit_bytes( src, srcRowBytes, tmp1, tmpRowBytes, blit_width, n_rows );
		
		fast_lshift( tmp, size, skip_delta & 0x7 );
		
		src         = tmp;
		srcRowBytes = tmpRowBytes;
		
		const Rect bounds = { 0, 0, n_rows, width };
		
		buffered_bits_rect = bounds;
		
		OffsetRect( &buffered_bits_rect, dstSkip - clippedLeft, -clippedTop );
		
		buffered_bits.baseAddr = tmp;  // no locking needed yet
		buffered_bits.rowBytes = tmpRowBytes;
		buffered_bits.bounds   = bounds;
		
		srcBits = &buffered_bits;
		srcRect = &buffered_bits_rect;
	}
	
	if ( clipping_to_rect )
	{
		blit_sector( src,
		             srcRowBytes,
		             dst,
		             dstRowBytes,
		             n_rows,
		             dstSkip,
		             width,
		             mode );
	}
	else
	{
		{
			blit_masked_bits( *srcBits,
			                  *dstBits,
			                  dstRect->left - srcRect->left,
			                  dstRect->top  - srcRect->top,
			                  mode,
			                  clipRgn );
		}
	}
}

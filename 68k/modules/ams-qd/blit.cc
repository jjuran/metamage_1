/*
	blit.cc
	-------
*/

#include "blit.hh"

// Mac OS
#ifndef __QUICKDRAW__
#include <Quickdraw.h>
#endif

// quickdraw
#include "qd/region_iterator.hh"

// ams-common
#include "callouts.hh"
#include "math.hh"

// ams-qd
#include "draw.hh"
#include "segments_box.hh"


typedef unsigned char Byte;

Ptr shift_bits( BitMap*  tmpBits,
                Ptr      src,
                short    srcRowBytes,
                Handle   tmpBuffer,
                short    srcLeft,
                short    dstLeft )
{
	short tmpRowBytes = tmpBits->rowBytes;
	short n_rows      = tmpBits->bounds.bottom;
	
	Size size = mulu_w( tmpRowBytes, n_rows );
	
	SetHandleSize( tmpBuffer, size );
	
	Ptr tmp = *tmpBuffer;
	
	fast_memset( tmp, '\0', size );
	
	const short srcSkip = srcLeft & 0x7;
	const short dstSkip = dstLeft & 0x7;
	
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
	
	tmpBits->baseAddr = tmp;  // no locking needed yet
//	tmpBits->rowBytes = tmpRowBytes;
	
	tmpBits->bounds.top  = 0;
	tmpBits->bounds.left = 0;
//	tmpBits->bounds.bottom = n_rows;
	tmpBits->bounds.right  = blit_width * 8;
	
	return tmp;
}

void blit_sector( Ptr    src,
                  short  src_stride,
                  Ptr    dst,
                  short  dst_stride,
                  short  height,
                  short  n_pixels_skipped,
                  int    n_pixels_drawn,
                  short  transfer_mode_AND_0x07 )
{
	if ( n_pixels_skipped )
	{
		Byte mask = (1 << (8 - n_pixels_skipped)) - 1;
		
		n_pixels_drawn -= 8 - n_pixels_skipped;
		
		if ( n_pixels_drawn < 0 )
		{
			n_pixels_skipped = -n_pixels_drawn;
			
			mask &= -(1 << n_pixels_skipped);
		}
		
		blit_masked_column( src, src_stride,
		                    dst, dst_stride,
		                    height,
		                    mask,
		                    transfer_mode_AND_0x07 );
		
		++src;
		++dst;
	}
	
	if ( n_pixels_drawn > 0 )
	{
		if ( short n_bytes = n_pixels_drawn / 8u )
		{
			blit_bytes( src, src_stride,
			            dst, dst_stride,
			            n_bytes,
			            height,
			            transfer_mode_AND_0x07 );
			
			src += n_bytes;
			dst += n_bytes;
		}
		
		n_pixels_drawn &= 0x7;
		
		if ( n_pixels_drawn > 0 )
		{
			n_pixels_skipped = 8 - n_pixels_drawn;
			
			const Byte mask = -(1 << n_pixels_skipped);
			
			blit_masked_column( src, src_stride,
			                    dst, dst_stride,
			                    height,
			                    mask,
			                    transfer_mode_AND_0x07 );
		}
	}
}

void blit_masked_bits( const BitMap&  srcBits,
                       const BitMap&  dstBits,
                       short          dh,
                       short          dv,
                       short          mode,
                       RgnHandle      maskRgn )
{
	const short srcVOffset = srcBits.bounds.top  + dv;
	const short srcHOffset = srcBits.bounds.left + dh;
	
	const short dstVOffset = dstBits.bounds.top;
	const short dstHOffset = dstBits.bounds.left;
	
	const short* extent = (short*) (*maskRgn + 1);
	
	segments_box segments( maskRgn[0]->rgnSize );
	
	quickdraw::region_iterator it( segments, extent );
	
	while ( const quickdraw::region_band* band = it.next() )
	{
		const short v0 = band->v0;
		const short v1 = band->v1;
		
		Ptr p = srcBits.baseAddr + mulu_w( srcBits.rowBytes, v0 - srcVOffset );
		Ptr q = dstBits.baseAddr + mulu_w( dstBits.rowBytes, v0 - dstVOffset );
		
		short height = v1 - v0;
		
		const short* it  = band->h_begin;
		const short* end = band->h_end;
		
		while ( it < end )
		{
			const short h0 = *it++;
			const short h1 = *it++;
			
			Ptr src = p + (h0 - srcHOffset) / 8u;
			Ptr dst = q + (h0 - dstHOffset) / 8u;
			
			const short n_dst_pixels_skipped = h0 - dstHOffset & 7;
			const short n_pixels_drawn       = h1 - h0;
			
			blit_sector( src,
			             srcBits.rowBytes,
			             dst,
			             dstBits.rowBytes,
			             height,
			             n_dst_pixels_skipped,
			             n_pixels_drawn,
			             mode );
		}
	}
}

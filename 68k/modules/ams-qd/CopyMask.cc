/*
	CopyMask.cc
	-----------
*/

#include "CopyMask.hh"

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


#pragma exceptions off


pascal void CopyMask_patch( const BitMap*  srcBits,
                            const BitMap*  maskBits,
                            const BitMap*  dstBits,
                            const Rect*    srcRect,
                            const Rect*    maskRect,
                            const Rect*    dstRect )
{
	using mac::qd::rect_height;
	using mac::qd::rect_size;
	using mac::qd::rect_size_t;
	using mac::qd::rect_width;
	
	rect_size_t srcSize  = rect_size( srcRect  );
	rect_size_t maskSize = rect_size( maskRect );
	rect_size_t dstSize  = rect_size( dstRect  );
	
	if ( srcSize != maskSize  ||  srcSize != dstSize  ||  dstSize <= 0 )
	{
		return;
	}
	
	short pTop = srcRect->top  - srcBits->bounds.top;
	short qTop = maskRect->top - maskBits->bounds.top;
	short rTop = dstRect->top  - dstBits->bounds.top;
	
	short pLeft = srcRect->left  - srcBits->bounds.left;
	short qLeft = maskRect->left - maskBits->bounds.left;
	short rLeft = dstRect->left  - dstBits->bounds.left;
	
	UInt16 clippedTop  = 0;
	UInt16 clippedLeft = 0;
	
	RgnHandle clipRgn = NULL;
	
	const GrafPort& port = *get_thePort();
	
	if ( dstBits == &port.portBits )
	{
		static RgnHandle clip_region = (scoped_zone(), NewRgn());
		
		get_refined_clip_region( port, *dstRect, clip_region );
		
		if ( clip_region[0]->rgnSize > sizeof (MacRegion) )
		{
			clipRgn = clip_region;
		}
		
		const Rect& clipRect = clip_region[0]->rgnBBox;
		
		dstSize = rect_size( clipRect );
		
		if ( dstSize <= 0 )
		{
			return;
		}
		
		clippedTop  = clipRect.top  - dstRect->top;
		clippedLeft = clipRect.left - dstRect->left;
		
		pTop += clippedTop;
		qTop += clippedTop;
		rTop += clippedTop;
		
		pLeft += clippedLeft;
		qLeft += clippedLeft;
		rLeft += clippedLeft;
	}
	
	UInt16 height = rect_height( dstSize );
	UInt16 width  = rect_width ( dstSize );
	
	BitMap pBits;
	BitMap qBits;
	
	const int tmpRowBytes = width / 16u * 2 + 4;  // include a 2-byte margin
	
	static Handle pTmp = (scoped_zone(), NewHandle( 0 ));
	static Handle qTmp = (scoped_zone(), NewHandle( 0 ));
	
	Ptr p = srcBits->baseAddr;
	
	short pRowBytes = srcBits->rowBytes;
	
	p += mulu_w( pTop, pRowBytes );
	p += pLeft / 8u;
	
	pBits.rowBytes      = tmpRowBytes;
	pBits.bounds.bottom = height;
	
	p = shift_bits( &pBits, p, pRowBytes, pTmp, pLeft, rLeft );
	
	Ptr q = maskBits->baseAddr;
	
	short qRowBytes = maskBits->rowBytes;
	
	q += mulu_w( qTop, qRowBytes );
	q += qLeft / 8u;
	
	qBits.rowBytes      = tmpRowBytes;
	qBits.bounds.bottom = height;
	
	q = shift_bits( &qBits, q, qRowBytes, qTmp, qLeft, rLeft );
	
	blit_bytes( q, tmpRowBytes,
	            p, tmpRowBytes,
	            tmpRowBytes,
	            height,
	            notSrcBic );
	
	redraw_lock lock( *dstBits, *dstRect );
	
	const short dstSkip = rLeft & 0x7;
	
	if ( ! clipRgn )
	{
		short rRowBytes = dstBits->rowBytes;
		
		Ptr r = dstBits->baseAddr;
		
		r += mulu_w( rTop, rRowBytes );
		r += rLeft / 8u;
		
		blit_sector( q,
		             tmpRowBytes,
		             r,
		             rRowBytes,
		             height,
		             dstSkip,
		             width,
		             srcBic );
		
		blit_sector( p,
		             tmpRowBytes,
		             r,
		             rRowBytes,
		             height,
		             dstSkip,
		             width,
		             srcOr );
	}
	else
	{
		short dh = dstRect->left - pBits.bounds.left + clippedLeft - dstSkip;
		short dv = dstRect->top  - pBits.bounds.top  + clippedTop;
		
		blit_masked_bits( qBits,
		                  *dstBits,
		                  dh,
		                  dv,
		                  srcBic,
		                  clipRgn );
		
		blit_masked_bits( pBits,
		                  *dstBits,
		                  dh,
		                  dv,
		                  srcOr,
		                  clipRgn );
	}
	
	return;
	
	static RgnHandle maskRgn = (scoped_zone(), NewRgn());
	
	BitMapToRegion( maskRgn, maskBits );
	
	OffsetRgn( maskRgn,
	           dstRect->left - srcRect->left,
	           dstRect->top  - srcRect->top );
	
	CopyBits( srcBits,  dstBits, srcRect,  dstRect, srcCopy, maskRgn );
}

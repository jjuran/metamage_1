/*
	blit.hh
	-------
*/

#ifndef BLIT_HH
#define BLIT_HH


struct BitMap;
struct MacRegion;

typedef char*  Ptr;

typedef MacRegion**  RgnHandle;

void blit_sector( Ptr    src,
                  short  src_stride,
                  Ptr    dst,
                  short  dst_stride,
                  short  height,
                  short  n_pixels_skipped,
                  int    n_pixels_drawn,
                  short  transfer_mode_AND_0x07 );

void blit_masked_bits( const BitMap&  srcBits,
                       const BitMap&  dstBits,
                       short          dh,
                       short          dv,
                       short          mode,
                       RgnHandle      maskRgn );

#endif

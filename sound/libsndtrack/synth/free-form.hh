/*
	free-form.hh
	------------
*/

#ifndef SYNTH_FREEFORM_HH
#define SYNTH_FREEFORM_HH

struct sample_buffer;

namespace sndpipe
{
	struct FFSynthRec_16b_samples;
}

typedef sndpipe::FFSynthRec_16b_samples f2_buffer;

short ff_synth( sample_buffer& output, int size, f2_buffer& rec, bool reset );

#endif

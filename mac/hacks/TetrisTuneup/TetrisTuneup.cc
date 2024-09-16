/*
	TetrisTuneup.cc
	---------------
	
	Tetris Tune-up INIT for Advanced Mac Substitute
	
	Copyright 2024, 2026, Joshua Juran.  All rights reserved.
	
	License:  AGPLv3+ (see bottom for legal boilerplate)
	
	This is an application hot-patch for Tetris
	that replaces the built-in music synthesizer.
	
	The new implementation produces 22 kHz audio
	output, compared to 11 kHz from the original.
	
*/

// Mac OS
#ifndef __RESOURCES__
#include <Resources.h>
#endif

// mac-glue-utils
#include "mac_glue/Memory.hh"

// mac-env-utils
#include "mac_env/has/v68k.hh"
#include "mac_env/trap_address.hh"


#pragma exceptions off


using mac::env::get_trap_address;
using mac::env::set_trap_address;


enum
{
	minimum_code_size = 0x28c0,
};

enum
{
	MOVE_L_0x0266_D7 = 0x2E380266,
	
	LEA_PCrel_A3 = 0x47FA,
	
	JSR_abs_L = 0x4EB9,
	BRA_S     = 0x6000,
	
	LEA_abs_W_size = 4,
	JSR_abs_L_size = 6,
};

enum
{
	_TEInit = 0xA9CC,
};

static UniversalProcPtr old_TEInit;

/*
	Notes:
	
		Central to Tetris' music synthesizer is a 9218-byte
		music information block.  Theoretically, it allows
		for up to eight channels, although only six are used.
		
		The block begins with (a) a Fixed playback rate per
		channel, then (b) a Fixed sample index per channel,
		and then (c) a pointer to an instrument waveform per
		channel.
		
		The original synth uses self-modifying code for speed.
		Our reimplementation does not, opting to factor the
		per-channel logic into a loop instead, which is much
		friendlier to accelerators like JIT or custom native
		callouts.
		
		The original synth makes three passes along the sound
		buffer, (1) skipping the first 206 samples and filling
		the remaining 164, (2) filling the first 104 samples,
		and (3) filling the final 102 samples in the middle.
		While this happens to be a quite normal for games to
		do, no doubt for reasons related to the timing of the
		original Macintosh hardware, such concerns don't apply
		in Advanced Mac Substitute -- the placement of samples
		in the sound buffer doesn't need to be synchronized
		with sound playback device, because it's the very act
		of writing the last sample to the buffer that triggers
		audio output -- the synchronization is built in.  So
		our reimplementation just fills the buffer in order,
		from start to end.  Since we don't leave 206 samples
		of silence at the beginning, this cuts latency by 9ms.
		
		The original synth uses a 1536-byte table of quotients
		from division by six of an unsigned 8-bit integer.  In
		xv68k, the equivalent DIVU.W instruction is faster.
		
		We also take advantage of a feature that's specific to
		Advanced Mac Substitute:  The low-order bytes in the
		sound buffer have been repurposed from controlling the
		speed of the floppy drive's disk motor (which is a much
		lower level than what's emulated) to doubling the width
		of audio samples.  Writing words yields 16-bit output.
		
		For 22 kHz audio, we produce 370 16-bit samples.  Since
		the original synth is expecting 11 kHz output with each
		sample duplicated, our output rate is twice as frequent,
		thus the pitch of every note must be lowered an octave.
	
	Parameters:
		A3:  The address of the refill routine we have to call.
		A6:  The address of the music information block.
	
	Variables:
		D0:  Scratch reg for the current channel's playback rate.
		D1:  The next sample from the current instrument waveform.
		D2:  The subsequent sample from same.
		D3:  The fractional part of the sample index.
		D4:  Unused.
		D5:  Inner loop counter over six channels.
		D6:  The composited sum/average of input samples.
		D7:  Middle loop counter over 124 or 122 samples per pass.
		
		A0:  Input iterator; points to the next instrument sample.
		A1:  Output iterator; points to the next buffer sample to fill.
		A2:  Points to a sample count for the next pass.
		A3:  Points to the refill routine.
		A4:  Points to the current channel's instrument waveform.
		A5:  Points to the current channel's current sample index.
		A6:  Points to the current channel's playback rate.
*/

static
asm
void VBLTaskProc_patch_payload()
{
	CLR.W     -(SP)                     //                0 (sentinel)
	PEA       0x007B0079                //      124, 122    (predecremented)
	MOVEQ     #123,D7                   // 124 samples      (predecremented)
	
	MOVEA.L   SP,A2                     // sample counter array
	
	MOVEA.L   0x0266,A1                 // SoundBase
//	MOVEA.L   0x0262,A6                 // SoundPtr (already set by caller)
	
//	LEA        0(A6),A6                 // playback_rates
	LEA       32(A6),A5                 // sample_indices
	LEA       64(A6),A4                 // waveform_addrs
	
	/*
		Zeroing D1 here initializes both wave_sample
		(now) and the value to which composite_total
		is restored each time through the outer loop.
	*/
	
	MOVEQ     #5,D0
	MOVEQ     #0,D1                     // wave_sample = 0
	
	/*
		Store five values here:
		  * initial value of inner loop counter (5)
		  * initial value of composite total (0)
		  * pointer to first channel's instrument waveform
		  * pointer to first channel's current sample index
		  * pointer to first channel's playback rate
	*/
	
	MOVEM.L   D0-D1/A4-A6,-(SP)
	
	next_pass:
		
		next_sample:
			
			MOVEM.L   (SP),D5-D6/A4-A6  // restore per-sample initial values
			
			next_channel:
				
				MOVE.L    (A6)+,D0      // rate = *playback_rates++
				ADD.L     D0,(A5)       // *sample_indices += rate
				
				MOVEA.L   (A4)+,A0      // wave_iter  = *waveform_addrs++
				ADDA.W    (A5)+,A0      // wave_iter += *sample_indices++ >> 16
				
				MOVE.B    (A0)+,D1      // wave_sample = *wave_iter
				LSL.W     #8,D1
				
				MOVE.W    (A5)+,D3      // sample index fractional part
				BEQ.S     no_interpolation
				
				MOVE.B    (A0),D2       // next sample
				LSL.W     #8,D2
				
				MULU.W    D3,D2         // proportional sample B
				NEG.W     D3
				MULU.W    D3,D1         // counter-proportional sample A
				
				ADD.L     D2,D1         // interpolated sample
				CLR.W     D1            // drop fractional part
				SWAP      D1            // and convert Fixed to integer
				
			no_interpolation:
				ADD.L     D1,D6         // composite_total += wave_sample
				
				DBRA      D5,next_channel
			
			DIVU.W    #6,D6             // mixed_sample = composite_total / 6
			
			MOVE.W    D6,(A1)+
			
			DBRA      D7,next_sample
		
		/*
			D0:     scratch reg, used only locally
			D2-D3:  ditto
			D4:     unused
			D5-D7:  initialized per-sample or per-pass
			A0:     scratch reg, used only locally
			A4-A6:  initialized per-sample
			
			D1:     low word set per channel, but high word must remain zero
			A1:     sound buffer iterator
			A2:     sample count array iterator
			A3:     refill routine address
		*/
		
		MOVEM.L   D1/A1-A3,-(SP)
		JSR       (A3)
		MOVEM.L   (SP)+,D1/A1-A3
		
		MOVE.W    (A2)+,D7              // next sample counter (predecremented)
		BNE.S     next_pass
	
	LEA       26(SP),SP
	
	RTS
}

/*
	VBLTaskProc patch:
	
	LEA       *+86,A3
	JSR       VBLTaskProc_patch_payload
	BRA.S     *+46
	
	The original VBLTaskProc calls the mixer function
	three times.  Each call of the mixer ends with a
	call to a function that generates more music to
	play (the "refill" routine).  Though we're doing
	our own mixing, we still need to request refills.
	
	Load the refill routine's address into A3, so it's
	available for use by our mixer payload.
	
	The "resume" block starts where the patched-over
	code would have ended.  It sets vblCount back to
	1 before exiting the VBL task procedure.
*/

static inline
void install_VBLTaskProc_patch( Handle h )
{
	enum
	{
		// Offsets relative to the start of the 'CODE' resource:
		
		offset_to_patch  = 0x16a6,
		offset_to_resume = 0x16de,
		offset_to_refill = 0x16fc,
		
		offset_to_LEA = offset_to_patch,
		offset_to_BRA = offset_to_patch + LEA_abs_W_size + JSR_abs_L_size,
		
		LEA_offset = offset_to_refill - (offset_to_LEA + 2),
		BRA_offset = offset_to_resume - (offset_to_BRA + 2),
	};
	
	UInt16* p = (UInt16*) (*h + offset_to_patch);
	UInt32* q = (UInt32*) p;
	
	if ( *q == MOVE_L_0x0266_D7 )
	{
		*q++ = LEA_PCrel_A3 << 16 | LEA_offset;    p = (UInt16*) q;
		*p++ = JSR_abs_L;                          q = (UInt32*) p;
		*q++ = (long) &VBLTaskProc_patch_payload;  p = (UInt16*) q;
		*p   = BRA_S | BRA_offset;
		
		HNoPurge( h );
	}
}

static inline
void install_pitch_table_patch( Handle h )
{
	enum
	{
		// Offsets relative to the start of the 'CODE' resource:
		
		offset_to_patch = 0x1b52,
		
		octave = 12,
	};
	
	UInt16* p = (UInt16*) (*h + offset_to_patch);
	
	if ( *p++ == LEA_PCrel_A3 )
	{
		*p -= octave * sizeof (Fixed);
		
		HNoPurge( h );
	}
}

static
void TEInit_handler()
{
	enum
	{
		creator = 'RG 0' + ((0xA5 - ' ') << 8),  // 'RG•0'
	};
	
	if ( Handle h = Get1Resource( creator, 0 ) )
	{
		ReleaseResource( h );
		
		if ( (h = Get1Resource( 'CODE', 3 )) )
		{
			Size size = mac::glue::GetHandleSize_raw( h );
			
			if ( size >= minimum_code_size )
			{
				install_VBLTaskProc_patch( h );
				install_pitch_table_patch( h );
			}
		}
	}
}

static
pascal asm void TEInit_patch()
{
	LINK     A6,#0
	JSR      TEInit_handler
	UNLK     A6
	
	MOVEA.L  old_TEInit,A0
	JMP      (A0)
}

int main()
{
	if ( mac::env::has_v68k() )
	{
		Handle self = Get1Resource( 'INIT', 0 );
		
		DetachResource( self );
		
		old_TEInit = get_trap_address( _TEInit );
		
		set_trap_address( (ProcPtr) TEInit_patch, _TEInit );
	}
	
	return 0;
}

/*
    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU Affero General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Affero General Public License for more details.

    You should have received a copy of the GNU Affero General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

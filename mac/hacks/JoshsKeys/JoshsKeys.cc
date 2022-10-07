/*
	JoshsKeys.cc
	------------
	
	Josh's Keys INIT for Mac OS
	
	Copyright 2007-2009, 2022, Joshua Juran.  All rights reserved.
	
	License:  AGPLv3+ (see bottom for legal boilerplate)
	
*/

// Mac OS
#ifndef __EVENTS__
#include <Events.h>
#endif
#ifndef __RESOURCES__
#include <Resources.h>
#endif
#ifndef __SOUND__
#include <Sound.h>
#endif
#ifndef __TEXTEDIT__
#include <TextEdit.h>
#endif

// Standard C++
#include <algorithm>

// mac-env-utils
#include "mac_env/trap_address.hh"


#pragma exceptions off


using mac::env::get_trap_address;
using mac::env::set_trap_address;


enum
{
	_TEActivate = 0xA9D8,
	_TEClick    = 0xA9D4,
	_TEInit     = 0xA9CC,
	_TEKey      = 0xA9DC,
};

typedef pascal void (*TEActivate_ProcPtr)( TEHandle );
typedef pascal void (*TEClick_ProcPtr   )( Point, short, TEHandle );
typedef pascal void (*TEInit_ProcPtr    )();
typedef pascal void (*TEKey_ProcPtr     )( short, TEHandle );

static UniversalProcPtr old_TEActivate;
static UniversalProcPtr old_TEClick;
static UniversalProcPtr old_TEInit;
static UniversalProcPtr old_TEKey;

static bool gExtendingSelection;
static short gSelectionAnchor, gSelectionExtent;


static const UInt32 kEitherShiftKey   = shiftKey   | rightShiftKey;
static const UInt32 kEitherOptionKey  = optionKey  | rightOptionKey;
static const UInt32 kEitherControlKey = controlKey | rightControlKey;

static inline bool CharIsHorizontalArrow( char c )
{
	return (c & 0xFE) == 0x1C;
}

static inline bool CharIsVerticalArrow( char c )
{
	return (c & 0xFE) == 0x1E;
}

static inline bool CharIsForwardArrow( char c )
{
	return (c & 0xFD) == 0x1D;
}

static inline bool CharIsArrow( char c )
{
	return (c & 0xFC) == 0x1C;
}

static bool CharIsWordChar( char c )
{
	if ( c == '_' )  return true;
	
	if ( c >= '0'  &&  c <= '9' )  return true;
	
	c |= ' ';
	
	return c >= 'a'  &&  c <= 'z';
}

static bool CharIsDelete( char c )
{
	return c == kBackspaceCharCode  ||  c == kDeleteCharCode;
}

static bool CharIsSpecialForCmdOrOption( char c)
{
	return CharIsDelete( c ) || CharIsArrow( c );
}

static inline UInt16 GetPartialKeyModifiers()
{
	// Credit to Lawrence D'Oliveiro for the low memory tip, from PsyScript.
	UInt16 lowMemModifiers = *reinterpret_cast< UInt16* >( 0x017A );
	
	UInt16 keyModifiers = (lowMemModifiers & 0x007F) << 9   // Shift/Alpha/Option/Control
	                    | (lowMemModifiers & 0x8000) >> 7;  // Command
	
	return keyModifiers;
}


static
pascal
void
TEActivate_patch( TEHandle hTE )
{
	TEActivate_ProcPtr nextHandler = (TEActivate_ProcPtr) old_TEActivate;
	
	nextHandler( hTE );
	
	gExtendingSelection = false;
}

static
pascal
void
TEClick_patch( Point pt, short extend, TEHandle hTE )
{
	TEClick_ProcPtr nextHandler = (TEClick_ProcPtr) old_TEClick;
	
	nextHandler( pt, extend, hTE );
	
	gExtendingSelection = false;
}

static
pascal
void
TEKey_patch( short c, TEHandle hTE )
{
	const UInt16 modifiers = GetPartialKeyModifiers();
	
	short selStart = hTE[0]->selStart;
	short selEnd   = hTE[0]->selEnd;
	
	bool emptySelection = selStart == selEnd;
	
	bool cmdKeyIsDown    = modifiers & cmdKey;
	bool shiftKeyIsDown  = modifiers & kEitherShiftKey;
	bool optionKeyIsDown = modifiers & kEitherOptionKey;
	
	bool forward = CharIsForwardArrow( c );
	
	bool deleting = CharIsDelete( c );
	
	if ( deleting )
	{
		// Shift-Backspace is Forward Delete
		if ( shiftKeyIsDown )
		{
			c = kDeleteCharCode;
			
			shiftKeyIsDown = false;
		}
		
		if ( (cmdKeyIsDown || optionKeyIsDown) && emptySelection )
		{
			// For Option- or Cmd-Delete, pretend we're selecting first
			c = c == kBackspaceCharCode ? kLeftArrowCharCode
										: kRightArrowCharCode;
			
			shiftKeyIsDown = true;
		}
		else if ( !emptySelection )
		{
			// On a selection, Cmd- and Option-Delete are the same as Delete.
			cmdKeyIsDown    = false;
			optionKeyIsDown = false;
			
			// On a selection, Forward Delete is the same as Backspace.
			c = kBackspaceCharCode;
		}
		else if ( c == kDeleteCharCode )
		{
			if ( selEnd == hTE[0]->teLength )
			{
				return;
			}
			
			hTE[0]->selEnd += 1;
			
			c = kBackspaceCharCode;
		}
	}
	
	bool initializingSelection = CharIsArrow( c )  &&  (!gExtendingSelection || !shiftKeyIsDown);
	
	if ( initializingSelection )
	{
		// The selection anchor and extent must be initialized when we start or
		// finish extending the selection.
		gSelectionAnchor =  forward ? selStart : selEnd;
		gSelectionExtent = !forward ? selStart : selEnd;
	}
	
	gExtendingSelection = CharIsArrow( c ) && shiftKeyIsDown;
	
	if ( gExtendingSelection || CharIsVerticalArrow( c ) )
	{
		// Set our extent as the insertion point so we can use TextEdit's arrow
		// behavior.
		::TESetSelect( gSelectionExtent, gSelectionExtent, hTE );
	}
	
	if ( CharIsArrow( c )  &&  (cmdKeyIsDown || optionKeyIsDown) )
	{
		// Dereferencing a Handle here
		const char* begin = hTE[0]->hText[0];
		const char* end   = begin + hTE[0]->teLength;
		
		const char* p = begin + gSelectionExtent;
		
		if ( cmdKeyIsDown )
		{
			switch ( c )
			{
				case kLeftArrowCharCode:
					while ( p > begin  &&  p[-1] != '\r' )  --p;
					break;
				
				case kRightArrowCharCode:
					while ( p < end  &&  p[0] != '\r' )  ++p;
					break;
				
				case kUpArrowCharCode:
					p = begin;
					break;
				
				case kDownArrowCharCode:
					p = end;
					break;
				
			}
		}
		else if ( optionKeyIsDown )
		{
			switch ( c )
			{
				case kLeftArrowCharCode:
					if ( p > begin )
						while ( --p > begin  &&  CharIsWordChar( p[-1] ) )  continue;
					break;
				
				case kRightArrowCharCode:
					if ( p < end )
						while ( ++p < end  &&  CharIsWordChar( p[0] ) )  continue;
					break;
				
				case kUpArrowCharCode:
				case kDownArrowCharCode:
					::SysBeep( 30 );  // May move memory
					break;
			}
		}
		
		gSelectionExtent = p - begin;
		
		if ( !gExtendingSelection )
		{
			// Update the real insertion point
			::TESetSelect( gSelectionExtent, gSelectionExtent, hTE );
		}
	}
	else if ( !gExtendingSelection  &&  CharIsHorizontalArrow( c )  &&  !emptySelection )
	{
		// Workaround TextEdit's bug where left- or right-arrow places the
		// insertion point past the selection instead of at the edge of it.
		
		if ( c == kRightArrowCharCode )
		{
			selStart = selEnd;
		}
		else
		{
			selEnd = selStart;
		}
		
		// Update the real insertion point
		::TESetSelect( selStart, selEnd, hTE );
	}
	else
	{
		TEKey_ProcPtr nextHandler = (TEKey_ProcPtr) old_TEKey;
		
		// No special logic, just call the original TEKey().
		nextHandler( c, hTE );
		
		// Update the extent
		gSelectionExtent = hTE[0]->selStart;
	}
	
	if ( gExtendingSelection )
	{
		selStart = std::min( gSelectionAnchor, gSelectionExtent );
		selEnd   = std::max( gSelectionAnchor, gSelectionExtent );
		
		// Update the real selection
		::TESetSelect( selStart, selEnd, hTE );
		
		if ( deleting )
		{
			::TEDelete( hTE );
		}
	}
}

static
pascal
void TEInit_patch()
{
	Handle hack = ::Get1NamedResource( 'Hack', "\p" "JoshsKeys" );
	
	if ( hack != NULL )
	{
		::ReleaseResource( hack );
	}
	else
	{
		old_TEActivate = get_trap_address( _TEActivate );
		old_TEClick    = get_trap_address( _TEClick    );
		old_TEKey      = get_trap_address( _TEKey      );
		
		set_trap_address( (ProcPtr) TEActivate_patch, _TEActivate );
		set_trap_address( (ProcPtr) TEClick_patch,    _TEClick    );
		set_trap_address( (ProcPtr) TEKey_patch,      _TEKey      );
	}
	
	TEInit_ProcPtr nextHandler = (TEInit_ProcPtr) old_TEInit;
	
	nextHandler();
}


int main()
{
	Handle self = Get1Resource( 'INIT', 0 );
	
	DetachResource( self );
	
	gExtendingSelection = false;
	
	old_TEInit = get_trap_address( _TEInit );
	
	set_trap_address( (ProcPtr) TEInit_patch, _TEInit );
	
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

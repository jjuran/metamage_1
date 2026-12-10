/*
	
	Unexpected End Of File
	
	Joshua Juran
	
*/

// Mac OS
#ifndef __EVENTS__
#include <Events.h>
#endif
#ifndef __MACWINDOWS__
#include <MacWindows.h>
#endif
#ifndef __MENUS__
#include <Menus.h>
#endif
#ifndef __QUICKDRAW__
#include <Quickdraw.h>
#endif
#ifndef __RESOURCES__
#include <Resources.h>
#endif

// mac-env-utils
#include "mac_env/trap_address.hh"

// UnexpectedEndOfFile
#include "UEOFUtils.hh"


#pragma exceptions off


using mac::env::get_trap_address;
using mac::env::set_trap_address;


enum
{
	_InsertMenu = 0xA935,
	_MenuKey    = 0xA93E,
	_MenuSelect = 0xA93D,
	_StillDown  = 0xA973,
};


typedef pascal void    (*InsertMenu_ProcPtr)( MenuHandle, short );
typedef pascal long    (*MenuKey_ProcPtr   )( CharParameter );
typedef pascal long    (*MenuSelect_ProcPtr)( Point );
typedef pascal Boolean (*StillDown_ProcPtr )();

static UniversalProcPtr old_InsertMenu;
static UniversalProcPtr old_MenuKey;
static UniversalProcPtr old_MenuSelect;
static UniversalProcPtr old_StillDown;

static Point gLastMouseLoc;

struct QuitInfo
{
	ProcessSerialNumber  psn;
	unsigned             menuCode;
};

enum { stashSize = 20 };

static unsigned stashCount;
static QuitInfo gStash[ stashSize ];


static inline MenuHandle GetAppMenuHandle()
{
	const UInt16 appMenuID = 0xbf97;
	
	MenuHandle appMenu = GetMenuHandle( appMenuID );
	
	return appMenu;
}

static inline bool StashIsFull()
{
	return stashCount >= stashSize;
}

static inline QuitInfo* NextStashSlot()
{
	if ( StashIsFull() )
	{
		return NULL;
	}
	
	return &gStash[ stashCount++ ];
}

static QuitInfo* FindPSNInStash( const ProcessSerialNumber& psn )
{
	for ( unsigned i = 0; i < stashCount; ++i )
	{
		if ( gStash[i].psn == psn )
		{
			return &gStash[i];
		}
	}
	
	return NULL;
}

static void StoreQuitInfo( MenuHandle menu, short item )
{
	UInt32 code = menu[0]->menuID << 16  |  item;
	
	ProcessSerialNumber psn = CurrentPSN();
	
	QuitInfo* info = FindPSNInStash( psn );
	
	if ( info == NULL )
	{
		info = NextStashSlot();
	}
	
	if ( info != NULL )
	{
		info->psn      = psn;
		info->menuCode = code;
	}
}

static unsigned GetQuitInfo()
{
	ProcessSerialNumber psn = CurrentPSN();
	
	QuitInfo* info = FindPSNInStash( psn );
	
	if ( info == NULL )
	{
		return 0;
	}
	
	return info->menuCode;
}

static
pascal
Boolean StillDown_patch()
{
	StillDown_ProcPtr nextHandler = (StillDown_ProcPtr) old_StillDown;
	
	bool stillDown = nextHandler();
	
	if ( ! stillDown )
	{
		GetMouse( &gLastMouseLoc );
	}
	
	return stillDown;
}

static
pascal
long MenuKey_patch( CharParameter c )
{
	MenuKey_ProcPtr nextHandler = (MenuKey_ProcPtr) old_MenuKey;
	
	if ( ((Byte) c | ' ') == 'q' )
	{
		return GetQuitInfo();
	}
	
	return nextHandler( c );
}

static
pascal
long MenuSelect_patch( Point startPt )
{
	MenuSelect_ProcPtr nextHandler = (MenuSelect_ProcPtr) old_MenuSelect;
	
	if ( IsFinderInForeground() )
	{
		return nextHandler( startPt );
	}
	
	MenuHandle appMenu = GetAppMenuHandle();
	
	short count = CountMenuItems( appMenu );
	
	::AppendMenu( appMenu, "\p" "Quit/Q" );
	
	old_StillDown = get_trap_address( _StillDown );
	
	set_trap_address( (ProcPtr) StillDown_patch, _StillDown );
	
	long result = nextHandler( startPt );
	
	set_trap_address( old_StillDown, _StillDown );
	
	Handle menuProcH = appMenu[0]->menuProc;
	short state = ::HGetState( menuProcH );
	::HLock( menuProcH );
	
	MenuDefProcPtr mdefProc = reinterpret_cast< MenuDefProcPtr >( *menuProcH );
	
	GrafPtr wMgrPort;
	GetWMgrPort( &wMgrPort );
	
	Rect rect;
	rect.top = 20;
	rect.right = wMgrPort->portRect.right - 11;
	rect.bottom = rect.top + appMenu[0]->menuHeight;
	rect.left = rect.right - appMenu[0]->menuWidth;
	
	short whichItem;
	
	{
		ThingWhichPreventsMenuItemDrawing thing;
		
		mdefProc( mChooseMsg, appMenu, &rect, gLastMouseLoc, &whichItem );
	}
	
	::HSetState( menuProcH, state );
	
	::DeleteMenuItem( appMenu, count + 1 );
	
	if ( whichItem > count )
	{
		return GetQuitInfo();
	}
	
	return result;
}

static
pascal
void InsertMenu_patch( MenuHandle menu, short beforeID )
{
	InsertMenu_ProcPtr nextHandler = (InsertMenu_ProcPtr) old_InsertMenu;
	
	if ( EqualPstrings( menu[0]->menuData, "\p" "File" ) )
	{
		short count = CountMenuItems( menu );
		
		Str255 itemName;
		::GetMenuItemText( menu, count, itemName );
		
		if ( EqualPstrings( itemName, "\p" "Quit" ) )
		{
			StoreQuitInfo( menu, count );
			
			::DeleteMenuItem( menu, count );
			--count;
			
			::GetMenuItemText( menu, count, itemName );
			
			if ( itemName[1] == '-' )
			{
				::DeleteMenuItem( menu, count );
			}
		}
	}
	
	nextHandler( menu, beforeID );
}


int main()
{
	Handle self = Get1Resource( 'INIT', 0 );
	
	DetachResource( self );
	
	stashCount = 0;
	
	old_InsertMenu = get_trap_address( _InsertMenu );
	old_MenuKey    = get_trap_address( _MenuKey    );
	old_MenuSelect = get_trap_address( _MenuSelect );
	
	set_trap_address( (ProcPtr) InsertMenu_patch, _InsertMenu );
	set_trap_address( (ProcPtr) MenuKey_patch,    _MenuKey    );
	set_trap_address( (ProcPtr) MenuSelect_patch, _MenuSelect );
	
	return 0;
}

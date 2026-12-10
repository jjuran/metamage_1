/*
	ClassicService.cc
	-----------------
*/

// Mac OS
#ifndef __EVENTS__
#include <Events.h>
#endif
#ifndef __LOWMEM__
#include <LowMem.h>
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
#ifndef __TOOLUTILS__
#include <ToolUtils.h>
#endif

// mac-env-utils
#include "mac_env/trap_address.hh"


#pragma exceptions off


using mac::env::get_trap_address;
using mac::env::set_trap_address;


enum
{
	_AppendResMenu = 0xA94D,
	_ExitToShell   = 0xA9F4,
	_MenuSelect    = 0xA93D,
	_TEActivate    = 0xA9D8,
};

typedef pascal void (*AppendResMenu_ProcPtr)( MenuRef, ResType );
typedef pascal void (*ExitToShell_ProcPtr  )();
typedef pascal long (*MenuSelect_ProcPtr   )( Point );
typedef pascal void (*TEActivate_ProcPtr   )( TEHandle );

static UniversalProcPtr old_AppendResMenu;
static UniversalProcPtr old_ExitToShell;
static UniversalProcPtr old_MenuSelect;
static UniversalProcPtr old_TEActivate;

struct ServicesMenuItem
{
	long     key;
	MenuRef  parentMenu;  // Apple menu
	short    index;    // index into parent menu
};

enum
{
	itemCount = 4
};

static ServicesMenuItem gServicesMenuItems[ itemCount ];

static TEHandle gTE;

static ServicesMenuItem* FindServicesMenuItem( long key )
{
	ServicesMenuItem* end = gServicesMenuItems + itemCount;
	
	for ( ServicesMenuItem* result = gServicesMenuItems;  result != end;  ++result )
	{
		if ( result->key == key )  return result;
	}
	
	return NULL;
}

static inline ServicesMenuItem* NewServicesMenuItem()
{
	return FindServicesMenuItem( 0 );
}

static char rot13( char c )
{
	char lower = c | ' ';
	
	if ( lower >= 'a'  &&  lower <= 'z' )
	{
		char rotation = lower < 'n' ? 13 : -13;
		
		c += rotation;
	}
	
	return c;
}


static inline long GetUniqueKeyForApp()
{
	return (long) LMGetApplZone();
}

static void PerformService( short index )
{
	if ( index != 1 )  return;
	
	if ( gTE == NULL )  return;
	
	::FlashMenuBar( 0 );
	::FlashMenuBar( 0 );
	::FlashMenuBar( 0 );
	::FlashMenuBar( 0 );
	
	short start = gTE[0]->selStart;
	short end   = gTE[0]->selEnd;
	Handle text = gTE[0]->hText;
	
	short selectionLength = end - start;
	
	Ptr tempPtr = NewPtr( selectionLength );
	
	if ( tempPtr == NULL )
	{
		return;
	}
	
	BlockMoveData( *text + start, tempPtr, selectionLength );
	
	for ( unsigned i = 0;  i < selectionLength;  ++i )
	{
		tempPtr[i] = rot13( tempPtr[i] );
	}
	
	TEDelete( gTE );
	
	TEInsert( tempPtr, selectionLength, gTE );
	
	DisposePtr( tempPtr );
	
}

static void InstallServicesMenuItem( long key, MenuRef parentMenu )
{
	ServicesMenuItem* servicesMenuItem = NewServicesMenuItem();
	
	if ( servicesMenuItem == NULL )  return;
	
	servicesMenuItem->key        = key;
	servicesMenuItem->parentMenu = parentMenu;
	servicesMenuItem->index      = ::CountMenuItems( parentMenu ) + 1;
	
	::AppendMenu( parentMenu, "\p  Services" );
	
	::AppendMenu( parentMenu, "\p  -" );
	// set key to hierarchicalMenu
	::SetItemCmd( parentMenu, servicesMenuItem->index, hMenuCmd );
}

static void RemoveServicesMenuItem( long key )
{
	ServicesMenuItem* it = FindServicesMenuItem( key );
	
	if ( it != NULL )
	{
		it->key = 0;
	}
}

static short GetFreeMenuID()
{
	for ( short menuID = 1;  menuID <= 255;  ++menuID )
	{
		if ( ::GetMenuHandle( menuID ) == NULL )
		{
			return menuID;
		}
	}
	return 0;
}

static MenuRef InstallServicesMenu()
{
	ServicesMenuItem* servicesMenuItem = FindServicesMenuItem( GetUniqueKeyForApp() );
	
	if ( servicesMenuItem == NULL )  return NULL;
	
	short servicesMenuID = GetFreeMenuID();
	
	if ( servicesMenuID == 0 )  return NULL;
	
	MenuRef servicesMenu = ::NewMenu( servicesMenuID, "\pServices" );
	
	::InsertMenu( servicesMenu, kInsertHierarchicalMenu );
	
	MenuRef parentMenu = servicesMenuItem->parentMenu;
	
	short itemIndex = servicesMenuItem->index;
	
	// set key to hierarchicalMenu
	::SetItemCmd( parentMenu, itemIndex, hMenuCmd );
	
	// set mark to the menu ID
	::SetItemMark( parentMenu, itemIndex, servicesMenuID );
	
	::SetMenuItemText( parentMenu, itemIndex,     "\p" "Services" );
	::SetMenuItemText( parentMenu, itemIndex + 1, "\p" "-"        );
	
	::AppendMenu( servicesMenu, "\pRot13" );
	
	return servicesMenu;
}

static void RemoveServicesMenu( MenuRef servicesMenu )
{
	::DeleteMenu ( servicesMenu[0]->menuID );
	::DisposeMenu( servicesMenu            );
}

static
pascal
void AppendResMenu_patch( MenuRef menu, ResType type )
{
	if ( type == 'DRVR' )
	{
		InstallServicesMenuItem( GetUniqueKeyForApp(), menu );
	}
	
	AppendResMenu_ProcPtr nextHandler = (AppendResMenu_ProcPtr) old_AppendResMenu;
	
	nextHandler( menu, type );
}

static
pascal
void ExitToShell_patch()
{
	RemoveServicesMenuItem( GetUniqueKeyForApp() );
	
	ExitToShell_ProcPtr nextHandler = (ExitToShell_ProcPtr) old_ExitToShell;
	
	nextHandler();
}

static
pascal
long MenuSelect_patch( Point startPt )
{
	MenuRef servicesMenu = InstallServicesMenu();
	
	MenuSelect_ProcPtr nextHandler = (MenuSelect_ProcPtr) old_MenuSelect;
	
	long result = nextHandler( startPt );
	
	if ( servicesMenu != NULL )
	{
		if ( HiWord( result ) == servicesMenu[0]->menuID )
		{
			PerformService( LoWord( result ) );
		}
		
		RemoveServicesMenu( servicesMenu );
	}
	
	return result;
}

static
pascal
void TEActivate_patch( TEHandle hTE )
{
	gTE = hTE;
	
	TEActivate_ProcPtr nextHandler = (TEActivate_ProcPtr) old_TEActivate;
	
	nextHandler( hTE );
}

static inline bool WindowManagerInitialized()
{
	const UInt8& WWExist = *(UInt8*) 0x08f2;
	
	return WWExist == 0;
}

int main()
{
	if ( WindowManagerInitialized() )
	{
		return 0x00ff;
	}
	
	Handle self = Get1Resource( 'INIT', 0 );
	
	DetachResource( self );
	
	old_AppendResMenu = get_trap_address( _AppendResMenu );
	old_ExitToShell   = get_trap_address( _ExitToShell   );
	old_MenuSelect    = get_trap_address( _MenuSelect    );
	old_TEActivate    = get_trap_address( _TEActivate    );
	
	set_trap_address( (ProcPtr) AppendResMenu_patch, _AppendResMenu );
	set_trap_address( (ProcPtr) ExitToShell_patch,   _ExitToShell   );
	set_trap_address( (ProcPtr) MenuSelect_patch,    _MenuSelect    );
	set_trap_address( (ProcPtr) TEActivate_patch,    _TEActivate    );
	
	return 0;
}

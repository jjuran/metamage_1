/*
	Main.cc
	-------
*/

// Mac OS X
#ifdef __APPLE__
#include <Carbon/Carbon.h>
#endif

// Mac OS
#ifndef __MACWINDOWS__
#include <MacWindows.h>
#endif

// mac-config
#include "mac_config/apple-events.hh"
#include "mac_config/desk-accessories.hh"

// mac-glue-utils
#include "mac_glue/MacWindows.hh"

// mac-sys-utils
#include "mac_sys/gestalt.hh"

// mac-qd-utils
#include "mac_qd/get_portRect.hh"
#include "mac_qd/wide_drag_area.hh"

// mac-app-utils
#include "mac_app/about_box.hh"
#include "mac_app/DAs.hh"
#include "mac_app/event_handlers.hh"
#include "mac_app/init.hh"
#include "mac_app/invalidate_window.hh"
#include "mac_app/menus.hh"
#include "mac_app/state.hh"
#include "mac_app/wait_next_event.hh"

// Pedestal
#include "Pedestal/View.hh"
#include "Pedestal/WindowStorage.hh"

// Vertico
#include "file_open.hh"


#define CONFIG_DAs CONFIG_DESK_ACCESSORIES


namespace Ped = Pedestal;

using mac::qd::get_portRect;
using mac::qd::wide_drag_area;

using Ped::close_window;
using Ped::get_window_view;
using Ped::View;


static const Rect grow_size = { 64, 64, 4096, 4096 };

static
void grow_window( WindowRef window, Point where )
{
	using mac::glue::SizeWindow;
	
	using mac::app::invalidate_window;
	
	if ( long grew = GrowWindow( window, where, &grow_size ) )
	{
		SizeWindow( window, grew, true );
		
		invalidate_window( window );
		
		if ( View* view = get_window_view( window ) )
		{
			view->SetBounds( get_portRect( window ) );
		}
	}
}

static
void menu_item_chosen( long choice )
{
	short menu = choice >> 16;
	short item = choice;
	
	switch ( menu )
	{
		case 1:  // (Apple)
			if ( item == 1 )
			{
				// About...
				const OSType creator = 'Vrtc';
				
				mac::app::show_About_box( creator );
			}
			else if ( ! TARGET_API_MAC_CARBON )
			{
				mac::app::open_DA_from_menu( item );
			}
			break;
		
		case 2:  // File
			switch ( item )
			{
				case 1:  // New
					break;
				
				case 2:  // Open
					file_open();
					break;
				
				case 3:  // Close
					if ( CONFIG_DAs  &&  mac::app::close_front_DA() )
					{
						// done
					}
					else if ( WindowRef window = FrontWindow() )
					{
						close_window( window );
					}
					break;
				
				case 4:  // -
				case 5:  // Quit
					mac::app::quitting = true;
					break;
				
				default:
					break;
			}
		
		case 3:  // Edit
			break;
		
		default:
			break;
	}
	
	HiliteMenu( 0 );
}

int main( void )
{
	using mac::app::quitting;
	using mac::app::wait_next_event;
	
	mac::app::init_toolbox();
	mac::app::install_menus();
	
	// gestaltAppleEventsAttr = 'evnt'
	
	const bool apple_events_present =
		CONFIG_APPLE_EVENTS  &&
			(CONFIG_APPLE_EVENTS_GRANTED  ||
				mac::sys::gestalt( 'evnt' ) != 0);
	
	if ( apple_events_present )
	{
		mac::app::install_basic_event_handlers();
	}
	
	open_launched_documents();
	
	while ( ! quitting )
	{
		EventRecord event;
		
		if ( wait_next_event( event ) )
		{
			WindowRef window;
			
			switch ( event.what )
			{
				case mouseDown:
					switch ( FindWindow( event.where, &window ) )
					{
						case inMenuBar:
							menu_item_chosen( MenuSelect( event.where ) );
							break;
						
					#if CONFIG_DESK_ACCESSORIES
						
						case inSysWindow:
							SystemClick( &event, window );
							break;
						
					#endif
						
						case inDrag:
							DragWindow( window, event.where, wide_drag_area() );
							break;
						
						case inGoAway:
							if ( TrackGoAway( window, event.where ) )
							{
								close_window( window );
							}
							break;
						
						case inContent:
							if ( window != FrontWindow() )
							{
								SelectWindow( window );
							}
							else if ( View* view = get_window_view( window ) )
							{
								view->MouseDown( event );
							}
							break;
						
						case inGrow:
							grow_window( window, event.where );
							break;
						
						default:
							break;
					}
					break;
				
				case keyDown:
					if ( event.modifiers & cmdKey )
					{
						menu_item_chosen( MenuKey( event.message ) );
						break;
					}
					
					// fall through
					
				case autoKey:
					if ( WindowRef window = FrontWindow() )
					{
						if ( View* view = get_window_view( window ) )
						{
							view->KeyDown( event );
						}
					}
					break;
				
				case updateEvt:
					window = (WindowRef) event.message;
					
					BeginUpdate( window );
					
					if ( View* view = get_window_view( window ) )
					{
						SetPortWindowPort( window );
						
						view->Draw( get_portRect( window ), false );
					}
					
					EndUpdate( window );
					break;
				
			#if CONFIG_APPLE_EVENTS
				
				case kHighLevelEvent:
					(void) AEProcessAppleEvent( &event );
					break;
				
			#endif
				
				default:
					break;
			}
		}
	}
	
	return 0;
}

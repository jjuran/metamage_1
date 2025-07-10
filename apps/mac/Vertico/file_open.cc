/*
	file_open.cc
	------------
*/

#include "file_open.hh"

// Mac OS X
#ifdef __APPLE__
#include <CoreServices/CoreServices.h>
#endif

// Mac OS
#ifndef __FILES__
#include <Files.h>
#endif

// mac-config
#include "mac_config/apple-events.hh"

// mac-sys-utils
#include "mac_sys/gestalt.hh"

// mac-app-utils
#include "mac_app/documents.hh"
#include "mac_app/file_open_dialog.hh"

// Vertico
#include "Document.hh"


#pragma exceptions off


#define COUNTED( a )  a, (sizeof (a) / sizeof *(a))


static const OSType file_open_types[] = { 'TEXT' };


static
long file_opener( const FSSpec& file )
{
	OpenDocument( file );
	
	return noErr;
}

static
long HFS_file_opener( short vRefNum, long dirID, const Byte* name )
{
#if ! TARGET_API_MAC_CARBON
	
	FSSpec file;
	
	file.vRefNum = vRefNum;
	file.parID   = dirID;
	
	BlockMoveData( name, file.name, 1 + name[ 0 ] );
	
	return file_opener( file );
	
#endif
	
	return 0;
}

void open_launched_documents()
{
	using mac::app::open_documents_with;
	
	const bool apple_events_present =
		CONFIG_APPLE_EVENTS  &&
			(CONFIG_APPLE_EVENTS_GRANTED  ||
				mac::sys::gestalt( 'evnt' ) != 0);
	
	if ( TARGET_API_MAC_CARBON  ||  apple_events_present )
	{
		open_documents_with( &file_opener );
	}
	else
	{
		open_documents_with( &HFS_file_opener );
	}
}

void file_open()
{
	using mac::app::file_open_dialog;
	
	if ( TARGET_API_MAC_CARBON )
	{
		file_open_dialog( COUNTED( file_open_types ), &file_opener );
	}
	else
	{
		file_open_dialog( COUNTED( file_open_types ), &HFS_file_opener );
	}
}

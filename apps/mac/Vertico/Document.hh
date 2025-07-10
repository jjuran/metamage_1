/*
	Document.hh
	-----------
*/

#ifndef DOCUMENT_HH
#define DOCUMENT_HH

// Mac OS
//#include <Files.h>
struct FSSpec;


namespace Vertico
{
	
	void OpenDocument( const FSSpec& file );
	
}

#endif

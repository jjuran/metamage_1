/*
	strset.cc
	---------
*/

#include "vxo-string/strset.hh"

// Standard C++
#include <algorithm>


#pragma exceptions off


namespace vxo
{

StrSet::iterator StrSet::find( const plus::string& item )
{
	iterator lb = std::lower_bound( begin(), end(), item );
	
	if ( lb != end()  &&  *lb != item )
	{
		lb = end();
	}
	
	return lb;
}

StrSet::iterator StrSet::found( const plus::string& item )
{
	iterator lb = std::lower_bound( begin(), end(), item );
	
	if ( lb == end()  ||  *lb != item )
	{
		lb = NULL;
	}
	
	return lb;
}

bool StrSet::insert( const plus::string& item )
{
	iterator lb = std::lower_bound( begin(), end(), item );
	
	if ( lb == end()  ||  *lb != item )
	{
		Box* inserted = insert_n( (Box*) lb, 1 );
		
		static_cast< String& >( *inserted ) = item;
		
		return true;
	}
	
	return false;
}

}

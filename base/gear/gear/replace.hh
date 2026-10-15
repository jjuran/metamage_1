/*
	gear/replace.hh
	---------------
*/

#ifndef GEAR_REPLACE_HH
#define GEAR_REPLACE_HH


namespace gear
{

inline
void replace_bytes( char* p, long n, char a, char b )
{
	while ( n-- > 0 )
	{
		if ( *p++ == a )
		{
			p[ -1 ] = b;
		}
	}
}

}

#endif

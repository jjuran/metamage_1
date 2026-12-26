/*
	include.cc
	----------
*/

#include "include.hh"

// POSIX
#include <fcntl.h>
#include <sys/stat.h>

// Standard C
#include <stdlib.h>
#include <string.h>

// Standard C++
#include <vector>

// Extended API Set Part 2
#include "extended-api-set/part-2.h"

// iota
#include "iota/strings.hh"

// plus
#include "plus/var_string.hh"

// vxo-string
#include "vxo-string/strmap.hh"
#include "vxo-string/strset.hh"

// poseven
#include "poseven/functions/write.hh"
#include "poseven/types/errno_t.hh"

// mxcpp
#include "config.hh"
#include "exception.hh"
#include "macro.hh"
#include "pragma_once.hh"
#include "preprocess.hh"


using vxo::StrSet;

typedef vxo::StrMap_to< vxo::String > StrMap;

namespace tool
{
	
	namespace p7 = poseven;
	
	
	string_constant_vector global_include_search_paths;
	
	static std::vector< int > global_include_search_dirs;
	
	static StrSet global_paths_once_included;
	static StrMap global_memoized_include_guards;
	
	
	static inline
	int open_dir( const char* path )
	{
		int fd = open( path, O_RDONLY | O_DIRECTORY );
		
		p7::throw_posix_result( fd );
		
		return fd;
	}
	
	static size_t open_dirs()
	{
		const size_t n = global_include_search_paths.size();
		
		global_include_search_dirs.reserve( n );
		
		typedef string_constant_vector::const_iterator Iter;
		
		#define paths global_include_search_paths
		
		for ( Iter it = paths.begin();  it != paths.end();  ++it )
		{
			global_include_search_dirs.push_back( open_dir( *it ) );
		}
		
		#undef paths
		
		return n;
	}
	
	void mark_current_source_once_included()
	{
		const plus::string& path = get_current_source_path();
		
		global_paths_once_included.insert( path );
	}
	
	void memoize_include_guard( const plus::string& file, const plus::string& guard )
	{
		global_memoized_include_guards[ file ] = guard;
	}
	
	static bool should_skip_include( const plus::string& path )
	{
		if ( global_paths_once_included.found( path ) )
		{
			return true;
		}
		
		StrMap::const_iterator it = global_memoized_include_guards.found( path );
		
		return it  &&  is_defined( it->second );
	}
	
	static size_t lookup_path( const plus::string& pathname )
	{
		const char* path = pathname.c_str();
		
		for ( size_t i = 0;  i < global_include_search_dirs.size();  ++i )
		{
			const int dirfd = global_include_search_dirs[ i ];
			
			struct stat sb;
			
			bool exists = dirfd >= 0  &&  fstatat( dirfd, path, &sb, 0 ) == 0;
			
			/*
				Don't just match any existing item.  If we're including
				<foo>, and foo/bar.h exists, we don't want to match foo/.
			*/
			
			if ( exists  &&  S_ISREG( sb.st_mode ) )
			{
				return i;
			}
		}
		
		throw exception( path );
	}
	
	void include_file( const plus::string& target )
	{
		const char* quote = target.c_str();
		
		const char* begin = quote + 1;
		
		const char end_char = *quote == '<' ? '>'
		                    : *quote == '"' ? '"'
		                    :                 '\0';
		
		plus::string include_path;
		
		if ( end_char != '\0' )
		{
			const char* end = strchr( begin, end_char );
			
			if ( end == NULL )
			{
				throw unterminated_include_path();
			}
			
			include_path.assign( begin, end );
		}
		else
		{
			if ( const macro_t* macro = find_macro( target ) )
			{
				if ( macro->pattern().size() > 1 )
				{
					throw exception( "#include MACRO where MACRO takes arguments" );
				}
				
				const token_list& replacement = macro->replacement();
				
				const size_t n_tokens = replacement.size();
				
				if ( n_tokens == 1 )
				{
					const plus::string& actual_target = replacement[0];
					
					if ( actual_target[0] != '"' )
					{
						throw exception( "#include MACRO where MACRO is not a string literal" );
					}
					
					include_path.assign( &actual_target[1], actual_target.size() - 2 );
				}
				else if ( n_tokens >= 3 )
				{
					if ( replacement[0] != "<"  ||  replacement[ n_tokens - 1 ] != ">" )
					{
						throw exception( "#include MACRO where MACRO is not within angle brackets" );
					}
					
					plus::var_string actual_path = replacement[1];
					
					for ( int i = 2;  i < n_tokens - 1;  ++i )
					{
						actual_path += replacement[ i ];
					}
					
					include_path.swap( actual_path );
				}
				else
				{
					throw exception( "#include MACRO where MACRO is two tokens." );
				}
				
			}
			else
			{
				throw exception( "Include is not \"\" or <>, or a macro" );
			}
		}
		
		if ( should_skip_include( include_path ) )
		{
			return;
		}
		else if ( including_once() )
		{
			global_paths_once_included.insert( include_path );
		}
		
		static const size_t n_search_dirs = open_dirs();
		
		const size_t i = lookup_path( include_path );
		
		const int dirfd = global_include_search_dirs[ i ];
		
		const char* found_path = global_include_search_paths[ i ];
		
		
		if ( global_config_debug )
		{
			p7::write( p7::stderr_fileno, include_path );
			
			p7::write( p7::stderr_fileno, STR_LEN( "\n" ) );
		}
		
		preprocess_file( found_path, dirfd, include_path );
	}
	
}

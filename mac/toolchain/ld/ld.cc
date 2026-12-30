/*
	ld.cc
	-----
*/

// Standard C++
#include <list>

// Standard C
#include <stdio.h>
#include <string.h>

// iota
#include "iota/strings.hh"

// gear
#include "gear/quad.hh"
#include "gear/replace.hh"

// plus
#include "plus/mac_utf8.hh"
#include "plus/string/concat.hh"

// vxo
#include "vxo/ptrvec.hh"

// poseven
#include "poseven/extras/load.hh"
#include "poseven/extras/splat.hh"
#include "poseven/functions/basename.hh"
#include "poseven/functions/execvp.hh"
#include "poseven/functions/open.hh"
#include "poseven/functions/read.hh"
#include "poseven/functions/vfork.hh"
#include "poseven/functions/waitpid.hh"
#include "poseven/types/exit_t.hh"
#include "poseven/types/fd_t.hh"

// pfiles
#include "pfiles/common.hh"

// Orion
#include "Orion/Main.hh"

// metrowerks
#include "metrowerks/object_file.hh"

// one_path
#include "one_path/find_SDK_dir.hh"


#define UTF8_ZERO_WIDTH_SPACE  "\xe2\x80\x8b"
#define UTF8_PILCROW           "\xc2\xb6"

#define PATH_MARKER  UTF8_ZERO_WIDTH_SPACE UTF8_PILCROW


namespace tool
{
	
	namespace p7 = poseven;
	namespace mw = metrowerks;
	
	
	using namespace io::path_descent_operators;
	
	
	typedef vxo::UPtrVec< const char > CStrVec;
	
	enum MacAPI
	{
		kMacAPINone,
		kMacAPIBlue,
		kMacAPICarbon
	};
	
	const char* gMacAPINames[] =
	{
		"(None)",
		"(Blue)",
		"Carbon"
	};
	
	static MacAPI gMacAPI = kMacAPINone;
	
	static bool gPCrel  = false;
	static bool gCFM68K = false;
	
	static const char* gFirstObjectFilePath = NULL;
	
	
	static const char* MWLibs_names[] =
	{
		"NoArchitecture",
		"MW68KLibraries",
		"MWPPCLibraries",
	};
	
	enum Architecture
	{
		arch_none,
		arch_m68k,
		arch_ppc,
		
	#if __MC68K__
		
		arch_default = arch_m68k
		
	#elif __POWERPC__
		
		arch_default = arch_ppc
		
	#else
		
		arch_default = arch_none
		
	#endif
	};
	
	static Architecture arch = arch_default;
	
	static const char* output_pathname = NULL;
	
	static bool sym     = true;
	static bool debug   = true;
	static bool dry_run = false;
	static bool verbose = false;
	
	
	template < class Iter >
	plus::string join( Iter begin, Iter end )
	{
		if ( begin == end )
		{
			return "";
		}
		
		plus::var_string result = *begin++;
		
		while ( begin != end )
		{
			result += " ";
			result += *begin++;
		}
		
		return result;
	}
	
	
	static plus::string get_Libraries_subdir( const char* name )
	{
		static plus::string Libraries = find_SDK_dir() + "/Libraries/";
		
		return Libraries + name;
	}
	
	static plus::string get_PPCLibraries()
	{
		return get_Libraries_subdir( "PPCLibraries" );
	}
	
	static plus::string get_SharedLibraries()
	{
		return get_Libraries_subdir( "SharedLibraries" );
	}
	
	static plus::string FindSystemLib( const plus::string& libName )
	{
		char const* const MWLibs_name = MWLibs_names[ arch ];
		
		const plus::string a = get_Libraries_subdir( MWLibs_name ) / libName;
		
		if ( io::file_exists( a ) )
		{
			return a;
		}
		
		if ( arch == arch_ppc )
		{
			const plus::string b = get_PPCLibraries() / libName;
			
			if ( io::file_exists( b ) )
			{
				return b;
			}
		}
		
		if ( arch == arch_ppc  ||  gCFM68K )
		{
			const plus::string c = get_SharedLibraries() / libName;
			
			if ( io::file_exists( c ) )
			{
				return c;
			}
		}
		
		fprintf( stderr, "System library missing: %s\n", libName.c_str() );
		
		throw p7::exit_failure;
	}
	
	
	static Architecture read_arch( const char* arch )
	{
		if ( strcmp( arch, "m68k" ) == 0 )
		{
			return arch_m68k;
		}
		
		if ( strcmp( arch, "ppc" ) == 0 )
		{
			return arch_ppc;
		}
		
		return arch_none;
	}
	
	CStrVec gLibraryDirs;
	
	static void RememberLibraryDir( const char* pathname )
	{
		gLibraryDirs.push_back( pathname );
	}
	
	static plus::string FindLibrary( const char* lib )
	{
		typedef CStrVec::const_iterator Iter;
		
		plus::string filename = plus::concat( lib, STR_LEN( ".lib" ) );
		
		for ( Iter it = gLibraryDirs.begin();  it != gLibraryDirs.end();  ++it )
		{
			plus::string pathname = plus::string( *it ) / filename;
			
			if ( io::file_exists( pathname ) )
			{
				return pathname;
			}
		}
		
		fprintf( stderr, "ld: can't find library: %s\n", lib );
		
		throw p7::exit_failure;
	}
	
	enum ProductType
	{
		kProductTool,
		kProductCodeResource,
		kProductDriverOrDA,
		kProductSharedLib,
		kProductApp
	};
	
	static ProductType gProductType = kProductTool;
	
	static const char* gFileType    = NULL;
	static const char* gFileCreator = NULL;
	
	static const char* store_string( const plus::string& string )
	{
		static std::list< plus::string > static_string_storage;
		
		static_string_storage.push_back( string );
		
		return static_string_storage.back().c_str();
	}
	
	
	static void check_object_file( p7::fd_t object_file_stream )
	{
		mw::object_file_header file_header;
		
		ssize_t bytes_read = p7::read( object_file_stream,
		                               (char*) &file_header,
		                               sizeof file_header );
		
		if ( bytes_read != sizeof file_header )
		{
			// complain
			return;
		}
		
		if ( file_header.magic_number != mw::object_file_magic )
		{
			// complain
			return;
		}
		
		if ( file_header.cpu_arch != mw::cpu_m68k )
		{
			// complain
			return;
		}
		
		enum
		{
			buffer_size = 512,
		};
		
		uint32_t u32_aligned_buffer[ buffer_size / sizeof (uint32_t) + 1 ];
		
		char* buffer = (char*) u32_aligned_buffer;
		
		bytes_read = p7::read( object_file_stream, buffer, buffer_size );
		
		const char *const buffer_begin = buffer;  // appease picky compilers
		const char *const buffer_end   = buffer + bytes_read;
		
		buffer[ bytes_read ] = '\0';  // ensure we can find a NUL byte
		
		const char* p = strchr( buffer_begin, '\0' );
		
		p += 4 - ((int) p & 0x3);  // skip padding
		
		if ( p + sizeof (mw::runtime_block) <= buffer_end )
		{
			const mw::runtime_block& rt = *(const mw::runtime_block*) p;
			
			gCFM68K = rt.runtime_arch == mw::runtime_cfm68k;
		}
		else
		{
			/*
				It's highly unlikely that a pathname would be
				this long, but if it happens, let me know.
			*/
			
			p7::throw_errno( ENAMETOOLONG );
		}
	}
	
	static void check_object_file( const char* path )
	{
		check_object_file( p7::open( path, p7::o_rdonly ) );
	}
	
	
	static
	void do_hyphen_option( char**& argv, CStrVec& command_args )
	{
		const char* arg = argv[0];
		
		switch ( arg[ 1 ] )
		{
			case 'n':
				dry_run = true;
				break;
			
			case 'v':
				verbose = true;
				break;
			
			case 'a':
				if ( strcmp( arg + 1, "arch" ) == 0 )
				{
					arch = read_arch( *++argv );
				}
				
				break;
			
			case 'd':
				if ( strcmp( arg + 1, "dynamic" ) == 0 )
				{
					gProductType = kProductSharedLib;
				}
				
				break;
			
			case 'm':
				if ( strcmp( arg + 2, "pcrel" ) == 0 )
				{
					gPCrel = true;
				}
				
				break;
			
			case 'S':
				if ( arg[2] == '\0' )
				{
					sym = false;
				}
				
				break;
			
			case 's':
				if ( arg[2] == '\0' )
				{
					sym = false;
					debug = false;
				}
				
				break;
			
			case 'w':
				if ( arg[2] == 'i'  &&  arg[3] == '\0' )
				{
					command_args.push_back( arg );
				}
				
				break;
			
			case 'r':
				if ( arg[2] == 't'  &&  arg[3] == '\0' )
				{
					command_args.push_back(    arg  );
					command_args.push_back( *++argv );
				}
				else if ( strcmp( arg + 1, "rsrcname" ) == 0 )
				{
					command_args.push_back(    arg  );
					command_args.push_back( *++argv );
				}
				
				break;
			
			case 'o':
				if ( arg[2] == '\0' )
				{
					output_pathname = *++argv;
				}
				
				break;
			
			case 'l':
				// new block
				{
					const char* lib_name = arg + 2;  // skip "-l"
					
					plus::string library_pathname = FindLibrary( lib_name );
					
					/*
						Link __tool first, if present.
						This hack is necessary on 68K to ensure that
						_relix_main() resides within the first 32K,
						accessible by JMP or JSR from the startup code.
					*/
					
					const bool expedited = strcmp( lib_name, "__tool" ) == 0;
					
					command_args.insert( ( expedited ? command_args.begin()
					                                 : command_args.end() ),
					                       PATH_MARKER );
					
					command_args.insert( ( expedited ? command_args.begin() + 1
					                                 : command_args.end() ),
					                       store_string( library_pathname ) );
				}
				
				break;
			
			case 'L':
				RememberLibraryDir( arg + 2 );
				break;
			
			default:
				break;
		}
	}
	
	static
	void do_plus_option( const char* arg, CStrVec& command_args )
	{
		if ( const char* equals = strchr( arg, '=' ) )
		{
			plus::var_string option( arg, equals );
			
			option[0] = '-';
			
			command_args.push_back( store_string( option ) );
			
			command_args.push_back( equals + 1 );
		}
		else
		{
			// error
		}
	}
	
	static bool do_special_case_arg( const char* arg )
	{
		plus::string filename = p7::basename( arg );
		
		if ( filename == "CarbonLib" )
		{
			gMacAPI = kMacAPICarbon;
		}
		else if ( filename == "InterfaceLib" )
		{
			gMacAPI = kMacAPIBlue;
		}
		else if ( filename == "PkgInfo" )
		{
			plus::string pkgInfo = p7::load( arg );
			
			if ( pkgInfo.length() < sizeof 'Type' + sizeof 'Crtr' )
			{
				fprintf( stderr, "%s\n", "ld: PkgInfo shorter than 8 bytes" );
				
				throw p7::exit_failure;
			}
			
			plus::string type   ( pkgInfo.data(),     4 );
			plus::string creator( pkgInfo.data() + 4, 4 );
			
			gFileType    = store_string( plus::utf8_from_mac( type    ) );
			gFileCreator = store_string( plus::utf8_from_mac( creator ) );
			
			const uint32_t typeCode = gear::decode_quad( type.data() );
			
			switch ( typeCode )
			{
				case 'APPL':
					gProductType = kProductApp;
					break;
				
				case 'INIT':
					gProductType = kProductCodeResource;
					break;
				
				case 'DRVR':
				case 'dfil':
					gProductType = kProductDriverOrDA;
					break;
				
				default:
					fprintf( stderr, "%s\n", "ld: unknown PkgInfo file type" );
			}
			
			return false;  // Not a library
		}
		
		return true;
	}
	
	static inline
	bool ends_with_dot_o( const char* s )
	{
		const size_t len = strlen( s );
		
		const ssize_t base_len = len - STRLEN( ".o" );
		
		return base_len > 0  &&  memcmp( &s[ base_len ], STR_LEN( ".o" ) ) == 0;
	}
	
	static
	void do_bare_argument( const char* arg, CStrVec& command_args )
	{
		const bool needs_link = do_special_case_arg( arg );
		
		if ( !needs_link )
		{
			return;
		}
		
		const bool is_pathname = strchr( arg, '/' ) != NULL;
		
		if ( is_pathname  &&  gFirstObjectFilePath == NULL )
		{
			if ( ends_with_dot_o( arg ) )
			{
				gFirstObjectFilePath = arg;
				
				check_object_file( gFirstObjectFilePath );
			}
		}
		
		const char* path = is_pathname ? arg
		                               : store_string( FindSystemLib( arg ) );
		
		command_args.push_back( PATH_MARKER );
		command_args.push_back( path );
	}
	
	static
	void fix_newlines( const char* path )
	{
		plus::var_string s = p7::load( path );
		
		gear::replace_bytes( s.begin(), s.size(), '\r', '\n' );
		
		p7::splat( path, s );
	}
	
	int Main( int argc, char** argv )
	{
		CStrVec command_args;
		
		while ( const char* arg = *++argv )
		{
			if ( arg[0] == '-' )
			{
				do_hyphen_option( argv, command_args );
			}
			else if ( arg[0] == '+' )
			{
				do_plus_option( arg, command_args );
			}
			else
			{
				do_bare_argument( arg, command_args );
			}
		}
		
		if ( output_pathname == NULL )
		{
			fprintf( stderr, "%s\n", "ld: -o is required" );
			
			return 1;
		}
		
		CStrVec command;
		
		command.push_back( "tlsrvr"   );
		command.push_back( "--escape" );  // escape args to prevent expansion
		command.push_back( "--"       );  // stop interpreting options here
		
		switch ( arch )
		{
			default:
			case arch_none:
				fprintf( stderr, "%s\n", "ld: invalid architecture" );
				
				return 1;
			
			case arch_m68k:
				command.push_back( "MWLink68K" );
				
				if ( ! gPCrel )
				{
					command.push_back( "-model" );
					command.push_back( gCFM68K ? "CFMflatdf" : "far" );
				}
				break;
			
			case arch_ppc:
				command.push_back( "MWLinkPPC" );
				break;
		}
		
		switch ( gProductType )
		{
			case kProductCodeResource:
				command.push_back( "-xm"        );
				command.push_back( "c"          );
				
				if ( ! gPCrel )
				{
					command.push_back( "-rsrcfar" );
				}
				
				/*
					TODO:  Not all code resources are INITs generally,
					but at the moment INITs are the only ones supported,
					so having them locked in the system heap makes sense.
				*/
				
				command.push_back( "-rsrcflags" );
				command.push_back( "system,locked" );
				break;
			
			case kProductDriverOrDA:
				command.push_back( "-xm"          );
				command.push_back( "c"            );
				command.push_back( "-custom"      );
				command.push_back( "-main"        );
				command.push_back( "_DRVR_header" );
				break;
			
			case kProductSharedLib:
				command.push_back( "-xm"          );
				command.push_back( "s"            );
				command.push_back( "-init"        );
				command.push_back( "__initialize" );
				command.push_back( "-term"        );
				command.push_back( "__terminate"  );
				command.push_back( "-export"      );
				command.push_back( "pragma"       );
				break;
			
			default:
			case kProductTool:
				if ( gCFM68K )
				{
					command.push_back( "-xm"      );
					command.push_back( "s"        );
				}
				else if ( arch == arch_m68k )
				{
					command.push_back( "-xm"      );
					command.push_back( "c"        );
					
					if ( ! gPCrel )
					{
						command.push_back( "-rsrcfar" );
					}
					
					command.push_back( "-rt"      );
					command.push_back( "Tool=0"   );
				}
				else
				{
					command.push_back( "-xm"      );
					command.push_back( "s"        );
					
					/*
						MWLinkPPC complains if a shlb is larger than
						the default size, even though the size is
						meaningless since this isn't an app.
					*/
					
					command.push_back( "-sizemin" );
					command.push_back( "4096"     );
					command.push_back( "-sizemax" );
					command.push_back( "8192"     );
					
					plus::var_string output_name;
					
					output_name  = p7::basename( output_pathname );
					output_name += ' ';
					output_name += gMacAPINames[ gMacAPI ];
					
					command.push_back( "-name" );
					command.push_back( store_string( output_name ) );
				}
				
				command.push_back( "-main"       );
				command.push_back( "_relix_main" );
				
				gFileType    = "Tool";
				gFileCreator = "Poof";
				
				break;
			
			case kProductApp:
				command.push_back( "-xm"      );
				command.push_back( "a"        );
				command.push_back( "-sizemin" );
				command.push_back( "4096"     );
				command.push_back( "-sizemax" );
				command.push_back( "8192"     );
				
				if ( arch == arch_ppc )
				{
					/*
						CFMLateImport requires a non-packed data segment.
					*/
					
					command.push_back( "-b" );
				}
				
				command.push_back( "-dead" );
				
				command.push_back( arch == arch_m68k ? "code" : "off" );
				
				break;
		}
		
		if ( gFileType )
		{
			command.push_back( "-t"      );
			command.push_back( gFileType );
		}
		
		if ( gFileCreator )
		{
			command.push_back( "-c"         );
			command.push_back( gFileCreator );
		}
		
		if ( sym )
		{
			command.push_back( "-sym" );
			command.push_back( "full" );
		}
		
		if ( debug )
		{
			if ( arch == arch_ppc )
			{
				command.push_back( "-tb" );
				command.push_back( "on"  );
			}
		}
		
		plus::string linkmap_pathname = plus::concat( output_pathname, ".map" );
		
		command.push_back( "-o" );
		command.push_back( PATH_MARKER );
		command.push_back( output_pathname );
		
		command.push_back( "-map" );
		command.push_back( PATH_MARKER );
		command.push_back( linkmap_pathname.c_str() );
		
		command.push_back( "-cmap" );
		command.push_back( "R*ch" );
		
		command.insert( command.end(),
		                command_args.begin(),
		                command_args.end() );
		
		int unlinked = ::unlink( output_pathname );
		
		if ( unlinked < 0  &&  errno != ENOENT )
		{
			p7::throw_errno( errno );
		}
		
		if ( verbose )
		{
			plus::var_string output = join( command.begin(), command.end() );
			
			output += '\n';
			
			write( STDOUT_FILENO, output.data(), output.size() );
		}
		
		command.push_back( NULL );
		
		if ( dry_run )
		{
			return 0;
		}
		
		/*
			In our PPC-hosted builds with CodeWarrior Pro 6, we've never
			had to filter 68K link warnings.  But with 68K-hosted builds
			in CodeWarrior Pro 4, we do.
		*/
		
		const bool filtering = arch == arch_default;
		
		int pipe_ends[2];
		
		if ( filtering )
		{
			p7::throw_posix_result( pipe( pipe_ends ) );
		}
		
		p7::pid_t tlsrvr_pid = POSEVEN_VFORK();
		
		if ( tlsrvr_pid == 0 )
		{
			if ( filtering )
			{
				close( pipe_ends[0] );  // close reader
				
				dup2( pipe_ends[1], STDERR_FILENO );
				
				close( pipe_ends[1] );  // close spare writer
			}
			
			p7::execvp( &command[0] );
		}
		
		if ( filtering )
		{
			close( pipe_ends[1] );  // close writer
			
			p7::pid_t filter_pid = POSEVEN_VFORK();
			
			if ( filter_pid == 0 )
			{
				dup2( STDERR_FILENO, STDOUT_FILENO );  // stdout to stderr
				dup2( pipe_ends[0],  STDIN_FILENO  );  // stdin to pipe reader
				
				close( pipe_ends[0] );  // close spare reader
				
			#if __MC68K__
				
				const char* filter = "filter-mwlink68k22-warnings.pl";
				
			#else
				
				const char* filter = "filter-mwlinkppc24-warnings.pl";
				
			#endif
				
				const char *const filter_argv[] = { filter, NULL };
				
				p7::execvp( filter_argv );
			}
			
			close( pipe_ends[0] );  // close reader
			
			p7::waitpid( filter_pid );
		}
		
		p7::wait_t wait_status = p7::waitpid( tlsrvr_pid );
		
		p7::exit_t exit_status = exit_from_wait( wait_status );
		
		if ( exit_status != 0 )
		{
			return exit_status;
		}
		
		fix_newlines( linkmap_pathname.c_str() );
		
		if ( arch == arch_m68k  &&  ! gCFM68K )
		{
			const char* postlink_argv[] =
			{
				NULL,
				"--",
				output_pathname,
				NULL,
			};
			
			if ( gProductType == kProductTool )
			{
				postlink_argv[ 0 ] = "postlink-68k-tool";
				
				if ( ! sym )
				{
					postlink_argv[ 1 ] = "--data-fork";
				}
			}
			else if ( gProductType == kProductDriverOrDA )
			{
				postlink_argv[ 0 ] = "postlink-68k-drvr";
			}
			else if ( gProductType == kProductCodeResource )
			{
				postlink_argv[ 0 ] = "postlink-68k-standalone";
			}
			else if ( gProductType == kProductApp  &&  ! sym )
			{
				/*
					Patch the application runtime to avoid _HWPriv,
					so it can run on older systems -- unless this is
					a symbolics build, in which case (a) we don't want
					to modify the code (which might confuse the debugger)
					and (b) older systems aren't important, since you
					won't be running a source-level debugger there.
				*/
				
				postlink_argv[ 0 ] = "postlink-68k-appl";
			}
			
			if ( postlink_argv[ 0 ] )
			{
				p7::execvp( postlink_argv );
			}
		}
		
		return exit_status;
	}
	
}

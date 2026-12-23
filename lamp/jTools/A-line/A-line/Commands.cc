/*
	Commands.cc
	-----------
	
	Joshua Juran
*/

#include "A-line/Commands.hh"

// Standard C
#include <stdlib.h>


namespace tool
{
	
	Command MakeCommand( const char* a, const char* b )
	{
		Command result;
		
		result.push_back( a );
		result.push_back( b );
		
		return result;
	}
	
	Command& AugmentCommand( Command& command, const Command& more )
	{
		command.insert( command.end(), more.begin(), more.end() );
		
		return command;
	}
	
	Command& AugmentCommand( Command& command, const StringVector& more )
	{
		for ( size_t i = 0;  i < more.size();  ++i )
		{
			command.push_back( more[ i ].c_str() );
		}
		
		return command;
	}
	
	Command OutputOption( const char* pathname )
	{
		return MakeCommand( "-o", pathname );
	}
	
	
	CommandGenerator::CommandGenerator( const TargetInfo& target )
	:
		target( target ),
		m68k  ( target.platform & arch68K               ),
		ppc   ( target.platform & archPPC               ),
		x86   ( target.platform & archX86               ),
		pc_rel( target.platform & model_near  &&  m68k  ),
		a4    ( target.platform & runtimeA4CodeResource ),
		a5    ( target.platform & runtimeA5CodeSegments ),
		cfm   ( target.platform & runtimeCodeFragments  ),
		machO ( target.platform & runtimeMachO          ),
		blue  ( target.platform & apiMacBlue            ),
		carbon( target.platform & apiMacCarbon          ),
		sym   ( target.build     == buildSymbolics ),
		debug ( target.build     != buildRelease   ),
		gnu   ( target.toolchain == toolchainUnix  )
	{
	}
	
	const char* CommandGenerator::UnixCompilerName() const
	{
		if ( const char* cc = getenv( "CC" ) )
		{
			return cc;
		}
		
		return gnu ? "cc" : "mwcc";
	}
	
	Command CommandGenerator::CompilerName() const
	{
		return MakeCommand( UnixCompilerName(), "-c" );
	}
	
	const char* CommandGenerator::LinkerName() const
	{
		if ( const char* ld = getenv( "LD" ) )
		{
			return ld;
		}
		
		return gnu ? "c++" : "ld";
	}
	
	Command CommandGenerator::LanguageOptions() const
	{
		Command result;
		
		if ( machO )
		{
			// Pascal strings are Mac-only, but implied until OS X
			result.push_back( "-fpascal-strings" );
			
			if ( ppc )
			{
				result.push_back( "-fasm-blocks" );
			}
		}
		
		if ( !gnu )
		{
			// gcc won't compile shared_ptr without RTTI;
			// otherwise we can turn it off since we don't use it
			result.push_back( "-fno-rtti" );
		}
		
		return result;
	}
	
	Command CommandGenerator::TargetArchitecture() const
	{
		if ( ! ALINE_CROSS_DEVELOPMENT )
		{
			return Command();
		}
		
		const char* arch = ppc  ? "ppc"
		                 : m68k ? "m68k"
		                 :        "i386";
		
		return MakeCommand( "-arch", arch );
	}
	
	Command CommandGenerator::CodeGenOptions() const
	{
		Command result;
		
		const char* optimization = sym   ? "-O0"
		                         : debug ? "-O2"
		                         : gnu   ? "-O2"
		                         :         "-O4";
		
		result.push_back( optimization );
		
		if ( sym )
		{
			result.push_back( "-g" );
		}
		
		if ( pc_rel )
		{
			result.push_back( "-mpcrel" );
		}
		
		if ( m68k && cfm )
		{
			result.push_back( "-mCFM" );
		}
		
		if ( a4 )
		{
			result.push_back( "-mA4-globals" );
		}
		
		return result;
	}
	
	Command CommandGenerator::AllCompilerOptions() const
	{
		Command result;
		
		AugmentCommand( result, TargetArchitecture() );
		AugmentCommand( result, LanguageOptions   () );
		AugmentCommand( result, CodeGenOptions    () );
		
		return result;
	}
	
	const char* CommandGenerator::LinkerOptions() const
	{
		return + sym || gnu ? ""
		       : debug      ? "-S"
		       :              "-s";
	}
	
}

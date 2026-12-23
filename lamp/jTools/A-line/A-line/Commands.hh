/*	===========
 *	Commands.hh
 *	===========
 */

#ifndef ALINE_COMMANDS_HH
#define ALINE_COMMANDS_HH

// A-line
#include "A-line/StrConVector.hh"
#include "A-line/StringVector.hh"
#include "A-line/TargetInfo.hh"


namespace tool
{
	
	typedef StrConVector Command;
	
	
	Command MakeCommand( const char* a, const char* b );
	
	Command& AugmentCommand( Command& command, const Command&      more );
	Command& AugmentCommand( Command& command, const StringVector& more );
	
	Command OutputOption( const char* pathname );
	
	struct CommandGenerator
	{
		TargetInfo target;
		
		bool m68k, ppc, x86;
		bool pc_rel;  // model near
		bool a4, a5, cfm, machO;
		bool blue, carbon;
		bool sym, debug;
		bool gnu;
		
		CommandGenerator( const TargetInfo& target );
		
		const char* UnixCompilerName() const;
		
		Command CompilerName() const;
		
		const char* LinkerName() const;
		
		Command TargetArchitecture() const;
		
		Command LanguageOptions() const;
		
		
		const char* Optimization() const
		{
			return   sym   ? "-O0"
			       : debug ? "-O2"
			       : gnu   ? "-O2"
			       :         "-O4";
		}
		
		Command CodeGenOptions() const;
		
		Command AllCompilerOptions() const;
		
		Command ResourceTypeAndID( const char* type_and_id ) const
		{
			return MakeCommand( "-rt", type_and_id );
		}
		
		Command ResourceName( const char* name ) const
		{
			return MakeCommand( "-rsrcname", name );
		}
		
		// CodeWarrior only
		const char* MWTargetSharedLibrary() const
		{
			return "-dynamic";
		}
		
		const char* LinkerOptions() const;
		
	};
	
}

#endif

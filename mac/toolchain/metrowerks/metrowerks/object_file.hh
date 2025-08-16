/*
	object_file.hh
	--------------
*/

#ifndef METROWERKS_OBJECTFILE_HH
#define METROWERKS_OBJECTFILE_HH

// Standard C
#include <stdint.h>

// iota
#include "iota/typed_enum.hh"


namespace metrowerks
{
	
	TYPED_ENUM( magic_number_t, uint32_t )
	{
		object_file_magic   = 'MWOB',
		runtime_block_magic = 0xfeedbead
	};
	
	TYPED_ENUM( cpu_architecture, uint32_t )
	{
		cpu_unknown = 0,
		
		cpu_m68k    = 'M68K',
		cpu_powerpc = 'PPC '
	};
	
	TYPED_ENUM( runtime_architecture, uint32_t )
	{
		runtime_native = 0,
		runtime_cfm68k = 1
	};
	
	
	struct object_file_header
	{
		magic_number_t    magic_number;
		cpu_architecture  cpu_arch;
		
		uint32_t _8, _12, _16, _20, _24, _28, _32, _36;
		
		uint32_t object_offset;
		uint32_t object_length;
	};
	
	struct runtime_block
	{
		magic_number_t        magic_number;
		runtime_architecture  runtime_arch;
	};
	
	struct object_header
	{
		magic_number_t magic_number;
		
		uint32_t _4, _8, _12, _16;
		
		uint32_t sym_offset;
		uint32_t sym_length;
	};
	
}

#endif

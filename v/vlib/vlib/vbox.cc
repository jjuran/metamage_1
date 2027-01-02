/*
	vbox.cc
	-------
*/

#include "vlib/vbox.hh"

// iota
#include "iota/swap.hh"

// vxo
#include "vxo/datum_access.hh"
#include "vxo/datum_alloc.hh"
#include "vxo/extent.hh"


namespace vlib
{
	
	static inline
	bool string_has_extent( const vu_string& string )
	{
		return margin( string ) < ~vxo::delete_never;
	}
	
	static inline
	bool bigint_has_extent( const vu_ibox& ibox )
	{
		return ibox.size > 0;
	}
	
	bool vbox::has_extent() const
	{
		int8_t type = u.alloc.type;
		
		return (type < 0)                                                ||
		       (type == Vbox_string  &&  string_has_extent( u.string ))  ||
		       (type == Vbox_bigint  &&  bigint_has_extent( u.ibox   ));
	}
	
	vbox::~vbox()
	{
		if ( has_extent() )
		{
			vxo::extent_release( u.alloc.pointer );
			
			u.alloc.type = 0;
		}
	}
	
	void vbox::secret() const
	{
		if ( has_extent() )
		{
			vxo::extent_set_selfdestruct( (char*) u.alloc.pointer );
		}
	}
	
	void vbox::unshare()
	{
		if ( has_extent() )
		{
			u.alloc.pointer = vxo::extent_unshare( (char*) u.alloc.pointer );
		}
		else if ( margin( u.string ) < 0 )
		{
			/*
				This string was statically allocated.
			*/
			
			allocate_data( u.string, u.alloc.pointer, u.alloc.length );
		}
	}
	
	vbox::vbox( const vbox& that )
	{
		u = that.u;
		
		if ( has_extent() )
		{
			vxo::extent_add_ref( u.alloc.pointer );
		}
	}
	
	vbox& vbox::operator=( const vbox& that )
	{
		if ( that.has_extent() )
		{
			vxo::extent_add_ref( that.u.alloc.pointer );
		}
		
		/*
			In the event of `v = rest( v )`, destroying v could deallocate
			the memory storing the vbox we're going to copy.  So copy it to
			the stack first.
		*/
		
		vu tmp = that.u;
		
		if ( has_extent() )
		{
			vxo::extent_release( u.alloc.pointer );
		}
		
		u = tmp;
		
		return *this;
	}
	
	vbox::vbox( const vu_string& s, char semantics, short flags )
	{
		(vu_string&) *this = s;
		
		if ( string_has_extent( u.string ) )
		{
			vxo::extent_add_ref( u.alloc.pointer );
		}
		
		u.alloc.type      = Vbox_string;
		u.alloc.semantics = semantics;
		u.alloc.flags     = flags;
	}
	
	vbox::vbox( const vu_ibox& ix, char semantics, short flags )
	{
		(vu_ibox&) *this = ix;
		
		if ( bigint_has_extent( u.ibox ) )
		{
			vxo::extent_add_ref( u.alloc.pointer );
		}
		
		u.alloc.type      = Vbox_bigint;
		u.alloc.semantics = semantics;
		u.alloc.flags     = flags;
	}
	
	vbox::vbox( unsigned long n, destructor dtor,
	                             duplicator dup, char semantics )
	{
		char* extent = vxo::extent_alloc( n, dtor, dup );
		
		u.alloc.pointer   = extent;
		u.alloc.type      = Vbox_alloc;
		u.alloc.semantics = semantics;
		u.alloc.flags     = 0;
	}
	
	void vbox::swap( vbox& v )
	{
		using iota::swap;
		
		swap( u, v.u );
	}
	
	const void* vbox::transfer_extent()
	{
		if ( refcount() == 1 )
		{
			const void* pointer = u.alloc.pointer;
			
			u.alloc.pointer = 0;  // NULL
			u.alloc.type    = 0;
			
			return pointer;
		}
		
		return 0;  // NULL
	}
	
	unsigned long vbox::refcount() const
	{
		if ( has_extent() )
		{
			return vxo::extent_refcount( u.alloc.pointer );
		}
		
		return 0;
	}
	
	unsigned long area( const vbox& box )
	{
		if ( box.has_extent() )
		{
			return vxo::extent_area( box.u.alloc.pointer );
		}
		
		return 0;
	}
	
}

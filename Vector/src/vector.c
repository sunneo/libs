#include "vector.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
__inline static void VECTORCall vector_empty_rewind ( Vector* a );
__inline static int  VECTORCall vector_idx_out_of_boundary ( const Vector* a, int idx );
__inline static void VECTORCall vector_resize_handler ( Vector* a );
__inline static int VECTORCall vector_objSize ( const Vector* a );
__inline static void* VECTORCall vector_pos_at ( const Vector* a, int idx );
__inline static void* VECTORCall vector_real_pos ( const Vector* a, int idx );

__inline static void* VECTORCall
vector_real_pos ( const Vector* a, int idx )
{
   return ( char* ) a->a + ( idx * vector_objSize ( a ) );
}

__inline static void VECTORCall
vector_write_pointer_at_realpos ( Vector* a, int idx, const void* data )
{
   if ( a->elesize > 0 )
   {
      memcpy ( ( ( char* ) a->a + idx * a->elesize ), data, a->elesize );
      /*((void**)(a->a))[ idx ] = memcpy(malloc(a->elesize),data,a->elesize);*/
   }
   else
   {
      ( ( void** ) ( a->a ) ) [ idx ] = ( void* ) data;
   }
}

__inline static void VECTORCall
vector_write_pointer_at ( Vector* a, int idx, const void* data )
{
   vector_write_pointer_at_realpos ( a, a->front + idx, data );
}

__inline static void VECTORCall
vector_delete_at_realpos ( Vector* a, int idx )
{
   if ( a->elesize > 0 )
   {
      a->pop_function ( ( ( char* ) a->a + idx * a->elesize ) );
      /*((void**)(a->a))[ idx ] = memcpy(malloc(a->elesize),data,a->elesize);*/
   }
   else
   {
      a->pop_function ( ( ( void** ) a->a ) [ idx ] );
   }

}

__inline static void VECTORCall
vector_delete_at ( Vector* a, int idx )
{
   vector_delete_at_realpos ( a, a->front + idx );
}


static void
nofunc ( void* param )
{
   return;
}

Vector* VECTORCall
vector_create ( int elesize )
{
   Vector* a = ( Vector* ) malloc ( sizeof ( Vector ) );
   a->a = 0;
   a->elesize = elesize;
   a->pop_function = nofunc;
   a->front = a->back = 0;
   a->capsize = 0;
   return a;
}

void VECTORCall
vector_setPopFunction ( Vector* a, void ( *popFunction ) ( void* ) )
{
   if ( !a ) return;
   a->pop_function = popFunction ? popFunction : nofunc;
}

int VECTORCall
vector_empty ( const Vector* a )
{
   return a->front == a->back;
}

int VECTORCall
vector_size ( const Vector* a )
{
   return a->back - a->front;
}

void*  VECTORCall
vector_front ( const Vector* a )
{
   return vector_at ( a, 0 );
}

void* VECTORCall
vector_back ( const Vector* a )
{
   return vector_at ( a, vector_size ( a ) - 1 );
}

void VECTORCall
vector_push_back ( Vector* a, const void* data )
{
   vector_resize_handler ( a );
   vector_write_pointer_at_realpos ( a, a->back, data );
   ++a->back;
}

void VECTORCall
vector_pop_back ( Vector* a )
{
   if ( vector_empty ( a ) ) return;
   --a->back;
   vector_delete_at_realpos ( a, a->back );
   vector_empty_rewind ( a );
}

__inline static void VECTORCall
vector_resize_handler ( Vector* a )
{
   if ( a->back + 1 >= a->capsize )
   {
      a->capsize = a->capsize * 2 + 1;
      a->a = realloc ( a->a, a->capsize * vector_objSize ( a ) );
   }
}

void VECTORCall
vector_push_front ( Vector* a, const void* data )
{
   if ( a->front != 0 )
   {
      --a->front;
      vector_write_pointer_at_realpos ( a, a->front, data );
   }
   else
   {
      vector_resize_handler ( a );
      memmove ( vector_real_pos ( a, 1 ), vector_real_pos ( a, 0 ), a->back * vector_objSize ( a ) );
      ++a->back;
      vector_write_pointer_at_realpos ( a, 0, data );
   }
}

__inline static int VECTORCall
vector_idx_out_of_boundary ( const Vector* a, int idx )
{
   return idx < 0 || idx >= a->back - a->front;
}

__inline static void VECTORCall
vector_empty_rewind ( Vector* a )
{
   if ( vector_empty ( a ) )
   {
      a->front = a->back = 0;
   }
}

void VECTORCall
vector_pop_front ( Vector* a )
{
   if ( vector_empty ( a ) ) return;
   vector_delete_at ( a, 0 );
   ++a->front;
   vector_empty_rewind ( a );
}

__inline static int VECTORCall
vector_objSize ( const Vector* a )
{
   if ( a->elesize > 0 )
      return a->elesize;
   else
      return sizeof ( void* );
}


__inline static void* VECTORCall
vector_pos_at ( const Vector* a, int idx )
{
   if ( a->elesize > 0 )
      return ( ( char* ) a->a ) +  ( a->front + idx ) * vector_objSize ( a );
   else
      return ( ( void** ) ( a->a ) ) [ a->front + idx ];
}



/* remove the elements [first,last] (indices from the front), destructors already called */
static void VECTORCall
vector_close_gap ( Vector* a, int first, int last )
{
   int tail = vector_size ( a ) - last - 1;
   memmove ( vector_real_pos ( a, a->front + first ), vector_real_pos ( a, a->front + last + 1 ), tail * vector_objSize ( a ) );
   a->back -= last - first + 1;
   vector_empty_rewind ( a );
}

void VECTORCall
vector_erase ( Vector* a, int idx )
{
   if ( vector_idx_out_of_boundary ( a, idx ) ) return;
   if ( idx == 0 )
   {
      vector_pop_front ( a );
   }
   else
   {
      vector_delete_at ( a, idx );
      vector_close_gap ( a, idx, idx );
   }
}

void VECTORCall
vector_erase_range ( Vector* a, int idxBegin, int idxEnd )
{
   int i;
   if ( vector_empty ( a ) ) return;
   if ( idxBegin > idxEnd )
   {
      i = idxBegin;
      idxBegin = idxEnd;
      idxEnd = i;
   }
   if ( idxBegin < 0 ) idxBegin = 0;
   if ( idxEnd >= vector_size ( a ) ) idxEnd = vector_size ( a ) - 1;
   if ( idxBegin > idxEnd ) return;
   for ( i = idxBegin; i <= idxEnd; ++i )
   {
      vector_delete_at ( a, i );
   }
   vector_close_gap ( a, idxBegin, idxEnd );
}

void VECTORCall
vector_insert ( Vector* a, int idx, const void* data )
{
   int size = vector_size ( a );
   if ( idx <= 0 )
   {
      vector_push_front ( a, data );
   }
   else if ( idx >= size )
   {
      vector_push_back ( a, data );
   }
   else
   {
      vector_resize_handler ( a );
      memmove ( vector_real_pos ( a, a->front + idx + 1 ), vector_real_pos ( a, a->front + idx ), ( size - idx ) * vector_objSize ( a ) );
      ++a->back;
      vector_write_pointer_at ( a, idx, data );
   }
}

int VECTORCall
vector_backidx ( const Vector* a )
{
   return vector_size ( a ) - 1;
}

int VECTORCall
vector_frontidx ( const Vector* a )
{
   return 0;
}


__inline static void VECTORCall
swap_mem ( void* a, void* b, int size )
{
   char* x = ( char* ) a;
   char* y = ( char* ) b;
   while ( size-- > 0 )
   {
      char t = *x;
      *x++ = *y;
      *y++ = t;
   }
}

void VECTORCall
vector_swap ( Vector* a, int idx1, int idx2 )
{
   if ( !a || vector_idx_out_of_boundary ( a, idx1 ) || vector_idx_out_of_boundary ( a, idx2 ) ) return;
   swap_mem ( vector_real_pos ( a, a->front + idx1 ), vector_real_pos ( a, a->front + idx2 ), vector_objSize ( a ) );
}

void VECTORCall
vector_swap_s ( Vector* a, int idx1, int idx2 )
{
   if ( !a || vector_empty ( a ) ) return;
   if ( idx1 < 0 ) idx1 = 0;
   if ( idx2 < 0 ) idx2 = 0;
   if ( idx1 >= vector_size ( a ) ) idx1 = vector_size ( a ) - 1;
   if ( idx2 >= vector_size ( a ) ) idx2 = vector_size ( a ) - 1;
   vector_swap ( a, idx1, idx2 );
}


void* VECTORCall
vector_at ( const Vector* a, int idx )
{
   void* ret;
   if ( vector_idx_out_of_boundary ( a, idx ) ) return 0;
   /*return ((void**)a->a)[ a->front + idx ];*/
   return  vector_pos_at ( a, idx );
}

void VECTORCall
vector_clear ( Vector* a )
{
   int i;
   if ( a->capsize != 0 )
   {
      vector_foreach ( a, a->pop_function );
      a->front = a->back = 0;
      a->capsize = 0;
      free ( a->a );
      a->a = 0;
   }
}

void VECTORCall
vector_foreach ( Vector* a, void ( *func ) ( void* ele ) )
{
   int i;
   int size = vector_size ( a );
   for ( i = 0; i < size; ++i )
      func ( vector_at ( a, i ) );
}

void VECTORCall
vector_delete ( Vector* a )
{
   vector_clear ( a );
   free ( a );
}

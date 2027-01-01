#include "cstring.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

__inline static unsigned  cstring_length ( const char* str );
__inline static unsigned  find_approxiate_length ( unsigned begin,unsigned len );
__inline static void   copy_string ( char* dst,const char* src );
__inline static void   copy_mem ( void* dst,const void* src,unsigned size );
__inline static void   string_realloc ( String* str,unsigned newlen );

__inline static void
copy_mem ( void* dst,const void* src,unsigned size ) {
   memcpy ( dst,src,size );
}


String* StringCall string_append_format ( String* dst,const char* fmt,... ) {
   char* tmpbuf;
   int len;
   va_list parg;
   va_start ( parg,fmt );
   len = vsnprintf ( NULL,0,fmt,parg );
   va_end ( parg );
   if ( len < 0 ) return dst;
   tmpbuf = ( char* ) malloc ( len + 1 );
   if ( tmpbuf == 0 ) {
      perror ( "nomem" );
      exit ( 1 );
   }
   va_start ( parg,fmt );
   vsnprintf ( tmpbuf,len + 1,fmt,parg );
   va_end ( parg );
   string_append_cstr ( dst,tmpbuf );
   free ( tmpbuf );
   return dst;
}


__inline static unsigned
cstring_length ( const char* str ) {
   const char* end = str;
   while ( *end ) ++end;
   return ( unsigned ) ( end - str );
}

__inline static unsigned
find_approxiate_length ( unsigned begin,unsigned len ) {
   if ( !begin ) begin = 1;
   while ( begin < len ) begin<<=1;
   return begin;
}

__inline static void
copy_string ( char* dst,const char* src ) {
   while ( *dst++ = *src++ );
}


String* StringCall
string_create ( const char* str ) {
   String* s = ( String* ) malloc ( sizeof ( String ) );
   s->capacity = 0;
   s->a = 0;
   string_realloc ( s,cstring_length ( str ) );
   copy_mem ( s->a,str,s->length );
   return s;
}

unsigned StringCall
string_length ( const String* str ) {
   return str->length;
}

int StringCall
string_empty ( const String* str ) {
   return str->length == 0;
}

char* StringCall
string_buffer ( String* str ) {
   if ( !str->a ) string_realloc ( str,0 );
   return str->a;
}

char* StringCall
string_begin ( const String* str ) {
   return str->a;
}

char* StringCall
string_end ( const String* str ) {
   return str->a + str->length;
}

String* StringCall
string_copy ( String* dst,const String* src ) {
   string_realloc ( dst,src->length );
   copy_string ( dst->a,src->a );
   return dst;
}

String* StringCall
string_copy_cstr ( String* dst,const char* src ) {
   string_realloc ( dst,cstring_length ( src ) );
   copy_string ( dst->a,src );
   return dst;
}

void  StringCall
string_clear ( String* str ) {
   str->length = 0;
   str->capacity = 0;
   free ( str->a );
   str->a = 0;
}

String* StringCall
string_append_cstr ( String* dst,const char* src ) {
   unsigned len = cstring_length ( src );
   unsigned end_off = dst->length;
   string_realloc ( dst,dst->length + len );
   copy_mem ( dst->a + end_off,src,len );
   return dst;
}

__inline static void
string_realloc ( String* str,unsigned newlen ) {
   unsigned oldcap = str->capacity;
   str->length = newlen;
   str->capacity = find_approxiate_length ( oldcap,str->length + 1 ); /* room for the terminator */
   str->a = ( char* ) realloc ( str->a,str->capacity );
   str->a[ newlen ] = 0;
}

String* StringCall
string_append ( String* dst,const String* src ) {
   unsigned end_off = dst->length;
   unsigned len = src->length; /* src may be dst itself, whose length changes below */
   string_realloc ( dst,dst->length  + len );
   copy_mem ( dst->a + end_off,src->a,len );
   return dst;
}

String* StringCall
string_append_char ( String* dst,char c ) {
   string_realloc ( dst,dst->length +1 );
   * ( string_end ( dst )-1 ) = c;
   return dst;
}

void StringCall
string_delete ( String* str ) {
   string_clear ( str );
   free ( str );
}

char*   StringCall
string_findfirst ( const String* str,int idx_token,const char* token ) {
    if (idx_token < 0 || (unsigned)idx_token >= string_length(str)) return NULL;
    return strstr (str->a + idx_token, token);
}

int     StringCall string_indexof_char(const String* str, int idx_token, char c){
    char token[2] = { c, 0 };
    return string_indexof_string(str, idx_token, token);
}
int     StringCall string_indexof_string(const String* str, int idx_token, const char* token){
    char* s = string_findfirst(str, idx_token, token);
    if (s == NULL) return -1;
    return (int)(s - str->a);
}
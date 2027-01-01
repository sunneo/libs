#include "check.h"
#include "cstring.h"
int main(){
  String* s=string_create("abcd"); String* t; char big[9001]; int i;
  CHECK(!strcmp(string_buffer(s),"abcd")); CHECK(string_length(s)==4);
  string_append_cstr(s,"efgh"); CHECK(!strcmp(string_buffer(s),"abcdefgh"));
  CHECK(string_indexof_char(s,0,'e')==4); CHECK(string_indexof_string(s,0,"cd")==2); CHECK(string_indexof_char(s,0,'z')==-1);
  string_append_format(s,"-%d-%s",12,"x"); CHECK(!strcmp(string_buffer(s),"abcdefgh-12-x"));
  memset(big,'q',9000); big[9000]=0; string_append_format(s,"%s",big); CHECK(string_length(s)==13+9000);
  t=string_create(""); string_copy(t,s); CHECK(string_length(t)==string_length(s)); CHECK(!strcmp(string_buffer(t),string_buffer(s)));
  string_copy_cstr(t,"12345678"); CHECK(!strcmp(string_buffer(t),"12345678"));
  string_clear(t); CHECK(!strcmp(string_buffer(t),"")); for(i=0;i<40;++i) string_append_char(t,'a'); CHECK(strlen(string_buffer(t))==40);
  string_append(t,t); CHECK(string_length(t)==80);
  string_delete(s); string_delete(t);
  DONE();
}

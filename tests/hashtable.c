#include "check.h"
#include "hashtable.h"
static unsigned int same(const void* k){ return 9; }
int main(){
  int i,round; struct Hashtable* t=hashtbl_new(0,0);
  for(round=0;round<3;++round){
    for(i=1;i<=100;++i) hashtbl_put(t,(void*)(long)i,(void*)(long)(i*2));
    hashtbl_put(t,(void*)1L,(void*)999L);
    CHECK(hashtbl_size(t)==100); CHECK(hashtbl_get(t,(void*)1L)==(void*)2L);
    if(round==0){ hashtbl_clear(t); CHECK(hashtbl_size(t)==0); CHECK(hashtbl_get(t,(void*)5L)==0); }
    else { for(i=1;i<=100;++i) CHECK(hashtbl_remove(t,(void*)(long)i)==(void*)(long)(i*2)); CHECK(hashtbl_size(t)==0); }
  }
  hashtbl_delete(t);
  t=hashtbl_new(same,0); for(i=1;i<=80;++i) hashtbl_put(t,(void*)(long)i,(void*)(long)i); hashtbl_put(t,(void*)70L,(void*)1L); CHECK(hashtbl_size(t)==80);
  for(i=1;i<=80;++i){ CHECK(hashtbl_get(t,(void*)(long)i)==(void*)(long)i); } for(i=1;i<=80;i+=3) CHECK(hashtbl_remove(t,(void*)(long)i)==(void*)(long)i); CHECK(hashtbl_get(t,(void*)80L)==(void*)80L); hashtbl_delete(t);
  DONE();
}

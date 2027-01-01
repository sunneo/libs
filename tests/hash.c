#include "check.h"
#include "hashtbl.h"
static unsigned int h(const void* k){ return (unsigned int)(size_t)k; }
static int eq(const void* a,const void* b){ return a==b; }
int main(){
  HashTable* t=hashtbl_create(128,h,eq); int i,n=0; long sum=0;
  { HashIter it=hashtbl_getiter(t); CHECK(!hashtbl_iter_hasNext(it)); hashtbl_iter_delete(it); }
  for(i=1;i<=300;++i) hashtbl_put(t,(void*)(long)(i%40+1),(void*)(long)i);
  CHECK(hashtbl_count(t)==300);
  { HashIter it=hashtbl_getiter(t); while(hashtbl_iter_hasNext(it)){ sum+=(long)hashtbl_iter_next(it); ++n; } hashtbl_iter_delete(it); }
  CHECK(n==300); CHECK(sum==300L*301/2);
  CHECK(hashtbl_exist_key(t,(void*)7L)); CHECK(!hashtbl_exist_key(t,(void*)77L));
  CHECK(hashtbl_remove(t,(void*)7L)); CHECK(hashtbl_count(t)==299);
  hashtbl_clear(t); CHECK(hashtbl_count(t)==0); hashtbl_put(t,(void*)1L,(void*)2L); CHECK(hashtbl_get(t,(void*)1L)==(void*)2L);
  hashtbl_delete(t);
  DONE();
}

#include "check.h"
#include "hashmap.h"
static int shash(const void* p){ const char* s=p; int h=0; while(*s) h+=*s++; return h; }
static int neg(const void* p){ return -(int)(long)p; }
static int same(const void* k){ return 5; }
static int seq(const void* a,const void* b){ return !strcmp(a,b); }
int main(){
  struct HashMap* m=hashmap_new(shash,seq); int i,round;
  const char* k[]={"ab","ba","cd","dc","ef","fe","a","b","c","d"};
  for(round=0;round<3;++round){
    for(i=0;i<10;++i) hashmap_put(m,k[i],(void*)(long)(i+1));
    CHECK(hashmap_size(m)==10); CHECK(hashmap_contains_key(m,"ab")); CHECK(!hashmap_contains_key(m,"zz"));
    for(i=0;i<10;++i){ CHECK(hashmap_get(m,k[i])==(void*)(long)(i+1)); CHECK(hashmap_remove(m,k[i])==(void*)(long)(i+1)); CHECK(hashmap_get(m,k[i])==0); }
    CHECK(hashmap_size(m)==0);
  }
  for(i=0;i<10;++i) hashmap_put(m,k[i],(void*)1); hashmap_clear(m); CHECK(hashmap_size(m)==0); hashmap_put(m,"ab",(void*)7); CHECK(hashmap_get(m,"ab")==(void*)7);
  hashmap_delete(m);
  m=hashmap_new(neg,0); for(i=1;i<3000;++i) hashmap_put(m,(void*)(long)i,(void*)(long)i); for(i=1;i<3000;++i) CHECK(hashmap_get(m,(void*)(long)i)==(void*)(long)i);
  for(i=1;i<3000;i+=2) CHECK(hashmap_remove(m,(void*)(long)i)==(void*)(long)i); for(i=2;i<3000;i+=2) CHECK(hashmap_get(m,(void*)(long)i)==(void*)(long)i); hashmap_delete(m);
  m=hashmap_new(same,0); for(i=1;i<6;++i) hashmap_put(m,(void*)(long)i,(void*)(long)i); hashmap_remove(m,(void*)1L); hashmap_remove(m,(void*)3L); CHECK(hashmap_get(m,(void*)5L)==(void*)5L); CHECK(hashmap_size(m)==3); hashmap_delete(m);
  DONE();
}

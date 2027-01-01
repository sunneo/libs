#include "check.h"
#include "bst.h"
static int icmp(const void* a,const void* b){ return (*(const int*)a>*(const int*)b)-(*(const int*)a<*(const int*)b); }
static int pcmp(const void* a,const void* b){ return (a>b)-(a<b); }
#ifdef VENDORED
static void add(void* d){}
#define WALK(fn) fn(t,add)
#else
static int last,ordered,seen; static void add(void* d,void* c){ if(*(int*)d<last) ordered=0; last=*(int*)d; ++seen; }
#define WALK(fn) fn(t,add,0)
#endif
int main(){
  int in[2000]={0},n=0,i,x,step;
  BST* t=bst_create(sizeof(int),sizeof(int),icmp); srand(3);
  for(step=0;step<6000 && fails<3;++step){
    x=rand()%500;
    if(rand()%3){ bst_insert(t,&x,&x); if(!in[x]){in[x]=1;++n;} }
    else { bst_erase(t,&x); if(in[x]){in[x]=0;--n;} }
    CHECK((int)bst_size(t)==n);
    { int* p=bst_search(t,&x); CHECK(in[x]? (p&&*p==x) : !p); }
    if(step%500==499 && n){
      int lo=0,hi=499; while(!in[lo])++lo; while(!in[hi])--hi;
      CHECK(*(int*)bst_min(t)==lo); CHECK(*(int*)bst_max(t)==hi);
      for(i=0;i<500;++i){ int* p=bst_search(t,&i); CHECK(!!p==in[i]); if(fails>3)break; }
#ifndef VENDORED
      last=-1;ordered=1;seen=0; WALK(bst_inorder); CHECK(ordered&&seen==n);
      seen=0; WALK(bst_preorder); CHECK(seen==n); seen=0; WALK(bst_postorder); CHECK(seen==n); seen=0; WALK(bst_bfs_foreach); CHECK(seen==n);
#endif
    }
  }
  bst_clear(t); CHECK(bst_size(t)==0); x=1; bst_insert(t,&x,&x); CHECK(bst_size(t)==1); bst_delete(t);
  /* pointers stored as they are must not be freed by the tree */
  t=bst_create(0,0,pcmp); { static const char* s[]={"b","a","c"}; for(i=0;i<3;++i) bst_insert(t,s[i],s[i]); bst_erase(t,s[1]); bst_erase(t,s[0]); bst_erase(t,s[2]); CHECK(bst_size(t)==0); } bst_delete(t);
  t=bst_create(0,0,0); for(i=1;i<=9;++i) bst_insert(t,(void*)(long)i,(void*)(long)i); CHECK(bst_min(t)==(void*)1L); CHECK(bst_max(t)==(void*)9L); bst_delete(t);
  DONE();
}

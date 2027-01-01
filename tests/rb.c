#include "check.h"
#include "rbtree.h"
static int icmp(const void* a,const void* b){ return (*(const int*)a>*(const int*)b)-(*(const int*)a<*(const int*)b); }
static int pcmp(const void* a,const void* b){ return (a>b)-(a<b); }
static int last,ordered,seen; static void add(void* d){ if(*(int*)d<last) ordered=0; last=*(int*)d; ++seen; }
/* black height, or -1 when a rule is broken */
static int height(RBNode* n,int color){
  int l,r; if(!n) return 1;
  if(color && (n->childNode.color[0]||n->childNode.color[1])) return -1;
  l=height(n->childNode.child[0],n->childNode.color[0]); r=height(n->childNode.child[1],n->childNode.color[1]);
  if(l<0||r<0||l!=r) return -1;
  if((n->childNode.child[0]&&n->childNode.child[0]->parent!=n)||(n->childNode.child[1]&&n->childNode.child[1]->parent!=n)) return -1;
  return l+!color;
}
int main(){
  int in[2000]={0},n=0,i,x,step;
  RBTree* t=rbtree_create(sizeof(int),sizeof(int),icmp); srand(11);
  for(step=0;step<40000 && fails<3;++step){
    int op=rand()%7; x=rand()%(step<20000?900:60);
    if(op<3){ rbtree_insert(t,&x,&x); if(!in[x]){in[x]=1;++n;} }
    else if(op<5){ rbtree_erase(t,&x); if(in[x]){in[x]=0;--n;} }
    else if(op==5 && n){ int* p=rbtree_min(t); x=*p; rbtree_erase_min(t); in[x]=0; --n; }
    else if(n){ rbtree_erase_root(t); --n; for(i=0;i<900;++i) if(in[i] && !rbtree_search(t,&i)){ in[i]=0; break; } }
    CHECK((int)rbtree_size(t)==n);
    CHECK(height(t->root,0)>0);
    if(step%1000==999){ for(i=0;i<900;++i){ int* p=rbtree_search(t,&i); CHECK(in[i]?(p&&*p==i):!p); if(fails>3)break; }
      last=-1;ordered=1;seen=0; rbtree_inorder(t,add); CHECK(ordered&&seen==n);
      seen=0; rbtree_preorder(t,add); CHECK(seen==n); seen=0; rbtree_postorder(t,add); CHECK(seen==n); seen=0; rbtree_bfs_foreach(t,add); CHECK(seen==n); }
  }
  rbtree_clear(t); CHECK(rbtree_empty(t)); x=1; rbtree_insert(t,&x,&x); CHECK(rbtree_size(t)==1); rbtree_delete(t);
  t=rbtree_create(0,0,pcmp); for(i=1;i<=50;++i) rbtree_insert(t,(void*)(long)i,(void*)(long)i); for(i=1;i<=50;++i){ CHECK(rbtree_search(t,(void*)(long)i)==(void*)(long)i); rbtree_erase(t,(void*)(long)i); } CHECK(rbtree_size(t)==0); rbtree_delete(t);
  DONE();
}

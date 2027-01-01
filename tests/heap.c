#include "check.h"
#include "heap_api.h"
typedef struct { int k; char tag[10]; } Rec;
static int cmp(const void* a,const void* b){ int x=*(const int*)a,y=*(const int*)b; return (x>y)-(x<y); }
int main(){
  Rec a[200]; int i,n=0,prev=1<<30; srand(5);
  for(i=0;i<200;++i){ Rec r; r.k=rand()%1000; sprintf(r.tag,"t%d",r.k); heap_push(a,n++,sizeof(Rec),&r,cmp); }
  while(n){ Rec top=a[0]; char want[10]; sprintf(want,"t%d",top.k); CHECK(top.k<=prev); CHECK(!strcmp(top.tag,want)); prev=top.k; --n; heap_pop(a,n,sizeof(Rec),cmp); if(fails>3)break; }
  DONE();
}

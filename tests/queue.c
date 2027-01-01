#include "check.h"
#include "queue.h"
typedef struct { char c[12]; } Rec;
int main(){
  Queue* q=queue_create(sizeof(Rec)); Rec r; int i,round;
  for(round=0;round<3;++round){
    for(i=0;i<9;++i){ memset(&r,0,sizeof r); sprintf(r.c,"item%d-%d",round,i); queue_push(q,&r); }
    for(i=0;i<9;++i){ char want[12]; sprintf(want,"item%d-%d",round,i); CHECK(!strcmp(((Rec*)queue_front(q))->c,want)); queue_pop(q); }
    CHECK(queue_empty(q));
  }
  CHECK(queue_front(q)==0);
  queue_delete(q);
  DONE();
}

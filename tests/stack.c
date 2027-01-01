#include "check.h"
#include "stack.h"
typedef struct { char c[12]; } Rec;
int main(){
  Stack* s=stack_create(sizeof(Rec)); Rec r; int i,round;
  for(round=0;round<3;++round){
    for(i=0;i<9;++i){ memset(&r,0,sizeof r); sprintf(r.c,"item%d-%d",round,i); stack_push(s,&r); }
    for(i=8;i>=0;--i){ char want[12]; sprintf(want,"item%d-%d",round,i); CHECK(!strcmp(((Rec*)stack_top(s))->c,want)); stack_pop(s); }
    CHECK(stack_empty(s));
  }
  CHECK(stack_top(s)==0);
  stack_delete(s);
  s=stack_create(0); stack_push(s,"a"); stack_pop(s); stack_push(s,"b"); CHECK(!strcmp(stack_top(s),"b")); stack_delete(s);
  DONE();
}

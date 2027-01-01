#include "check.h"
#include "list.h"
static int seen; static void see(void* p){ seen+=*(int*)p; }
int main(){
  List* l=list_create(sizeof(int),0); int i;
  for(i=1;i<=5;++i) list_push_back(l,&i);
  list_clear(l); CHECK(list_size(l)==0);
  i=4; list_push_back(l,&i); list_pop_back(l); list_foreach(l,see); CHECK(seen==0);
  i=4; list_push_front(l,&i); list_pop_front(l); list_foreach(l,see); CHECK(seen==0);
  for(i=1;i<=5;++i) list_push_front(l,&i); list_foreach(l,see); CHECK(seen==15);
  list_delete(l);
  DONE();
}

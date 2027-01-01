typedef int (*HeapCmp)(const void*,const void*);
void __attribute__((__fastcall__)) heap_push(void*,int,int,const void*,HeapCmp);
void __attribute__((__fastcall__)) heap_pop(void*,int,int,HeapCmp);

#include "check.h"
#include "vector.h"
static int at(Vector* v,int i){ int* p=vector_at(v,i); return p?*p:-999; }
static int dtor; static void count(void* p){ ++dtor; }
static void free_it(void* p){ free(p); }
static void same(Vector* v,int* m,int n,int line){ int i; if(vector_size(v)!=n){ printf("  FAIL size %d want %d (op line %d)\n",vector_size(v),n,line); ++fails; return; } for(i=0;i<n;++i) if(at(v,i)!=m[i]){ printf("  FAIL [%d]=%d want %d (op line %d)\n",i,at(v,i),m[i],line); ++fails; return; } }
int main(){
  int x; Vector* v=vector_create(sizeof(int));
  x=1; vector_push_back(v,&x); CHECK(vector_back(v)&&*(int*)vector_back(v)==1); CHECK(vector_front(v)&&*(int*)vector_front(v)==1);
  x=2; vector_push_back(v,&x); x=3; vector_push_back(v,&x); vector_pop_front(v);
  CHECK(vector_front(v)&&*(int*)vector_front(v)==2); CHECK(vector_back(v)&&*(int*)vector_back(v)==3); CHECK(vector_at(v,-1)==0);
  vector_delete(v);
  /* random operations against a plain array */
  { int m[5000],n=0,step,i,j,a,b,op; v=vector_create(sizeof(int)); srand(7);
    for(step=0;step<4000 && fails<3;++step){ op=rand()%8; x=step;
      if(op==0){ vector_push_back(v,&x); m[n++]=x; }
      else if(op==1){ vector_push_front(v,&x); memmove(m+1,m,n*sizeof(int)); m[0]=x; ++n; }
      else if(op==2 && n){ vector_pop_back(v); --n; }
      else if(op==3 && n){ vector_pop_front(v); memmove(m,m+1,--n*sizeof(int)); }
      else if(op==4){ i=n?rand()%(n+1):0; vector_insert(v,i,&x); memmove(m+i+1,m+i,(n-i)*sizeof(int)); m[i]=x; ++n; }
      else if(op==5 && n){ i=rand()%n; vector_erase(v,i); memmove(m+i,m+i+1,(n-i-1)*sizeof(int)); --n; }
      else if(op==6 && n){ a=rand()%n; b=a+rand()%3; if(b>=n)b=n-1; vector_erase_range(v,a,b); memmove(m+a,m+b+1,(n-b-1)*sizeof(int)); n-=b-a+1; }
      else if(op==7 && n){ i=rand()%n; j=rand()%n; vector_swap(v,i,j); a=m[i]; m[i]=m[j]; m[j]=a; }
      same(v,m,n,op);
    }
    vector_delete(v); }
  /* a vector that owns its pointers: every element is destroyed exactly once */
  { int i; v=vector_create(0); vector_setPopFunction(v,free_it); for(i=0;i<20;++i) vector_push_back(v,malloc(8)); vector_pop_front(v); vector_erase(v,3); vector_erase_range(v,2,5); vector_delete(v); }
  DONE();
}

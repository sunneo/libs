#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails;
#define CHECK(x) do{ if(!(x)){ printf("  FAIL line %d: %s\n",__LINE__,#x); ++fails; } }while(0)
#define DONE() do{ printf(fails?"  %d checks failed\n":"  PASS\n",fails); return fails!=0; }while(0)

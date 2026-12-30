// GPL-3.0-or-later.
#include "../capacity_rules.h"
#include <cstdio>
#define CHECK(x) do {if(!(x)){std::fprintf(stderr,"Failed line %d\n",__LINE__);return 1;}}while(0)
int main(){using saved_capacity::rules::Target;
 CHECK(Target(false,1,false,10,1)==0); CHECK(Target(true,1,false,10,1)==10);
 CHECK(Target(true,2,false,12,3)==12); CHECK(Target(true,3,true,6,1)==6);
 CHECK(Target(true,0,false,20,1)==0); CHECK(Target(true,3,false,6,1)==0);
 CHECK(Target(true,1,false,10,10)==0); CHECK(Target(true,1,false,10,12)==0);
 CHECK(Target(true,1,false,0,1)==0); CHECK(Target(true,1,false,256,1)==0);
 std::puts("PASS: mod off, service classification, 10/6/12 migration, repeat-load idempotence, never shrink or alter rides.");}

// GPL-3.0-or-later.
#include "../balance.h"
#include <cstdio>
#include <limits>
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "Failed line %d: %s\n", __LINE__, #x); return 1; } } while (0)
int main() {
 using namespace sideshow_enjoyment::rules;
 for (uint32_t chance=0; chance<=100; ++chance) {
   CHECK(Participation(false,chance,20,10)==0);
   CHECK(LossPenalty(false,15)==15);
   CHECK(Willingness(false,100,chance,20,10)==100);
   CHECK(Participation(true,chance,20,10)>=3 && Participation(true,chance,20,10)<=5);
   CHECK(Willingness(true,100,chance,20,10)>=100 && Willingness(true,100,chance,20,10)<=124);
   CHECK(Participation(true,chance,0,10)==3);
   CHECK(Willingness(true,100,chance,10,10)==100);
 }
 CHECK(Participation(true,25,20,10)==5);
 CHECK(LossPenalty(true,15)==6);
 CHECK(Participation(true,25,20,10)-LossPenalty(true,15)==-1);
 CHECK(Participation(true,99,20,10)==3);
 CHECK(Willingness(true,100,25,20,10)==118);
 CHECK(Willingness(true,std::numeric_limits<uint32_t>::max(),0,20,10)==std::numeric_limits<uint32_t>::max());
 for(uint32_t level=0;level<200;++level){
   CHECK(GameAppeal(level)>=0 && GameAppeal(level)<=100);
   CHECK(GameAppeal(level+1)>=GameAppeal(level));
   CHECK(ExcitementEnjoyment(level)>=0 && ExcitementEnjoyment(level)<=4);
   CHECK(ExcitementEnjoyment(level+1)>=ExcitementEnjoyment(level));
 }
 CHECK(GameAppeal(100)==100); CHECK(ExcitementEnjoyment(100)==4);
 std::puts("PASS: mod-off parity; participation/risk bounds; mild losses; no worthless-prize risk bonus; saturation.");
}

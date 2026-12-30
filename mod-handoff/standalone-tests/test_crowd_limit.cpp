#include "../tpw-port/platform/CrowdTest.h"
#include <cassert>
#include <cstdio>
namespace crowd_test {bool on=false;bool Enabled(){return on;}}
int main(){using namespace crowd_test;
 assert(OfflineLimit()==1500);assert(ExtraGuests(1500,0)==0);on=true;assert(OfflineLimit()==10000);
 assert(ExtraGuests(1500,0)==500);assert(ExtraGuests(9000,0)==500);assert(ExtraGuests(9500,0)==500);
 assert(ExtraGuests(9800,100)==100);assert(ExtraGuests(10000,0)==0);assert(ExtraGuests(11000,0)==0);
 assert(ExtraGuests(9990,20)==0);assert(ExtraGuests(-1,-1)==500);
 std::puts("PASS: original limit with mod off, 10000 limit on, 500-person batches, pending arrivals, boundary and negative inputs.");}

#include "../counter_rules.h"
#include <cstdio>
int main(){using service_counter::Count;
 if(Count({},0)!=0||Count({0,0},0)!=0||Count({1,2,1,0},2)!=2||Count({1,2},3)!=3||Count({7,7,0},-1)!=1||Count({1,2,3,4},3)!=4)return 1;
 std::puts("PASS: empty, duplicate slot IDs, legacy fallback, negative count, and pending exit.");
}

// GPL-3.0-or-later. Behavioral checks for renewable visits and smooth lasting draw.
#include "../service_rules.h"
#include <cstdio>
using namespace parallel_service::rules;
#define CHECK(x) do{if(!(x)){std::fprintf(stderr,"Failed line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(){
 CHECK(VisitWindow(900,300,0)==600);CHECK(VisitWindow(900,300,600)==1200);
 for(unsigned r=0;r<10000;++r){int t=VisitWindow(900,300,r);CHECK(t>=600&&t<=1200);}
 int busy=2;busy=TickVisit(true,busy);CHECK(busy==1);busy=TickVisit(true,busy);CHECK(busy==0);busy=TickVisit(true,busy);CHECK(busy==0);
 CHECK(TickVisit(true,-999)==0);CHECK(TickVisit(false,0)==-1);
 CHECK(ShouldLeave(true,-1,60,false));CHECK(!ShouldLeave(false,-1,60,false));
 CHECK(CanRenewVisit(true,0,50,1,false,true));CHECK(!CanRenewVisit(true,0,49,100,false,true));
 CHECK(!CanRenewVisit(true,0,100,0,false,true));CHECK(!CanRenewVisit(true,0,100,100,true,true));CHECK(!CanRenewVisit(true,0,100,100,false,false));
 CHECK(ShouldLeave(true,900,9,false));CHECK(ShouldLeave(true,900,100,true));CHECK(!CanCancelLeaving(true,900,9,false));
 busy=VisitWindow(900,300,123);CHECK(!ShouldLeave(true,busy,75,false));CHECK(CanCancelLeaving(true,busy,75,false));
 CHECK(LegacyVisit(-100,220,true,6));CHECK(LegacyVisit(60,60,true,16));CHECK(!LegacyVisit(60,60,false,6));CHECK(!LegacyVisit(60,60,true,18));
 CHECK(!LegacyVisit(900,200,true,6));CHECK(!LegacyVisit(0,600,true,6));CHECK(!LegacyVisit(900,3600,true,6));
 for(int days:{150,730}){
  CHECK(RetainedAppeal(days,days)==1000);CHECK(RetainedAppeal(days*2,days)==800);int previous=1000;
  for(int age=0;age<days*4;++age){int r=RetainedAppeal(age,days);CHECK(r>=800&&r<=1000);CHECK(r<=previous);CHECK(previous-r<=3);previous=r;}
 }
 for(int score=1;score<=100;++score){int fresh=AppealScore(true,score,0,150,5,false,0);int old=AppealScore(true,score,10000,150,5,false,0);CHECK(old*5LL>=fresh*4LL);CHECK(old<=fresh);}
 for(int base:{0,10,25})for(int bonus:{0,1,15,100}){int fresh=ExternalAttractionPoints(base,bonus,0,false);int old=ExternalAttractionPoints(base,bonus,99999,false);CHECK(old*5LL>=fresh*4LL);CHECK(old>0);CHECK(old<=fresh);}
 std::puts("PASS: 10-20-minute windows; zero clamp and negative expiry; happy/cash renewal; unhappy/closed departure; one-time legacy migration; monotonic smooth aging; permanent 80% attraction floor.");
}

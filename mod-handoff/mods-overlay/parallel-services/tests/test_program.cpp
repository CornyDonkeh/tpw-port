// GPL-3.0-or-later. Execute emitted bytecode under a model of the RSSE instructions it uses.
#include "../program.h"
#include "../service_rules.h"
#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <stdexcept>
using namespace parallel_service;
struct Guest { int id; int due; bool exiting=false; };
struct VM {
 Program p;std::vector<int> v;int pc=0,answer=0,clock=0,cap;std::vector<Guest> guests;std::vector<int> completed;bool visible;int peak=0;int initializations=0;std::vector<int> animations;
 VM(int n,int seconds,bool walks):p(Build(n,seconds,walks?std::vector<Walk>{{1,2,2,1,6,1},{1,3,3,1,6,1},{1,4,4,1,6,1}}:std::vector<Walk>{},!walks)),v(p.variables),cap(n),visible(walks){v[2]=n;}
 int value(uint32_t x){return (x&0xff000000)==0x40000000?v.at(x&0xffffff):static_cast<int16_t>(x);}
 uint32_t read(){return p.words.at(pc++);}
 void tick(bool clearExit=true){
  if(clearExit&&v[1]){completed.push_back(v[1]);v[1]=0;}
  bool end=false;int budget=10000;
  while(!end&&--budget){int op=read()^0x80000000u;switch(op){
   case 1:break;case 2:end=true;break;
   case 17:read();read();++initializations;break;
   case 18:read();read();break;
   case 16:read();animations.push_back(read());read();break;
   case 63:read();break;
   case 8:read();read();read();read();break;
   case 3:{auto w=read();v.at(w&0xffffff)=value(read());answer=v[w&0xffffff];break;}
   case 5:{auto w=read();int a=value(read());int c=value(read());answer=a-c;v.at(w&0xffffff)=answer;break;}
   case 7:{auto w=read();answer=clock;v.at(w&0xffffff)=answer;break;}
   case 31:{auto w=read();pc=w&0xffffff;break;}
   case 32:case 33:case 34:{auto w=read();if((op==32&&answer==0)||(op==33&&answer!=0)||(op==34&&answer<0))pc=w&0xffffff;break;}
   case 37:read();break;
   case 38:{auto w=read();answer=v.at(w&0xffffff);break;}
   case 47:{auto w=read();v.at(w&0xffffff)+=value(read());answer=v[w&0xffffff];break;}
   case 58:{int id=value(read());int seconds=value(read());answer=0;if(guests.size()<static_cast<size_t>(cap)){guests.push_back({id,clock+seconds*1000,false});answer=1;}break;}
   case 59:case 78:{auto w=read();answer=0;for(size_t i=0;i<guests.size();++i)if(guests[i].due<clock&&(!visible||guests[i].exiting)){answer=guests[i].id;guests.erase(guests.begin()+i);break;}v.at(w&0xffffff)=answer;break;}
   case 76:{int id=value(read());for(int i=0;i<6;++i)read();if(guests.size()>=static_cast<size_t>(cap))throw std::runtime_error("walk pool overflow");guests.push_back({id,0,false});break;}
   case 77:{int id=value(read());bool found=false;for(auto& g:guests)if(g.id==id){if(g.exiting)throw std::runtime_error("double release");g.exiting=true;g.due=clock+100;found=true;}if(!found)throw std::runtime_error("unknown release");break;}
   default:throw std::runtime_error("unexpected opcode");
  }}
  if(budget==0)throw std::runtime_error("script failed to yield");
  std::set<int> unique;for(auto& g:guests)if(!unique.insert(g.id).second)throw std::runtime_error("duplicate guest");peak=std::max(peak,static_cast<int>(guests.size()));
 }
};
#define CHECK(x) do{if(!(x)){std::fprintf(stderr,"Failed line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(){
 CHECK(rules::ExternalAttractionPoints(20,10,150,false)==45);
 CHECK(rules::ExternalAttractionPoints(20,10,225,false)==41);
 CHECK(rules::ExternalAttractionPoints(20,10,300,false)==36);
 CHECK(rules::ExternalAttractionPoints(25,15,730,true)==60);
 CHECK(rules::ExternalAttractionPoints(25,15,1460,true)==48);
 CHECK(rules::AppealScore(true,40,150,150,5,false,1)==200);
 CHECK(rules::AppealScore(true,40,225,150,5,false,1)==180);
 CHECK(rules::AppealScore(true,40,300,150,5,false,1)==160);
 CHECK(rules::AppealScore(true,40,730,150,5,true,0)==200);
 CHECK(rules::AppealScore(true,40,1460,150,5,true,0)==160);
 CHECK(rules::AppealScore(false,40,151,150,5,false,1)==40);
 // Synthetic visual script: preserve startup, select distinct win/loss animations from its normal branch.
 auto visual=FindVisuals({0x80000025,0x10000000,0x80000011,0,0,0x80000012,5,0,0x80000026,V(11),0x80000020,0x20000012,0x80000013,5,1,0,0x80000002,0x80000000,0x80000013,5,0,0});
 CHECK(visual.startup.size()==6);CHECK(visual.win==1);CHECK(visual.lose==0);
 VM handshake(12,6,false);handshake.p=Build(12,6,{},true,visual);handshake.v[0]=1;handshake.tick();CHECK(handshake.animations.empty());
 handshake.v[11]=1;handshake.tick();CHECK(handshake.animations.size()==1&&handshake.animations[0]==1);
 handshake.tick();CHECK(handshake.animations.size()==1);

 CHECK(!rules::PoolMatches(20,6,0));CHECK(rules::PoolMatches(20,20,0));CHECK(rules::PoolMatches(12,0,12));CHECK(!rules::PoolMatches(20,20,20));

 CHECK(rules::RestaurantToiletRelief(true,1,3)==80);
 CHECK(rules::RestaurantToiletRelief(false,1,3)==0);
 CHECK(rules::RestaurantToiletRelief(true,1,2)==0);
 CHECK(rules::RestaurantToiletRelief(true,2,3)==0);

 for(int id:{2307,1303,1304,3300,4301,4304})CHECK(!rules::RapidEntry(2,false,id));
 for(int id:{2300,2303,2306,4300,3303,3301})CHECK(rules::RapidEntry(2,false,id));
 CHECK(rules::RapidEntry(1,false,2200));CHECK(rules::RapidEntry(3,true,2406));CHECK(!rules::RapidEntry(0,false,2100));
 for(int id:{1419,2406,3403,4406,1208,2207,3204,4203})CHECK(rules::StarterService(id));
 CHECK(!rules::StarterService(2404));CHECK(!rules::StarterService(2200));

 for(auto config:std::vector<std::array<int,3>>{{10,1,0},{6,4,0},{20,4,0},{12,6,1},{12,6,0}}){
  VM a(config[0],config[1],config[2]);
  for(int id=1;id<=config[0];++id){a.v[0]=id;a.tick();CHECK(a.v[0]==0);CHECK(a.initializations==(config[2]?0:1));a.clock+=20;}
  CHECK(a.peak==config[0]);CHECK(a.completed.empty());CHECK(a.guests.size()==static_cast<size_t>(config[0]));
  a.v[0]=99;a.tick();CHECK(a.v[0]==99);a.v[0]=0;
  // Snapshot every serialized field used by the program: executing a restored VM must give identical results.
  VM restored=a;restored.clock=10000;restored.v[6]=1;
  a.clock=10000;a.v[6]=1;
  for(int i=0;i<200;++i){a.tick();restored.tick();a.clock+=100;restored.clock+=100;}
  CHECK(a.completed==restored.completed);CHECK(a.completed.size()==static_cast<size_t>(config[0]));CHECK(a.v[5]==0);CHECK(a.guests.empty());
  std::set<int> once(a.completed.begin(),a.completed.end());CHECK(once.size()==a.completed.size());
 }
 VM blocked(6,1,false);blocked.v[0]=1;blocked.tick();blocked.clock=2000;blocked.tick(false);CHECK(blocked.v[1]==1);
 blocked.v[0]=2;blocked.tick(false);blocked.clock=4000;blocked.tick(false);CHECK(blocked.v[1]==1);CHECK(blocked.guests.size()==1);
 for(int i=0;i<10;++i){blocked.tick();blocked.clock+=100;}CHECK(blocked.completed.size()==2);
 std::puts("PASS: 10 simultaneous shop users, 6 regular / 20 super toilet users, 12 visible/hidden sideshow users before first exit; capacity limit; save-state continuation; one completion per guest; closing drains; blocked exit preserves pending guest.");
}

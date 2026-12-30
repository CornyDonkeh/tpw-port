// Original parallel-service program generator. GPL-3.0-or-later.
#pragma once
#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>
namespace parallel_service {
constexpr int Signature=31403;
constexpr uint32_t V(int x) { return 0x40000000u+static_cast<uint32_t>(x); }
using Walk=std::array<uint32_t,6>;
struct Visuals { std::vector<uint32_t> startup; int win=-1,lose=-1,idle=-1; };
struct Program { std::vector<uint32_t> words; int variables=16; };
struct Builder {
 Program p; std::map<std::string,uint32_t> labels; std::vector<std::pair<size_t,std::string>> fix;
 void mark(const std::string& s) { labels[s]=static_cast<uint32_t>(p.words.size()); }
 void op(int n,std::initializer_list<uint32_t> args={}) { p.words.push_back(0x80000000u+n); p.words.insert(p.words.end(),args); }
 void jump(int n,const std::string& s) { op(n,{0});fix.push_back({p.words.size()-1,s}); }
 Program finish() { for(auto& f:fix)p.words[f.first]=0x20000000u+labels.at(f.second);return p; }
};
inline Program Build(int capacity,int seconds,const std::vector<Walk>& walks,bool initialize=false,const Visuals& visuals={}) {
 Builder b;bool visible=!walks.empty();b.p.variables=visible?16+2*capacity:16;
 b.op(3,{V(12),Signature});b.op(37,{0x10000000u});
 b.p.words.insert(b.p.words.end(),visuals.startup.begin(),visuals.startup.end());
 if(visuals.idle>=0)b.op(18,{2,static_cast<uint32_t>(visuals.idle)});
 if(initialize&&visuals.startup.empty())b.op(17,{0,0}); // Original building creation animation, also repairs old invisible models.
 b.mark("loop");b.op(1);
 // The normal engine consumes OUT (var 1). Never overwrite a blocked exit.
 b.op(38,{V(1)});b.jump(33,"after_output");
 b.op(visible?78:59,{V(1)});b.jump(32,"after_output");b.op(47,{V(5),0xffff});b.mark("after_output");
 if(visuals.win>=0||visuals.lose>=0) {
  b.op(38,{V(13)});b.jump(32,"after_animation");
  b.op(3,{V(13),0});
  b.op(38,{V(11)});b.jump(32,"lost_animation");
  if(visuals.win>=0)b.op(16,{5,static_cast<uint32_t>(visuals.win),0});
  b.jump(31,"after_animation");b.mark("lost_animation");
  if(visuals.lose>=0)b.op(16,{5,static_cast<uint32_t>(visuals.lose),0});
  b.mark("after_animation");
 }
 if(visuals.idle>=0){b.op(38,{V(5)});b.jump(33,"after_idle");b.op(18,{2,static_cast<uint32_t>(visuals.idle)});b.mark("after_idle");}
 if(visible)for(int i=0;i<capacity;++i){
  std::string next="tick"+std::to_string(i);b.op(38,{V(16+2*i)});b.jump(32,next);
  b.op(7,{V(14)});b.op(5,{V(15),V(14),V(17+2*i)});b.jump(34,next);
  b.op(77,{V(16+2*i)});b.op(3,{V(16+2*i),0});b.mark(next);
 }
 // A closing/broken object drains its current users but starts no new work.
 b.op(38,{V(6)});b.jump(33,"end");b.op(38,{V(7)});b.jump(33,"end");
 b.op(5,{V(14),V(2),V(5)});b.jump(32,"end");b.jump(34,"end");
 b.op(38,{V(0)});b.jump(32,"end");
 if(visible){
  for(int i=0;i<capacity;++i){
   std::string next="admit"+std::to_string(i);b.op(38,{V(16+2*i)});b.jump(33,next);
   auto w=walks[static_cast<size_t>(i)%walks.size()];
   b.op(76,{V(0),w[0],w[1],w[2],w[3],w[4],w[5]});
   b.op(3,{V(16+2*i),V(0)});b.op(7,{V(17+2*i)});b.op(47,{V(17+2*i),static_cast<uint32_t>(seconds*1000)});
   b.op(3,{V(0),0});b.op(47,{V(5),1});if(visuals.win>=0||visuals.lose>=0)b.op(3,{V(13),1});b.jump(31,"end");b.mark(next);
  }
 }else{
  b.op(58,{V(0),static_cast<uint32_t>(seconds)});b.jump(32,"end");b.op(3,{V(0),0});b.op(47,{V(5),1});if(visuals.win>=0||visuals.lose>=0)b.op(3,{V(13),1});
 }
 b.mark("end");b.op(2);b.jump(31,"loop");return b.finish();
}
inline std::vector<Walk> FindWalks(const uint32_t* code,int count) {
 std::vector<Walk> out;
 for(int i=0;i+7<count;++i)if(code[i]==0x8000004cu&&(code[i+1]&0xff000000u)==0x40000000u){
  Walk w{};bool valid=true;for(int j=0;j<6;++j){w[j]=code[i+2+j];if(w[j]>65535)valid=false;}
  // Head-mounted actors share one mesh head and cannot overlap safely. Plain sprite walks can.
  if(valid&&(w[4]==3||w[4]==5||w[4]==6))out.push_back(w);
 }
 return out;
}
}

namespace parallel_service {
inline Visuals FindVisuals(const std::vector<uint32_t>& words) {
 Visuals v;std::map<size_t,size_t> next;
 for(size_t i=0;i<words.size();++i)if(words[i]>=0x80000000u&&words[i]<0x80000100u) {
  size_t j=i+1;while(j<words.size()&&!(words[j]>=0x80000000u&&words[j]<0x80000100u))++j;next[i]=j;
 }
 for(size_t i=0;next.count(i);i=next[i]) {
  int op=words[i]-0x80000000u;size_t end=next[i];
  if(op==37||op==3)continue;
  if(op!=17&&op!=18&&op!=8&&op!=63)break;
  v.startup.insert(v.startup.end(),words.begin()+i,words.begin()+end);
 }
 for(auto [i,j]:next)if(words[i]==0x80000011u&&j==i+3&&words[i+1]==2&&words[i+2]<32){v.idle=words[i+2];break;}
 for(auto [i,j]:next)if(words[i]==0x80000026u&&j==i+2&&words[i+1]==V(11)&&next.count(j)&&(words[j]==0x80000020u||words[j]==0x80000021u)) {
  for(int won=0;won<=1;++won){
   bool jump=words[j]==0x80000020u?!won:won;size_t pc=jump?(words[j+1]&0xffffffu):next[j];
   for(int steps=0;steps<24&&next.count(pc);++steps){
    int op=words[pc]-0x80000000u;
    if((op==17||op==18||op==19)&&next[pc]>=pc+3&&words[pc+1]==5&&words[pc+2]<32){(won?v.win:v.lose)=words[pc+2];break;}
    if(op==31){pc=words[pc+1]&0xffffffu;continue;}
    if(op==32||op==33||op==34||op==35)break;
    pc=next[pc];
   }
  }
  break;
 }
 return v;
}
}

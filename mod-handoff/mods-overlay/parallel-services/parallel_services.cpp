// Original optional parallel service mod. GPL-3.0-or-later.
#include "mods.h"
#include "ParallelServices.h"
#include "ThingReceivers.h"
#include "RideDB.h"
#include "SpaServices.h"
#include "rsse.h"
#include "platform/arena.h"
#include "platform/samsutils.h"
#include "program.h"
#include "service_rules.h"
#include "World.h"
#include "TPEngine.h"
#include "MainBalance.h"
#include "TPConfig.h"
#include "FS_System.h"
#include <string>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <map>
namespace tpw::mods { void SwitchOn_parallel_services(Hooks& h) { h.parallelServices=true; } }
namespace parallel_service {
int TickVisit(int remaining) { return rules::TickVisit(Enabled(),remaining); }
bool ShouldLeave(int remaining,int happiness,bool closed) { return rules::ShouldLeave(Enabled(),remaining,happiness,closed); }
bool CanCancelLeaving(int remaining,int happiness,bool closed) { return rules::CanCancelLeaving(Enabled(),remaining,happiness,closed); }
static int NewVisitWindow(CWorld* world) { return rules::VisitWindow(gMainBalance.mValues[1].mInteger,gMainBalance.mValues[2].mInteger,world->GetRand()); }
void RenewVisitIfHappy(CPerson* person) {
 if(!Enabled()||!person||!gWorld)return;auto* p=reinterpret_cast<uint8_t*>(person);
 auto& remaining=*reinterpret_cast<int32_t*>(p+0x1bc);
 int happiness=static_cast<int>(*reinterpret_cast<float*>(p+0x19c));
 if(rules::CanRenewVisit(true,remaining,happiness,*reinterpret_cast<uint32_t*>(p+0x1a0),gWorld->IsParkClosed()!=0,*reinterpret_cast<uint32_t*>(p+0x204)!=0))remaining=NewVisitWindow(gWorld);
}
void RefreshVisitorWindows(CWorld* world) {
 if(!Enabled()||!world)return;int count=0;
 for(auto* e=gUsedThingHead;e;e=e->mNextUsed) {
  auto* t=static_cast<CThing*>(e->mThing);if(!t||t->mDead||t->mKind!=1)continue;
  auto* p=reinterpret_cast<uint8_t*>(t);auto& remaining=*reinterpret_cast<int32_t*>(p+0x1bc);
  uint32_t elapsed=(world->mTurn-*reinterpret_cast<uint32_t*>(p+0x1d4))>>2;
  if(rules::LegacyVisit(remaining,elapsed,*reinterpret_cast<uint32_t*>(p+0x204)!=0,*reinterpret_cast<int32_t*>(p+0x220))){remaining=NewVisitWindow(world);++count;}
 }
 SamsUtilities::UDebug("port: upgraded %d legacy visitor countdowns to 10-20 minute windows",count);
}
int ExternalAttractionPoints(int base,int bonus,int age,bool coaster) { return rules::ExternalAttractionPoints(base,bonus,age,coaster); }
int AppealScore(int score,int age,int days,int multiplier,bool coaster,int ui) { return rules::AppealScore(Enabled(),score,age,days,multiplier,coaster,ui); }
int RestaurantToiletRelief(CObject* object) {
 if(!object)return 0;const RideInfo* info=object->GetDBInfo();if(!info)return 0;
 return rules::RestaurantToiletRelief(Enabled(),info->mUIType,info->Value(kRideSlot_ShopType).mInteger);
}
bool RapidEntry(CObject* object) {
 if(!object||(!Enabled()&&!spa::IsSpa(object->GetDBInfo()->mId)))return false;
 const RideInfo* info=object->GetDBInfo();if(!info)return false;
 if(!rules::RapidEntry(info->mUIType,info->Value(kRideSlot_ProvidesRelief).mInteger!=0,info->mId))return false;
 auto* s=RSSE_GetScriptPointer(static_cast<int32_t>(object->mF20));
 return s&&s->mProgramWords>=3&&s->mCode[0]==0x80000003u&&s->mCode[1]==V(12)&&s->mCode[2]==Signature;
}
void UnlockStarterServices(CWorld* world) {
 if(!Enabled()||!world)return;
 CResearchLab* lab=world->GetResearchLab();int count=0;
 for(RideInfo* info=gRideDatabase.GetFirstRide();info;info=gRideDatabase.GetNextRide()) {
  if(info->mLoadFailed||!rules::StarterService(info->mId)||info->Value(kRideSlot_Upgrades_CostOfResearch).mInteger!=0)continue;
  auto* control=world->GetControlManager()->GetObjectControl(tag_IDX_TYPE<IDXTYPEUniqueNameObjectId,uint16_t>{info->mId},0);
  if(!control->mAvailable){control->mAvailable=1;++count;}
  if(lab)for(int i=0;i<lab->mProjectCount;++i) {
   auto& project=lab->mProjects[i];
   if(project.mObjectId==info->mId&&project.mCategory!=4&&project.mUpgradeLevel==0&&!project.IsProjectCompleted())
    project.ContributeResearch(project.mScore-project.mProgress+1.0f);
  }
 }
 SamsUtilities::UDebug("port: starter services: unlocked %d saved restaurants and super toilets",count);
}
static std::vector<uint32_t> OriginalProgram(CObject* object) {
 const char16_t* name=object->GetFileName();if(!name)return {};
 std::string filename;for(;*name;++name)filename.push_back(static_cast<char>(*name));
 std::string request=std::string(object->GetDBInfo()->mFolder)+":"+filename+".rse";
 const char* path=FindFilePath(request.c_str(),1,nullptr);if(!path)return {};
 auto* file=TPFile_Open(path,"r");if(!file)return {};
 uint8_t header[52];auto le=[](const uint8_t* p){return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);};
 if(TPFile_Read(header,1,52,file)!=52){TPFile_Close(file);return {};}
 uint32_t count=le(header+48);if(!count||count>100000){TPFile_Close(file);return {};}
 std::vector<uint8_t> bytes(count*4);bool ok=TPFile_Read(bytes.data(),1,count*4,file)==count*4;TPFile_Close(file);if(!ok)return {};
 std::vector<uint32_t> result(count);for(uint32_t i=0;i<count;++i)result[i]=le(bytes.data()+i*4);return result;
}
bool Prepare(CObject* object) {
 if(!object||(!Enabled()&&!spa::IsSpa(object->GetDBInfo()->mId)))return false;
 const RideInfo* info=object->GetDBInfo();if(!info)return false;
 int kind=info->mUIType;bool toilet=info->Value(kRideSlot_ProvidesRelief).mInteger!=0;
 if(kind!=1&&kind!=2&&!toilet)return false;
 RSSE_SCRIPT* s=RSSE_GetScriptPointer(static_cast<int32_t>(object->mF20));if(!s||s->mVarCount<12||!s->mVars.get())return false;
 bool three=kind==2&&rules::ThreePositionShow(info->mId);
 bool generated=s->mProgramWords>=3&&s->mCode[0]==0x80000003u&&s->mCode[1]==V(12)&&s->mCode[2]>=31401&&s->mCode[2]<=Signature;
 if(three&&!generated)return false;
 if(!three&&s->mProgramWords>=3&&s->mCode[0]==0x80000003u&&s->mCode[1]==V(12)&&s->mCode[2]==Signature&&rules::PoolMatches(object->mF59,s->mLimboCount,s->mWalkCount)){
  static std::map<int,int> peaks;
  int occupied=s->mVars[5];int& peak=peaks[s->mHandle];
  if(occupied>peak){peak=occupied;SamsUtilities::UDebug("port: parallel service occupancy: object %u type %u reached %d of %d",object->mBase.GetThingId().mIndex,object->mObjectType,peak,static_cast<int>(object->mF59));}
  return false;
 }
 // Stop new admissions while an original or incorrectly sized saved program drains. Let an already walking customer finish admitting.
 bool busy=s->mVars[0]!=0||s->mVars[1]!=0||s->mVars[5]!=0||s->mLimboUsed!=0||s->mBounceUsed!=0;
 for(int i=0;i<s->mWalkCount;++i)if(s->mWalk[i].mState!=0)busy=true;
 if(busy||object->mPersonLoaded!=0)return object->mPersonLoaded==0;
 if(three) {
  int vars[12];std::copy_n(s->mVars.get(),12,vars);int old=s->mHandle;
  RSSE_KillScript(old,0);object->CreateRideScript();
  auto* restored=RSSE_GetScriptPointer(static_cast<int32_t>(object->mF20));
  if(restored&&restored->mVarCount>=12)std::copy_n(vars,12,restored->mVars.get());
  SamsUtilities::UDebug("port: restored original three-position sideshow animation script: object %u",object->mBase.GetThingId().mIndex);
  return false;
 }
 int capacity=object->mF59;if(capacity<1||capacity>32)return false;
 bool luxury=spa::IsSpa(info->mId);
 auto original=(kind==2||luxury)?OriginalProgram(object):std::vector<uint32_t>{};
 if(kind==2&&original.empty())return false;
 std::vector<Walk> walks=kind==2?FindWalks(original.data(),static_cast<int>(original.size())):std::vector<Walk>{};
 Visuals visuals=(kind==2||luxury)?FindVisuals(original):Visuals{};
 if(luxury){ // Native building creation only; no toilet audio or source-building gameplay.
  visuals=Visuals{};visuals.startup={0x80000011u,0,0};
 }
 Program code=Build(capacity,luxury?10:kind==1?1:toilet?4:6,walks,true,visuals);
 auto* words=static_cast<uint32_t*>(tpw::ArenaAlloc(code.words.size()*4));
 auto* vars=static_cast<int32_t*>(tpw::ArenaAllocZeroed(code.variables*4));
 auto* limbo=walks.empty()?static_cast<RSSE_LIMBO*>(tpw::ArenaAllocZeroed(capacity*sizeof(RSSE_LIMBO))):nullptr;
 auto* walk=walks.empty()?nullptr:static_cast<RSSE_WALK*>(tpw::ArenaAllocZeroed(capacity*sizeof(RSSE_WALK)));
 if(!words||!vars||(walks.empty()?!limbo:!walk)){tpw::ArenaFree(words);tpw::ArenaFree(vars);tpw::ArenaFree(limbo);tpw::ArenaFree(walk);return false;}
 std::memcpy(words,code.words.data(),code.words.size()*4);std::copy_n(s->mVars.get(),std::min(12,s->mVarCount),vars);vars[2]=capacity;vars[5]=0;
 tpw::ArenaFree(s->mCode.get());tpw::ArenaFree(s->mVars.get());tpw::ArenaFree(s->mLimbo.get());tpw::ArenaFree(s->mWalk.get());
 s->mCode=words;s->mProgramWords=static_cast<int32_t>(code.words.size());s->mVars=vars;s->mVarCount=code.variables;
 s->mLimbo=limbo;s->mLimboCount=walks.empty()?capacity:0;s->mLimboUsed=0;
 s->mWalk=walk;s->mWalkCount=walks.empty()?0:capacity;s->mState=0;s->mCountdown=0;s->mCommandAnswer=0;
 s->mFA0[0]=0;s->mFA0[1]=0;s->mFloatDuration=0;
 SamsUtilities::UDebug("port: parallel services: object %u type %u, %d concurrent places, %d repeated walk positions",object->mBase.GetThingId().mIndex,object->mObjectType,capacity,static_cast<int>(walks.size()));
 return false;
}
}

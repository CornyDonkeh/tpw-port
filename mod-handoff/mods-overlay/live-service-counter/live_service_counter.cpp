// Optional display-only occupancy counter. GPL-3.0-or-later.
#include "mods.h"
#include "LiveServiceCounter.h"
#include "ThingReceivers.h"
#include "rsse.h"
#include "counter_rules.h"
#include <cstdio>
namespace tpw::mods {void SwitchOn_live_service_counter(Hooks& h){h.liveServiceCounter=true;}}
namespace service_counter {
const char16_t* Text(CObject* object){
 static char16_t text[48];int count=0,capacity=object?object->mF59:0;
 RSSE_SCRIPT* s=object?RSSE_GetScriptPointer(static_cast<int32_t>(object->mF20)):nullptr;
 if(s){
  std::vector<unsigned> ids;
  for(int i=0;i<s->mLimboCount;++i)ids.push_back(s->mLimbo[i].mPeep);
  for(int i=0;i<s->mWalkCount;++i)if(s->mWalk[i].mState!=0)ids.push_back(s->mWalk[i].mPeep);
  for(int i=0;i<s->mBounceCount;++i)ids.push_back(s->mBounce[i].mPeep);
  for(int i=0;i<s->mSaveWordCount;++i)ids.push_back(static_cast<unsigned>(s->mSaveWords[i]));
  if(s->mVarCount>5){if(s->mVars[1]>0)ids.push_back(static_cast<unsigned>(s->mVars[1]));count=Count(ids,s->mVars[5]);if(s->mVars[2]>0)capacity=s->mVars[2];}
  else count=Count(ids,0);
 }
 char ascii[48];std::snprintf(ascii,sizeof ascii,"%d/%d",count,capacity);int i=0;for(;ascii[i]&&i<47;++i)text[i]=static_cast<unsigned char>(ascii[i]);text[i]=0;return text;
}
}

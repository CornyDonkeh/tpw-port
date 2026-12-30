// Optional service policies. GPL-3.0-or-later.
#pragma once
#include <cstdint>
#include <algorithm>
#include <limits>
namespace parallel_service::rules {
constexpr bool PoolMatches(int target,int limbo,int walk) { return target>=1&&target<=32&&((limbo==target&&walk==0)||(walk==target&&limbo==0)); }
// Full novelty, then a smooth fade to 80% of new appeal over one further novelty period.
inline int RetainedAppeal(int age,int days) {
 int64_t d=std::max(1,days),p=std::clamp<int64_t>(int64_t(age)-d,0,d),den=d*d*d;
 return 1000-static_cast<int>((200*p*p*(3*d-2*p)+den/2)/den);
}
inline int AppealScore(bool enabled,int score,int age,int days,int multiplier,bool coaster,int ui) {
 int64_t result=std::max(0,score);
 if(enabled&&ui>=0&&ui<=2)result=(result*std::max(1,multiplier)*RetainedAppeal(age,coaster?730:days)+999)/1000;
 else if(age<=days)result*=multiplier;
 return static_cast<int>(std::clamp<int64_t>(result,0,std::numeric_limits<int>::max()));
}
inline int ExternalAttractionPoints(int base,int bonus,int age,bool coaster) {
 int64_t raw=std::max<int64_t>(10,int64_t(std::max(0,base))+std::max(0,bonus));
 int64_t boosted=(raw*3+1)/2; // 50% more external draw than the old full-new total.
 int64_t value=(boosted*RetainedAppeal(age,coaster?730:150)+999)/1000;
 return static_cast<int>(std::min<int64_t>(value,std::numeric_limits<int>::max()));
}
inline int VisitWindow(int base,int spread,uint32_t random) {
 base=std::clamp(base,1,86400);spread=std::clamp(spread,0,base-1);
 return base-spread+static_cast<int>(random%static_cast<uint32_t>(2*spread+1));
}
inline int TickVisit(bool enabled,int remaining) { return enabled?(remaining>0?remaining-1:0):remaining-1; }
inline bool CanRenewVisit(bool enabled,int remaining,int happiness,uint32_t cash,bool closed,bool paid) {
 return enabled&&remaining<=0&&happiness>=50&&cash>0&&!closed&&paid;
}
inline bool ShouldLeave(bool enabled,int remaining,int happiness,bool closed) {
 return closed||happiness<(enabled?10:1)||(enabled?remaining<=0:remaining==0);
}
inline bool CanCancelLeaving(bool enabled,int remaining,int happiness,bool closed) {
 return remaining>0&&happiness>=(enabled?10:1)&&!closed;
}
inline bool LegacyVisit(int remaining,uint32_t elapsed,bool paid,int state) {
 int64_t initial=int64_t(remaining)+elapsed;
 return paid&&state>=6&&state<=17&&initial>=-2&&initial<300;
}
constexpr bool ThreePositionShow(int id) {
 return id==2307||id==1303||id==1304||id==3300||id==4301||id==4304;
}
constexpr bool RapidEntry(int ui,bool toilet,int id) {
 return toilet||ui==1||(ui==2&&!ThreePositionShow(id));
}
constexpr int RestaurantToiletRelief(bool enabled,int ui,int shop) { return enabled&&ui==1&&shop==3?80:0; }
constexpr bool StarterService(int id) {
 return id==1419||id==2406||id==3403||id==4406||id==1208||id==2207||id==3204||id==4203;
}
}

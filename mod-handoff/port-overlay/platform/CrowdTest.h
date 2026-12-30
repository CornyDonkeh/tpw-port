// GPL-3.0-or-later. One-shot guest arrival test policy.
#pragma once
#include <algorithm>
namespace crowd_test {
constexpr int Action=1000;
bool Enabled();
inline int OfflineLimit(){return Enabled()?10000:1500;}
inline int ExtraGuestsAtLimit(int visitors,int alreadyOnBus,int limit) {
 int current=std::max(0,visitors),pending=std::max(0,alreadyOnBus);
 if(current>=limit || pending>=limit-current)return 0;
 return std::min(500,limit-current-pending);
}
inline int ExtraGuests(int visitors,int alreadyOnBus) {
 return ExtraGuestsAtLimit(visitors,alreadyOnBus,OfflineLimit());
}
}

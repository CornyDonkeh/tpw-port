// GPL-3.0-or-later.
#pragma once
#include <algorithm>
#include <vector>
#include <set>
namespace service_counter {
inline int Count(const std::vector<unsigned>& ids,int legacyCount) {
 std::set<unsigned> unique;for(unsigned id:ids)if(id)unique.insert(id);
 return std::max(static_cast<int>(unique.size()),std::max(0,legacyCount));
}
}

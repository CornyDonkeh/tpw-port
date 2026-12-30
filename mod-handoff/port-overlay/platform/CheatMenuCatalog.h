// GPL-3.0-or-later. IDs are the original gKeyEntriesCheat action IDs.
#pragma once
#include <cstdint>
namespace cheat_menu {
enum class Target { None, Path, Ride };
struct Action {int id,group;const char16_t* name;Target target=Target::None;};
inline constexpr const char16_t* groups[]={u"Money",u"People",u"Park",u"Weather",u"Tickets",u"Events"};
inline constexpr Action actions[]={
 {28,0,u"Add $10,000"},{24,0,u"Apply for loan 1"},{25,0,u"Apply for loan 2"},{26,0,u"Apply for loan 3"},{27,0,u"Apply for loan 4"},
 {1000,1,u"Call 500 test visitors"},
 {13,1,u"Spawn one guest",Target::Path},{14,1,u"Spawn five guests",Target::Path},{15,1,u"Populate park (adds staff too)"},
 {18,1,u"Spawn security guard",Target::Path},{19,1,u"Spawn researcher",Target::Path},{20,1,u"Spawn mechanic",Target::Path},
 {21,1,u"Spawn janitor",Target::Path},{22,1,u"Spawn entertainer",Target::Path},{23,1,u"Spawn one of each staff",Target::Path},
 {11,2,u"Complete all research"},{12,2,u"Undo research cheat"},{10,2,u"Clean all litter"},
 {8,2,u"Drop litter",Target::Path},{9,2,u"Drop vomit",Target::Path},{39,2,u"Break down a ride",Target::Ride},
 {0,3,u"Weather -1"},{1,3,u"Weather +1"},{2,3,u"Weather -10"},{3,3,u"Weather +10"},
 {5,3,u"Weather off (100)"},{4,3,u"Restore normal weather"},{6,3,u"Toggle real-time lighting"},{7,3,u"Toggle frame rate"},
 {29,4,u"Local golden ticket 1"},{30,4,u"Local golden ticket 2"},{31,4,u"Local golden ticket 3"},
 {32,4,u"Local golden ticket 4"},{33,4,u"Local golden ticket 5"},{34,4,u"Local golden ticket 6"},
 {35,4,u"Global golden ticket 1"},{36,4,u"Global golden ticket 2"},{37,4,u"Global golden ticket 3"},{38,4,u"Global golden ticket 4"},
 {41,5,u"Staff strike + month costs"},{16,5,u"Play / stop winning scene"},{17,5,u"Start bankruptcy scene"}
};
inline const Action* Find(int id) {for(const auto& a:actions) if(a.id==id) return &a;return nullptr;}
}

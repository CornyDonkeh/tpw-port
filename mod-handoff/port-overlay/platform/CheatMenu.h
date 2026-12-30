// GPL-3.0-or-later. Native cheat-menu input hooks.
#pragma once
#include <cstdint>
class InterfaceWindow;
namespace cheat_menu {
bool Enabled();
bool HandleKey(int32_t key,int32_t flags,bool down);
bool ParkInput(InterfaceWindow*,int32_t message,int32_t a,int32_t b);
void Reset();
}

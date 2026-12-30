// Optional local sideshow gameplay hook; implemented by the external mod. GPL-3.0-or-later.
#pragma once
#include <cstdint>
namespace sideshow_enjoyment {
bool Enabled();
int GameAppeal(uint32_t level);
int ExcitementEnjoyment(uint32_t level);
int Participation(uint32_t chance, uint32_t prize, uint32_t price);
int LossPenalty(int original);
uint32_t Willingness(uint32_t value, uint32_t chance, uint32_t prize, uint32_t price);
}

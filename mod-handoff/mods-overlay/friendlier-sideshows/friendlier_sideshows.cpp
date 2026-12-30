// Optional local sideshow gameplay mod. GPL-3.0-or-later.
#include "mods.h"
#include "SideshowEnjoyment.h"
#include "balance.h"
namespace tpw::mods { void SwitchOn_friendlier_sideshows(Hooks& hooks) { hooks.sideshowEnjoyment = true; } }
namespace sideshow_enjoyment {
int GameAppeal(uint32_t level) { return rules::GameAppeal(level); }
int ExcitementEnjoyment(uint32_t level) { return rules::ExcitementEnjoyment(level); }
int Participation(uint32_t chance, uint32_t prize, uint32_t price) { return rules::Participation(Enabled(), chance, prize, price); }
int LossPenalty(int original) { return rules::LossPenalty(Enabled(), original); }
uint32_t Willingness(uint32_t value, uint32_t chance, uint32_t prize, uint32_t price) { return rules::Willingness(Enabled(), value, chance, prize, price); }
}

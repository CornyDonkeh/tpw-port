// GPL-3.0-or-later.
#include "mods.h"
#include "SavedCapacityRefresh.h"
#include "capacity_rules.h"
namespace tpw::mods { void SwitchOn_refresh_saved_capacities(Hooks& hooks) { hooks.refreshSavedCapacities = true; } }
namespace saved_capacity { int Target(int type, bool toilet, int configured, int current) { return rules::Target(Enabled(),type,toilet,configured,current); } }

// mods.cpp: the hooks the mods that are on switch on, put into the game (mods.h).
#include "mods.h"

#include "EntertainerSecondActs.h"
#include "Ps1PickRotation.h"
#include "Ps1SaveRepair.h"
#include "Ps2Characters.h"
#include "RideBadges.h"
#include "ThingReceivers.h"
#include "TpiWorlds.h"

namespace quick_fire { bool active = false; bool Enabled() { return active; } }

namespace cheat_menu { bool active = false; bool Enabled() { return active; } }

namespace staff_hiring { bool active = false; bool Enabled() { return active; } }

namespace admission { bool active = false; bool Enabled() { return active; } }

namespace patrol { bool active = false; bool Enabled() { return active; } }

namespace sideshow_enjoyment { bool active = false; bool Enabled() { return active; } }

namespace saved_capacity { bool active = false; bool Enabled() { return active; } }

namespace parallel_service { bool active=false; bool Enabled(){return active;} }

namespace service_counter {bool active=false;bool Enabled(){return active;}}

namespace guest_inspector {bool active=false;bool Enabled(){return active;}}

namespace teleport_pad {bool active=false;bool Enabled(){return active;}}

namespace spa {bool active=false;bool Enabled(){return active;}}

namespace crowd_test {bool active=false;bool Enabled(){return active;}}

namespace tpw::mods {

void Apply(const Hooks& hooks) {
    guest_inspector::active=hooks.guestInspector;
    teleport_pad::active=hooks.teleportPads;
    spa::active=hooks.spaServices;
    crowd_test::active=hooks.largeCrowds;
    service_counter::active=hooks.liveServiceCounter;
    parallel_service::active=hooks.parallelServices;
    saved_capacity::active = hooks.refreshSavedCapacities;
    sideshow_enjoyment::active = hooks.sideshowEnjoyment;
    quick_fire::active = hooks.quickFireStaff;
    cheat_menu::active = hooks.cheatMenu;
    staff_hiring::active = hooks.unlimitedStaff;
    admission::active = hooks.admissionGuide;
    patrol::active = hooks.patrolManager;
    gModStrikeGate = hooks.strikeGate;
    gModStrikeMessages = hooks.strikeMessages;
    gModStaffBridgeWander = hooks.staffBridgeWander;
    gModLandRoughEdges = hooks.landRoughEdges;
    gModLandFairPrice = hooks.landFairPrice;
    gModLandThinStrips = hooks.landThinStrips;
    gModLandUnbought = hooks.landUnbought;
    gModPs1Badge = hooks.ps1Badge;
    gModPs1Ground = hooks.ps1Ground;
    gModPs1SaveRepair = hooks.ps1SaveRepair;
    gModPs1PickRotation = hooks.ps1PickRotation;
    gModTpiWorlds = hooks.tpiWorlds;
    gModTpiIslands = hooks.tpiIslands;
    gModEntertainerSecondActs = hooks.entertainerSecondActs;
    gModPs2Characters = hooks.ps2Characters;
}

}  // namespace tpw::mods

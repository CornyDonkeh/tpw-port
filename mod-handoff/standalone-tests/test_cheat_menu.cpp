// GPL-3.0-or-later. Test the actual cheat-menu UI against a direct-child native window fixture.
#define main prior_patrol_test_main
#define UI_SendMessage PatrolFixture_SendMessage
#include "test_patrol_manager.cpp"
#undef UI_SendMessage
#undef main
#include "../tpw-port/platform/CheatMenuCatalog.h"
InterfaceWindow fixtureRoot,fixtureGame;
InterfaceWindow* gUIRootWindow=&fixtureRoot;
InterfaceWindow* gGameWindow=&fixtureGame;
InterfaceWindow* panel=nullptr;
int UI_SendMessage(InterfaceWindow* w,int message,int a,int b){if(w&&w->callback) return w->callback(w,message==4?0x14:message,a,b);return 0;}
void UIMain_SetPanel(InterfaceWindow* w){panel=w;}
void UIMain_DecideKbCapture(){}
bool UIMain_CheckPanel(){if(!panel)return false;auto* p=panel;UI_SendMessage(p,5,0,0);panel=nullptr;return true;}
namespace cheat_menu {
static bool mod=true,available=true,cheating=false,valid=true;
static int switchCalls=0,pointerUpdates=0;
static std::vector<int> ran;
bool Enabled(){return mod;}
bool Available(){return available;}
bool Cheating(){return cheating;}
void SetCheating(bool value){cheating=value;++switchCalls;}
int RunAction(int id){if(Find(id)->group==5)assert(panel==nullptr);ran.push_back(id);return 1;}
void UpdateTargetPointer(int32_t){++pointerUpdates;}
bool ValidTarget(Target){return valid;}
}
#include "../tpw-port/overrides/src/game/ui/cheat_menu.inc"
int main(){
    using namespace cheat_menu;
    mod=false;assert(!HandleKey(0x7900,0,true));assert(!menu);
    mod=true;available=false;assert(!HandleKey(0x7900,0,true));assert(!menu);
    available=true;assert(HandleKey(0x7900,0,true));assert(menu && panel==menu);
    auto* first=menu;assert(HandleKey(0x7900,0,true));assert(menu==first); // held F10 does not flicker
    assert(HandleKey(0x7900,0,false));assert(!cheating && switchCalls==0 && ran.empty());
    Choose(28);assert(ran.empty()); // money is gated, opening the menu did not enable cheats
    for(auto* child:menu->children){assert(child->mRect.mLeft>=menu->mRect.mLeft && child->mRect.mRight<=menu->mRect.mRight);assert(child->mRect.mTop>=menu->mRect.mTop && child->mRect.mBottom<=menu->mRect.mBottom);}
    std::set<int> found;
    for(int tab=0;tab<6;++tab){Callback(menu,0x100,base+10+tab,0);assert(visible.size()<=10 && !visible.empty());
        for(int id:visible){assert(found.insert(id).second);assert(Find(id)->group==tab);}
    }
    assert(found.size()==42 && found.count(1000) && !found.count(40)); // omit the known no-op ride-worn cheat
    group=4;Refresh();Choose(29);assert(ran.back()==29 && !cheating); // original tickets work without cheat mode
    Callback(menu,0x100,base+2,0);assert(cheating && switchCalls==1);
    Choose(28);assert(ran.back()==28); // native money action, no extra activation deposit
    Choose(1000);assert(ran.back()==1000); // crowd button is dispatched once, no placement needed
    const auto before=ran.size();Choose(21);assert(!menu && prompt && pending==21 && ran.size()==before);
    valid=false;assert(ParkInput(&fixtureGame,0x10005,0,0));assert(ran.size()==before && pending==21);
    assert(ParkInput(&fixtureGame,0x10004,0,0));
    valid=true;assert(ParkInput(&fixtureGame,0x10005,0,0));assert(ran.back()==21 && pending==-1 && !prompt);
    assert(ParkInput(&fixtureGame,0x10004,0,0));assert(!ParkInput(&fixtureGame,0x10005,0,0));
    Open();Choose(39);assert(pending==39);const auto rideBefore=ran.size();
    assert(HandleKey(27,0,true));assert(pending==-1 && ran.size()==rideBefore);assert(HandleKey(27,0,false));
    Open();Choose(8);assert(ParkInput(&fixtureGame,0x10005,1,0));assert(pending==-1);assert(ParkInput(&fixtureGame,0x10004,1,0));
    Open();Choose(17);assert(!menu && ran.back()==17); // close before a scene transition
    Open();Callback(menu,0x100,base+4,0);assert(!menu && !panel);
    Open();HandleKey(0x7900,0,true);assert(!menu);HandleKey(0x7900,0,false);
    Open();Choose(9);Reset();assert(!menu&&!prompt&&pending==-1);
    std::cout<<"PASS: F10 scope/repeat/toggle, six contained tabs, 41 original action IDs, no-op exclusion, explicit activation, native action dispatch, safe target/cancel flow, scene close and teardown\n";
}

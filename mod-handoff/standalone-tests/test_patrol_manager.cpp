// GPL-3.0-or-later. Exercise the shipped manager code against deterministic engine fixtures.
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <set>
struct MapId {uint16_t mIndex=0;};
struct CStaff {
    uint8_t bytes[3]{}; MapId mPatrolRegionBL{1},mPatrolRegionTR{16384};std::u16string name=u"Worker";
    void SetPatrolArea(MapId a,MapId b){mPatrolRegionBL=a;mPatrolRegionTR=b;}
    void CancelPatrolArea(){mPatrolRegionBL={1};mPatrolRegionTR={16384};}
    int HasPatrolArea(){return mPatrolRegionBL.mIndex!=1 || mPatrolRegionTR.mIndex!=16384;}
    const char16_t* GetName(){return name.c_str();}
};
constexpr int kThingArraySize=1024;
struct Entry {void* mThing=nullptr;} gThingArray[kThingArraySize];
struct UI_RGBA {uint8_t r,g,b,a;};
struct InterfaceDrawObject{virtual ~InterfaceDrawObject()=default;};
struct InterfaceTextObjectSprite:InterfaceDrawObject { explicit InterfaceTextObjectSprite(void*){} };
void* GetFontTableEntry(uint32_t){return nullptr;}
struct DrawObjectLibrary {static InterfaceDrawObject* FindDrawObject(char*){return nullptr;}};
struct InterfaceWindow {
    struct Rect {int mLeft=0,mTop=0,mRight=0,mBottom=0;} mRect;
    InterfaceWindow* mParent=nullptr;
    int32_t(*callback)(InterfaceWindow*,int32_t,int32_t,int32_t)=nullptr;
    bool enabled=true;
    int16_t mZ=0;int mId=0;bool visible=true;std::u16string label;std::vector<InterfaceWindow*> children;
    virtual ~InterfaceWindow(){for(auto* w:children) delete w;}
    InterfaceWindow* CreateObject(int,int,int,int,int,int,int);
    void SetDrawObject(InterfaceDrawObject*){}
    void SetClientDrawObject(InterfaceDrawObject* obj){delete obj;}
    void SetFont(void*){} void SetFontJust(int,int){} void SetFontWrap(int,int){} void SetFontColour(int,int,int,int){}
    void CaptureKb(int){}
    void setZ(int16_t z){mZ=z;}
    void SetCallbackFunction(int32_t(*fn)(InterfaceWindow*,int32_t,int32_t,int32_t)){callback=fn;}
    void SetClientDrawText(char16_t* s){label=s?s:u"";}
    void Enable(int value){enabled=value!=0;}
    void Show(int on){visible=on;}
    InterfaceWindow* GetWindow(int id){for(auto* w:children) if(w->mId==id) return w;return nullptr;}
    int32_t CallDefaultWindowHandler(int32_t,int32_t,int32_t){return 0;}
};
struct InterfaceButton:InterfaceWindow {void SetTextDownColour(UI_RGBA){};void SetState(int,int){}};
InterfaceWindow* InterfaceWindow::CreateObject(int kind,int attr,int id,int l,int t,int r,int bot){
    InterfaceWindow* b=kind==2?static_cast<InterfaceWindow*>(new InterfaceButton):new InterfaceWindow;
    b->mId=id;b->mParent=this;
    if(attr&0x400) for(auto* parent=this;parent;parent=parent->mParent){l+=parent->mRect.mLeft;r+=parent->mRect.mLeft;t+=parent->mRect.mTop;bot+=parent->mRect.mTop;}
    b->mRect={l,t,r,bot};children.push_back(b);return b;
}
void MAKECOLUMNBUTTON(InterfaceWindow* w,char16_t* text,int32_t,int32_t,int32_t,int32_t,int32_t){w->SetClientDrawText(text);}
struct CUI2DMap {alignas(8) uint8_t bytes[0x60]{};int redraws=0;void UpdateMap(){++redraws;}} gUI2DMap;
template<class T>T& Field(CUI2DMap* m,size_t off){return *reinterpret_cast<T*>(m->bytes+off);}
float MapPixels(){return 1;}
bool gPortWideMap=true;int gUIUnitWidth=2048,gUIUnitHeight=1536,gScreenWidth=1024,gScreenHeight=768;
bool LLCC_IsPatrolAreaLegal(int,int,int,int){return true;}
namespace bfl::draw {struct CColour{uint8_t mRed{},mGreen{},mBlue{},mAlpha{};};struct CDraw {void* mRenderContext=nullptr;int mViewPort=0,mClipRect=0;};}
struct DrawOps {int calls=0;void Slot24(void*,void*,int,void*,void*){++calls;}void Slot28(void*,void*,int,void*,void*){++calls;}} ops;
DrawOps* UI2DMapDrawOps(void*){return &ops;}
uint32_t testTick=1000;uint32_t IveGotTicks(){return testTick;}
int32_t gUIDoubleClickTime=500;
void* openedStaff=nullptr;
namespace patrol {void Close();}
int32_t UI_SendMessage(InterfaceWindow*,int32_t msg,int32_t,int32_t){if(msg==4) patrol::Close();return 0;}
void UIMain_GotoStatusPanelForThing(void* staff){openedStaff=staff;}
namespace patrol {std::filesystem::path MetadataPath(){return "patrol-test-metadata.txt";}bool active=false;bool Enabled(){return active;}}
#include "../tpw-port/overrides/src/game/ui/patrol_manager.inc"
void Mouse(int x,int y){
    int ux=int(2*(512+(x-64)*3.75f));
    int uy=int(1536-2*(384+(y-64)*(425.0f/128)));
    patrol::MapInput(&gUI2DMap,0x10003,(ux<<16)|(uy&65535),0);
}
int main(){
    using namespace patrol;
    std::filesystem::remove(MetadataPath());
    InterfaceWindow window;
    // Off must leave the original map untouched.
    Open(&window);assert(root==nullptr && window.children.empty());
    assert(!MapInput(&gUI2DMap,0x10005,0,0));
    bfl::draw::CDraw draw;Draw(&gUI2DMap,draw);assert(ops.calls==0);
    CStaff a,b,c,research;
    a.bytes[2]=b.bytes[2]=c.bytes[2]=5;research.bytes[2]=8;
    a.SetPatrolArea({uint16_t(10+10*128+1)},{uint16_t(20+20*128+1)});
    b.SetPatrolArea(a.mPatrolRegionBL,a.mPatrolRegionTR);
    gThingArray[1].mThing=&a;gThingArray[2].mThing=&b;gThingArray[3].mThing=&c;gThingArray[4].mThing=&research;
    active=true;Open(&window);assert(workers.size()==3 && zones.size()==1);assert(workers[0].zone==workers[1].zone);assert(workers[2].zone==0);
    assert(Panel(&window,0x100,base,0));assert(shown && pane && pane->visible);
    assert(!root->GetWindow(base)->visible);
    for(auto* control:pane->children) {
        assert(control->mRect.mLeft>=pane->mRect.mLeft && control->mRect.mRight<=pane->mRect.mRight);
        assert(control->mRect.mTop>=pane->mRect.mTop && control->mRect.mBottom<=pane->mRect.mBottom);
    }
    assert(pane->GetWindow(base+10+7)->visible==false); // empty rows do not resemble workers
    Field<int32_t>(&gUI2DMap,0x24)=128;Field<int32_t>(&gUI2DMap,0x28)=128;
    Field<float>(&gUI2DMap,0x54)=64;Field<float>(&gUI2DMap,0x58)=64;Field<float>(&gUI2DMap,0x5c)=1;
    // New zone must not replace the selected pre-existing patrol.
    assert(Panel(&window,0x1000a,'N',0));assert(creating && selectedZone==0);
    Mouse(40,40);MapInput(&gUI2DMap,0x10005,0,0);Mouse(30,30);MapInput(&gUI2DMap,0x10004,0,0);
    assert(zones.size()==2 && Current()->x0==30 && Current()->y0==30 && Current()->x1==40 && Current()->y1==40);
    int created=selectedZone;
    selectedWorker=3;assert(Panel(&window,0x1000a,'A',0));assert(workers[2].zone==created && c.HasPatrolArea());
    // Redrawing propagates to every worker sharing that zone, not other zones.
    selectedWorker=1;Callback(pane,0x100,base+22,0);
    Callback(pane,0x100,base+21,0);Mouse(15,15);MapInput(&gUI2DMap,0x10005,0,0);Mouse(25,25);MapInput(&gUI2DMap,0x10004,0,0);
    assert(a.mPatrolRegionBL.mIndex==c.mPatrolRegionBL.mIndex && b.mPatrolRegionBL.mIndex!=a.mPatrolRegionBL.mIndex);
    MapInput(&gUI2DMap,0x10006,0,0); // consume click synthesized after a drag
    Mouse(18,18);MapInput(&gUI2DMap,0x10006,0,0);int hit=selectedZone;MapInput(&gUI2DMap,0x10006,0,0);assert(hit!=selectedZone);
    selectedZone=created;Callback(pane,0x100,base+24,0);assert(!a.HasPatrolArea() && !c.HasPatrolArea() && b.HasPatrolArea());
    // Esc cancels a preview without modifying staff.
    Callback(pane,0x100,base+20,0);Mouse(60,60);MapInput(&gUI2DMap,0x10005,0,0);assert(Panel(&window,0x1000b,27,0));assert(!editing && !dragging && zones.size()==1);
    for(const auto& w:workers) assert(w.kind!=8);
    for(int i=0;i<4;++i) {Callback(pane,0x100,base+3,0);assert(kind!=8);}
    kind=5;Draw(&gUI2DMap,draw);assert(ops.calls>0);
    Callback(pane,0x100,base+25,0);assert(!shown && !pane->visible);
    int beforeId=zones.front().id;Close();assert(root==nullptr && workers.empty());
    Open(&window);assert(zones.size()==1 && zones.front().id==beforeId);Close();
    std::filesystem::remove(MetadataPath());
    // The UI pages over the full list, never just the eight visible rows.
    std::vector<CStaff> many(500);
    std::fill(std::begin(gThingArray),std::end(gThingArray),Entry{});
    for(int i=0;i<500;++i){many[i].bytes[2]=5;gThingArray[i+1].mThing=&many[i];}
    Open(&window);Panel(&window,0x100,base,0);assert(selectedWorker==1 && page==0);
    selectedWorker=8;assert(Panel(&window,0x1000a,9,0));assert(selectedWorker==9 && page==1);
    assert(Panel(&window,0x1000a,9,3<<16));assert(selectedWorker==8 && page==0);
    selectedWorker=500;page=62;Panel(&window,0x1000a,9,0);assert(selectedWorker==1 && page==0);
    Panel(&window,0x1000a,9,3<<16);assert(selectedWorker==500 && page==62);
    for(int i=0;i<500;++i) Panel(&window,0x1000a,9,0);
    assert(selectedWorker==500 && page==62);
    for(int i=0;i<500;++i) Panel(&window,0x1000a,9,3<<16);
    assert(selectedWorker==500 && page==62);
    const int prior=selectedWorker;Panel(&window,0x1000b,9,0);assert(selectedWorker==prior);
    assert(!Panel(&window,0x1000a,'A',0xc<<16)); // Ctrl+A stays available to the game
    Callback(pane,0x100,base+25,0);assert(root->GetWindow(base)->visible);
    assert(!Panel(&window,0x1000a,9,0));Close();
    Open(&window);Panel(&window,0x100,base,0);
    testTick=1000;Callback(pane,0x100,base+10,0);assert(openedStaff==nullptr && selectedWorker==1);
    testTick=1100;Callback(pane,0x100,base+10,0);assert(openedStaff==&many[0] && root==nullptr);

    std::filesystem::remove(MetadataPath());
    std::cout<<"PASS: disabled mod, import/grouping, staff types, reverse drag, new zone, assign, shared redraw, overlap cycling, deletion, Escape, researcher exclusion, double-click staff panel, native drawing, contained layout, hide/close, A/N shortcuts and 500-worker Tab/Shift+Tab across pages and wraparound\n";
    return 0;
}

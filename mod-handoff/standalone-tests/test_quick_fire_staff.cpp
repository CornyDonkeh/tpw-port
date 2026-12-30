#include <cassert>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <iostream>
struct CoolRect { int16_t mLeft,mTop,mRight,mBottom; bool PointIn(int x,int y) const { return x>=mLeft && x<mRight && y>=mTop && y<mBottom; } };
struct InterfaceWindow {
    CoolRect mRect{100,200,400,240},mClientRect=mRect; int mZ=5,id=0; std::vector<InterfaceWindow*> children;
    InterfaceWindow* CreateObject(int,int,int id,int l,int t,int r,int b) { auto* w=new InterfaceWindow; w->mRect={short(l),short(t),short(r),short(b)};w->id=id;children.push_back(w);return w; }
    InterfaceWindow* GetWindow(int id) { for(auto* c:children) if(c->id==id) return c;return nullptr; }
    void SetDrawObject(void*) {} void setZ(int z) {mZ=z;} void SetClientRect(CoolRect* r) {mClientRect=*r;}
};
struct DrawObjectLibrary { static void* FindDrawObject(uint32_t hash) { assert(hash==0x16d7940b);return nullptr;} };
struct CStaff {int job=0,fired=0;void SackMe(){assert(fired==0);++fired;}};
std::vector<CStaff> workers(2500);
CStaff* DataThing(int data) {return &workers.at(data-1);}
struct InterfaceListControl2 {
    InterfaceWindow** mItemWindows=nullptr;int mVisibleRows=3,mTopEntry=0,mItemCount=0,removed=0;
    std::vector<int> data;
    void GetData(int i,int32_t* out) {*out=data.at(i);}
    void RemoveItem(int i) {data.erase(data.begin()+i);mItemCount=data.size();++removed;}
    void UpdateDisplay() {}
};
#include "../tpw-port/overrides/src/game/ui/quick_fire_staff.inc"
int click(InterfaceWindow* w) {return (uint32_t(uint16_t(w->mRect.mLeft+1))<<16)|uint16_t(w->mRect.mTop+1);}
int main(){
 static_assert(quick_fire::kFireArtwork == (uint32_t(uint16_t(-27637)) | (uint32_t(5847) << 16)), "native fire artwork script encoding");
 InterfaceWindow rows[3];InterfaceWindow* ptrs[]={&rows[0],&rows[1],&rows[2]};
 for(int i=0;i<3;++i){rows[i].mRect.mTop+=40*i;rows[i].mRect.mBottom+=40*i;rows[i].mClientRect=rows[i].mRect;quick_fire::AttachBoot(&rows[i]);assert(rows[i].mClientRect.mRight<rows[i].GetWindow(quick_fire::kBootId)->mRect.mLeft);}
 InterfaceListControl2 list;list.mItemWindows=ptrs;
 for(int i=0;i<2500;++i){workers[i].job=i/500;list.data.push_back(i+1);} list.mItemCount=2500;
 assert(!quick_fire::HandleClick(&list,0x10001,0,click(rows[0].GetWindow(quick_fire::kBootId))));
 assert(!quick_fire::HandleClick(&list,0x11006,0,(110<<16)|210));
 // Deeply scrolled lists and reverse sorts must resolve the current displayed worker.
 list.mTopEntry=1800;std::reverse(list.data.begin(),list.data.end());int victim=list.data[1800];
 assert(quick_fire::HandleClick(&list,0x11006,0,click(rows[0].GetWindow(quick_fire::kBootId))));assert(workers[victim-1].fired==1);assert(list.mTopEntry==1800);
 // Repeated clicks dismiss all five jobs, including double-click notifications and final empty row.
 list.mTopEntry=0;int count=0;while(list.mItemCount){assert(quick_fire::HandleClick(&list,0x11006,count++%2,click(rows[0].GetWindow(quick_fire::kBootId))));}
 assert(list.removed==2500);for(auto& w:workers)assert(w.fired==1);
 assert(!quick_fire::HandleClick(&list,0x11006,0,click(rows[0].GetWindow(quick_fire::kBootId))));
 std::cout<<"Quick fire: layout, scroll/sort, all five jobs, 2500 sequential removals, empty list passed\n";
}

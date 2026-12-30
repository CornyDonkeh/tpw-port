// Optional obelisk transport, with the game's native shop status panel. GPL-3.0-or-later.
#include "mods.h"
#include "TeleportPads.h"
#include "ThingReceivers.h"
#include "World.h"
#include "MapCell.h"
#include "Mouse.h"
#include "intrface.h"
#include "InterfaceScrollBar.h"
#include "InterfaceWindow.h"
#include "ui_main.h"
#include "ui_DrawObject.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>
namespace tpw::mods {void SwitchOn_teleport_pads(Hooks& h){h.teleportPads=true;}}
namespace teleport_pad {
namespace {
constexpr char16_t Magic=0xe771;
CMapCell* Cell(uint16_t id){return id&&id<=16384&&gWorldMap?reinterpret_cast<CMapCell*>(reinterpret_cast<uint8_t*>(gWorldMap)+(id-1)*0x44):nullptr;}
bool Path(uint16_t id){auto* c=Cell(id);return c&&c->IsPath()&&!c->IsQueue()&&!c->IsEntrance()&&!c->IsExit();}
void Ensure(CObject* o){if(o->mSignB[0]!=Magic){std::fill_n(o->mSignB,33,0);o->mSignB[0]=Magic;o->mSignB[2]=50;}}
char16_t excitementLabel[64];
CObject* PanelObject(){return reinterpret_cast<CObject*>(gStaffRoomPanelThing);}
class DestinationMode final : public CMouseMode {
 CObject* object; CWorld* world; uint16_t id; uint32_t built[2];
 bool Valid() const {return gWorld==world&&id&&gThingArray[id].mThing==object&&!object->mBase.mDead&&IsPad(object->mObjectType)&&std::memcmp(built,object->mBuilt,sizeof built)==0;}
 void Finish(){UI_SetGameWindowCursor(0);gMouse->AssignMouseMode(new(std::nothrow) CMMDefault);}
public:
 explicit DestinationMode(CObject* o):object(o),world(gWorld),id(o->mBase.GetThingId().mIndex){std::memcpy(built,o->mBuilt,sizeof built);}
 int32_t GetMode() override {return 9;}
 void OnAssign() override {UI_SetGameWindowCursor(9);}
 void OnRelease() override {UI_SetGameWindowCursor(0);}
 void OnRightClick(int32_t,int32_t) override {Finish();}
 void OnLeftClick(int32_t,int32_t) override {
  if(!Valid()){Finish();return;}
  uint16_t cell=gIntrface.mF24;if(!Path(cell))return;
  int distance=std::abs(int((cell-1)&127)-object->mBase.mCellX)+std::abs(int((cell-1)>>7)-object->mBase.mCellY);
  if(distance<3)return;
  Ensure(object);object->mSignB[1]=cell;Finish();
 }
};
}
bool IsPad(uint16_t id){return Enabled()&&(id==1260||id==2260||id==3260||id==4260);}
int Excitement(const CObject* o){return o&&o->mSignB[0]==Magic?std::clamp(int(o->mSignB[2]),0,100):50;}
uint16_t Destination(const CObject* o){if(!o||!IsPad(o->mObjectType)||o->mSignB[0]!=Magic)return 0;uint16_t id=o->mSignB[1];return Path(id)?id:0;}
bool Accepts(const CPerson* p,const CObject* o){return p&&Destination(o)&&std::abs(int(p->GetPreferredExcitement())-Excitement(o))<=15;}
bool Exit(CPerson* p,CObject* o){
 if(!p||!o||!IsPad(o->mObjectType))return false;
 auto dest=Destination(o);if(!dest)return false; // A removed path uses the safe native local exit.
 auto* peep=reinterpret_cast<CPeep*>(p);
 MapPos x{static_cast<uint8_t>((dest-1)&127),128},y{static_cast<uint8_t>((dest-1)>>7),128};
 peep->Teleport(x,y);
 // Restore the sprite and any balloon through the game's native post-ride state.
 // RequiresTeleport also emits its existing arrival glitter here.
 p->SetState(static_cast<CPerson::PersonState>(12));
 // A zero-distance walking destination replaces the stale approach path. The next normal
 // leaving-ride update chooses another attraction from the arrival tile.
 peep->SetDest(tag_IDX_TYPE<IDXTYPEUniqueNameMapId,uint16_t>{dest});
 p->UseObject(o);p->SetState(static_cast<CPerson::PersonState>(15));return true;
}
void SetExcitement(CObject* object,int value){if(!object||!IsPad(object->mObjectType))return;Ensure(object);object->mSignB[2]=static_cast<char16_t>(std::clamp(value,0,100));}
bool NaturalGround(const CMapCell* cell){
 if(!Enabled()||!cell||!gWorld||!gWorldMap)return false;
 int type=static_cast<int>(cell->mType);if(type!=4&&type!=9&&type!=10)return false;
 auto* parent=Cell(cell->mParentID?cell->mParentID:cell->mCellId);if(!parent)return false;
 auto id=parent->GetObjectThingId().mIndex;if(!id)return false;
 auto* thing=static_cast<CThing*>(gThingArray[id].mThing);
 return thing&&thing->mKind==3&&!thing->mDead&&IsPad(reinterpret_cast<CObject*>(thing)->mObjectType);
}
void RefreshFootprint(CObject* object,bool force){
 if(!object||!IsPad(object->mObjectType))return;
 Ensure(object);if(!force&&object->mSignB[3]==1)return;
 // Earlier pads reserved an unused '*' tile behind the entrance. Release only
 // that exact cell, only when it still belongs to this pad and is ordinary ride land.
 int turn=((object->mRotation%360)+360)%360;
 int dx=turn==90?1:turn==270?-1:0,dy=turn==0?1:turn==180?-1:0;
 int x=int((object->mF30-1)&127)+dx,y=int((object->mF30-1)>>7)+dy;
 if(x>=0&&x<128&&y>=0&&y<128){
  auto* extra=Cell(static_cast<uint16_t>(x+y*128+1));
  if(extra&&static_cast<int>(extra->mType)==4&&extra->mParentID==object->mF30)extra->Reset(true);
 }
 if(auto* origin=Cell(object->mF30)){
  if(NaturalGround(origin)){origin->mTileData[0]=0;origin->mTileData[1]=0x37;origin->mTileData[2]=0;origin->RefreshHFieldTile();}
 }
 object->mSignB[3]=1;
}
void RefreshLoadedFootprints(){
 if(!Enabled()||!gWorld)return;
 for(auto* entry=gUsedThingHead;entry;entry=entry->mNextUsed){
  auto* thing=static_cast<CThing*>(entry->mThing);
  if(thing&&thing->mKind==3&&!thing->mDead)RefreshFootprint(reinterpret_cast<CObject*>(thing),true);
 }
}
bool Open(void* thing){
 if(!Enabled()||!thing)return false;auto* object=static_cast<CObject*>(thing);
 if(!IsPad(object->mObjectType))return false;
 Ensure(object);gShopStatusPanel.Show(&object->mBase);return true;
}
// Kept as no-op hooks so the previous presented-frame overlay is completely absent.
bool Input(int,int,int,uint16_t){return false;}
void Draw(){}
void ConfigurePanel(ShopStatusPanel* panel){
 auto* object=PanelObject();if(!panel||!object||!IsPad(object->mObjectType)||!panel->mWindow)return;
 auto* window=panel->mWindow.get();
 // The generic shop list also contains ordinary shops: keep this editor on its pad.
 window->GetWindow(0xc069)->Show(0);window->GetWindow(0xc06a)->Show(0);
 // Sign B carries saved route metadata; keep the native two-line sign editor closed.
 window->GetWindow(0xc06e)->Enable(0);
 auto* slider=static_cast<InterfaceScrollBar*>(window->GetWindow(0xc06b));
 slider->SetMinMax(0,100);slider->SetPageValue(5);
 panel->mQuality=Excitement(object);slider->SetValue(panel->mQuality);
 window->GetWindow(0xc07f)->Show(0); // quality's three face indicators
 char label[64];std::snprintf(label,sizeof label,"Excitement: %d",panel->mQuality);
 size_t i=0;for(;label[i]&&i<63;++i)excitementLabel[i]=static_cast<unsigned char>(label[i]);excitementLabel[i]=0;
 window->GetWindow(0xc07e)->SetClientDrawText(excitementLabel);
 // Replace Apply To All with the original ride entrance/exit red-rope artwork.
 auto* button=window->GetWindow(0xc081);
 if(button->mHelpText!=9){
  if(auto* art=DrawObjectLibrary::FindDrawObject(uint32_t(21542)|(uint32_t(26485)<<16)))button->SetDrawObject(art);
  button->mHelpText=9;
 }
}
bool PanelMessage(ShopStatusPanel* panel,int message,int a,int b){
 auto* object=PanelObject();if(!object||!IsPad(object->mObjectType))return false;
 if(message==0x1000a)return true; // native next/previous shortcuts must not switch editors
 if(message==0x800&&a==0xc06b){
  panel->mQuality=std::clamp(b,0,100);SetExcitement(object,panel->mQuality);ConfigurePanel(panel);return true;
 }
 if(message==0x100&&a==0xc081){
  // Close synchronously before entering placement, freeing the entire park view.
  panel->ApplyChanges();panel->Remove();
  if(!gMouse)gMouse=new(std::nothrow) CMouse;
  if(gMouse)gMouse->AssignMouseMode(new(std::nothrow) DestinationMode(object));
  return true;
 }
 return false;
}
}

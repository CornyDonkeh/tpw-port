// Original optional luxury spa mod. GPL-3.0-or-later.
#include "mods.h"
#include "SpaServices.h"
#include "ThingReceivers.h"
#include "RideDB.h"
#include "MainBalance.h"
#include "World.h"
#include "ObjectParts.h"
#include "MapCell.h"
#include "TPEngine.h"
#include "rsse.h"
#include <algorithm>
#include <climits>
#include <cmath>
#include <map>
#include <set>
namespace tpw::mods { void SwitchOn_luxury_spas(Hooks& h) {h.spaServices=true;} }
namespace spa {
bool IsSpa(uint16_t id) {return Enabled() && (id==1250||id==2250||id==3250||id==4250);}
void CompleteVisit(CPerson* person,CObject* object) {
 if(!person||!object||!IsSpa(object->GetDBInfo()->mId))return;
 auto* p=reinterpret_cast<uint8_t*>(person);
 *reinterpret_cast<float*>(p+0x19c)=100.0f;
 for(int offset=0x1a4;offset<=0x1b8;offset+=4)*reinterpret_cast<float*>(p+offset)=0.0f;
 auto& remaining=*reinterpret_cast<int32_t*>(p+0x1bc);
 // An already expired customer receives a fresh base window before it is doubled.
 int base=remaining>0?remaining:std::max(1,gMainBalance.mValues[1].mInteger);
 remaining=static_cast<int32_t>(std::min<int64_t>(int64_t(base)*2,INT_MAX));
}
// Repair only the old automatic placeholder, leaving player-entered names alone.
static void RefreshSpaName(CObject* object) {
 auto matches=[&](const char16_t* text){for(int i=0;i<33;++i){if(object->mSignA[i]!=text[i])return false;if(!text[i])return true;}return false;};
 if(!matches(u"SIGNA_MISSING_STRING")&&!matches(u"SIGNB_MISSING_STRING")&&!matches(u"SIGNB"))return;
 std::fill(object->mSignA,object->mSignA+33,char16_t(0));std::fill(object->mSignB,object->mSignB+33,char16_t(0));
 const char* name=object->GetDBInfo()->Value(kRideSlot_Name).mString;
 if(name)for(int i=0;i<32&&name[i];++i)object->mSignA[i]=static_cast<unsigned char>(name[i]);
}
// A saved spa caches its entry/exit cells. Move only the old center doorway inside this spa's own footprint.
static void RefreshJungleDoor(CObject* object) {
 if(object->mObjectType!=1250||!gWorld||object->mF32!=object->mF34)return;
 auto* info=object->GetDBInfo();
 MapDelta offset{info->mEntryX,info->mEntryY,info->mEntryFlag};offset=offset.Rotate(object->mRotation);
 int desired=int(object->mF30)+offset.mX+offset.mY*128;
 if(desired<1||desired>16384||desired==object->mF32||object->mF32<1||object->mF32>16384)return;
 auto& old=gWorld->mMapCells[object->mF32-1];auto& next=gWorld->mMapCells[desired-1];
 if(old.mParentID!=next.mParentID||old.mParentID==0||int(old.mType)!=9||int(next.mType)!=4)return;
 auto direction=old.GetDirection();old.mType=static_cast<CELL_MODES>(4);old.ModifyDirection(0);old.RemoveNeighbour(0xff);
 next.mType=static_cast<CELL_MODES>(9);next.ModifyDirection(direction);next.RemoveNeighbour(0xff);
 auto* map=gWorld->GetMap();
 for(auto* cell:{&old,&next}) {
  map->SetTimeStamp(map->MakeNewTimeStamp(),tag_IDX_TYPE<IDXTYPEUniqueNameMapId,uint16_t>{cell->mCellId});
  cell->CalculateNeighbours(cell->mType,0,0,true);cell->SetHFieldTile();
  for(uint8_t d:{uint8_t(1),uint8_t(4),uint8_t(16),uint8_t(64)}) {
   auto* neighbour=cell->GetNeighbouringCell(d);if(neighbour&&neighbour->IsPath()) {
    neighbour->CalculateNeighbours(static_cast<CELL_MODES>(1),0,0,true);neighbour->SetHFieldTile();
    map->SetTimeStamp(map->MakeNewTimeStamp(),tag_IDX_TYPE<IDXTYPEUniqueNameMapId,uint16_t>{neighbour->mCellId});
   }
  }
 }
 object->mF32=object->mF34=static_cast<uint16_t>(desired);object->RecalculateBackOfQueue();
 SamsUtilities::UDebug("spa: moved saved Jungle entrance one tile to match the changing-hut door");
}
// Stock themed ornaments accompany the spas. They are visual instances, not buildings or map cells.
// Type number 0 follows the engine's existing unsaved-preview rule: recreated from the spa after a reload.
void UpdateDecorations() {
 struct Ornament {uint32_t handle=0;tag_sRideAnimSet* mesh=nullptr;};
 struct Pair {CObject* owner=nullptr;Ornament figures[1];};
 static CWorld* world=nullptr;static std::map<uint16_t,Pair> pairs;
 if(world!=gWorld){pairs.clear();world=gWorld;}
 if(!Enabled()||!gWorld)return;
 std::set<uint16_t> live;
 auto valid=[](const Ornament& o){return o.handle>0&&o.handle<kMaxRideInstances&&gRideAnimSets[o.handle]==o.mesh&&o.mesh&&o.mesh->mFF8==0;};
 auto release=[&](Pair& p){for(auto& o:p.figures)if(valid(o))DestroyRideInstance(o.handle);};
 for(auto* e=gUsedThingHead;e;e=e->mNextUsed) {
  auto* thing=static_cast<CThing*>(e->mThing);if(!thing||thing->mDead||thing->mKind!=3)continue;
  auto* object=reinterpret_cast<CObject*>(thing);if(!IsSpa(object->mObjectType)||!object->mF1C)continue;
  RefreshSpaName(object);RefreshJungleDoor(object);
  if(object->mObjectType!=2250)continue;
  uint16_t id=thing->GetThingId().mIndex;live.insert(id);auto& pair=pairs[id];
  if(pair.owner&&pair.owner!=object){release(pair);pair=Pair{};}pair.owner=object;
  if(valid(pair.figures[0]))continue;
  constexpr uint16_t donor=2401;constexpr float size=0.30f,height=13.07f;
  // The native gargoyle spans 20 units; its center is three scaled units from its origin.
  constexpr float xs[1]{12},zs[1]{7};
  auto* info=gRideDatabase.GetRideInfo(tag_IDX_TYPE<IDXTYPEUniqueNameObjectId,uint16_t>{donor});
  if(!info||info->mLoadFailed||gRideCountA+gRideCountB>=kMaxRideInstances-4)continue;
  auto* building=gRideAnimSets[object->mF1C];if(!building||!building->mHeads)continue;
  auto pose=building->mHeads->mHeader->mF78->mMatrix;
  // Decorative instances keep native proportions independently of their parent transform.
  for(int r=0;r<3;++r){float length=std::sqrt(pose.m[r][0]*pose.m[r][0]+pose.m[r][1]*pose.m[r][1]+pose.m[r][2]*pose.m[r][2]);if(length>0.00001f)for(int c=0;c<3;++c)pose.m[r][c]/=length;}
  for(int i=0;i<1;++i){if(valid(pair.figures[i]))continue;
   float accentSize=size;float localX=xs[i],localY=height,localZ=zs[i];
   uint32_t accentType=info->mRideTypeNumber;
   if(!accentType)continue;
   sFixedRideParams params{static_cast<int>((object->mF30-1)&127),static_cast<int>((object->mF30-1)>>7),object->mRotation,nullptr};
   uint32_t handle=InstanceRide(accentType,0x123,&params,0,static_cast<int32_t>(object->mF20),nullptr,0,0,0xffffffffu,0);if(!handle)continue;
   auto* set=gRideAnimSets[handle];set->mFF8=0;
   // InstanceRide starts the create animation at its first frame; the decoration has no script to finish it.
   // Force a quick complete create pass rather than leaving only its ground patch visible.
   SetCurRideAnim(set,0,0,2,1000.0f,0);
   auto& m=set->mHeads->mHeader->mF78->mMatrix;
   for(int r=0;r<3;++r)for(int c=0;c<3;++c)m.m[r][c]=pose.m[r][c]*accentSize;
   for(int c=0;c<3;++c)m.m[3][c]=pose.m[3][c]+localX*pose.m[0][c]+localY*pose.m[1][c]+localZ*pose.m[2][c];
   SetWorldBoundingArea(set->mHeads->mHeader,set->mHeads->mHeader);
   pair.figures[i]={handle,set};
  }
 }
 for(auto i=pairs.begin();i!=pairs.end();)if(!live.count(i->first)){release(i->second);i=pairs.erase(i);}else ++i;
}
}


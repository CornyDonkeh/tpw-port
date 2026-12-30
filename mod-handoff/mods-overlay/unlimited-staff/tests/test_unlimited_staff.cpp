// GPL-3.0-or-later. Production CStaffDB::CountStaffTypes, with deterministic world iteration.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <unordered_map>
#include "mods.h"
#include "Debug.h"
#include "MainBalance.h"
#include "StaffDB.h"
#include "ThingReceivers.h"
#include "World.h"
namespace tpw::mods { void SwitchOn_unlimited_staff(Hooks&); }
CMainBalance gMainBalance;
CMainBalance::~CMainBalance() {}
void CBalanceTable::Init() {}
const BalanceDescription* CMainBalance::GetBalanceDescription(int32_t) { return nullptr; }
BalanceValue* CMainBalance::GetBalanceValuesStart() { return mValues; }
CThingArrayEntry gThingArray[kThingArraySize];
CWorld* gWorld=reinterpret_cast<CWorld*>(uintptr_t(0x1000)); // no world fields are read by iteration fakes
static std::unordered_map<const CThing*,uint16_t> next;
static uint16_t head=0;
struct ThingBytes {alignas(CThing) unsigned char bytes[sizeof(CThing)];};
static std::vector<ThingBytes> things;
void GAME_ASSERTMSG(int32_t ok,const char*,...) {if(!ok) std::abort();}
tag_IDX_TYPE<IDXTYPEUniqueNameThingId,uint16_t> CWorld::GetUsedThingHead() const {return {head};}
tag_IDX_TYPE<IDXTYPEUniqueNameThingId,uint16_t> CWorld::GetNextUsedThing(const CThing* t) const {return {next.at(t)};}
static void Check(bool value,const char* message){if(!value){std::fprintf(stderr,"FAIL: %s\n",message);std::exit(1);}}
static void Setup(const int counts[5]) {
    next.clear();std::memset(gThingArray,0,sizeof gThingArray);int total=0;for(int i=0;i<5;++i)total+=counts[i];
    things.clear();things.resize(total+1);int id=1;const uint8_t kinds[]={5,4,6,7,8};
    for(int type=0;type<5;++type)for(int n=0;n<counts[type];++n){auto* t=reinterpret_cast<CThing*>(things[id-1].bytes);t->mKind=kinds[type];gThingArray[id].mThing=t;next[t]=uint16_t(id+1);++id;}
    // A visitor in the same used list must not enter any staff count.
    auto* visitor=reinterpret_cast<CThing*>(things[id-1].bytes);visitor->mKind=1;gThingArray[id].mThing=visitor;next[visitor]=0;head=1;
}
int main(){
    alignas(CStaffDB) unsigned char storage[sizeof(CStaffDB)]{};auto* db=reinterpret_cast<CStaffDB*>(storage);
    const int caps[]={30,15,15,30,10};
    for(int i=0;i<5;++i)gMainBalance.mValues[kMainBalanceStaffMaxInPark+i].mInteger=caps[i];
    tpw::mods::Hooks off,on;tpw::mods::SwitchOn_unlimited_staff(on);Check(!off.unlimitedStaff&&on.unlimitedStaff,"optional hook defaults off");
    for(int type=0;type<5;++type)for(int delta=-1;delta<=1;++delta){
        int counts[5]={};counts[type]=caps[type]+delta;Setup(counts);
        tpw::mods::Apply(off);db->CountStaffTypes();
        for(int i=0;i<5;++i){Check(db->mPeopleInCat[i]==counts[i],"original staff counts");Check(bool(db->mStopProducing[i])==(counts[i]>=caps[i]),"original cap boundaries");}
        tpw::mods::Apply(on);db->CountStaffTypes();
        for(int i=0;i<5;++i){Check(db->mPeopleInCat[i]==counts[i],"unlimited keeps staff counts");Check(db->mStopProducing[i]==0,"all jobs keep producing candidates");}
    }
    int counts[5]={500,500,500,500,500};Setup(counts);tpw::mods::Apply(on);db->CountStaffTypes();
    for(int i=0;i<5;++i){Check(db->mPeopleInCat[i]==500,"500 per job counted");Check(db->mStopProducing[i]==0,"500 per job still hireable");}
    tpw::mods::Apply(off);db->CountStaffTypes();for(int i=0;i<5;++i)Check(db->mStopProducing[i]==1,"turning off restores caps");
    std::puts("PASS: production staff counter, all five original cap boundaries, 500 workers per job, mod off/on/off, visitor exclusion");
}

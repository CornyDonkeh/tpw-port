#include "AdmissionGuide.h"
#include "mods.h"
#include <cassert>
#include <cstdio>
namespace tpw::mods { void SwitchOn_admission_guide(Hooks&); }
int main() {
    tpw::mods::Hooks hooks; assert(!hooks.admissionGuide);
    tpw::mods::SwitchOn_admission_guide(hooks); assert(hooks.admissionGuide);
    for(unsigned points=0;points<=4096;++points) for(unsigned divisor=4;divisor<=6;++divisor) {
        auto b=admission::Calculate(points,divisor,20,.75f,1.25f,2.f);
        assert(b.ideal==20+points/divisor);
        for(unsigned price=0;price<=2*b.ideal+1;++price) {
            int original=(b.ideal<=20 && price<=20)?3:
                float(price)>=float(b.ideal)*1.25f?(float(price)>=float(b.ideal)*2.f?0:1):
                float(price)<=float(b.ideal)*.75f?2:3;
            int guide=(b.ideal<=20 && price<=20)?3:
                price>=b.refuse?0:price>=b.complain?1:price<=b.cheap?2:3;
            assert(original==guide);
        }
    }
    auto b=admission::Calculate(200,4,20,.75f,1.25f,2.f);
    assert(b.ideal==70 && b.cheap==52 && b.complain==88 && b.refuse==140);
    puts("PASS: hook off/on and 4,097 attraction scores x three rolls; every integer price boundary");
}

// GPL-3.0-or-later. Native window tree fixture: GetWindow intentionally searches direct children only.
#define main existing_patrol_tests_main
#include "test_patrol_manager.cpp"
#undef main
struct ParkAnalyser {int points=200;int GetTotalParkAttractionPoints(){return points;}};
struct GuideWorld {ParkAnalyser analyser;ParkAnalyser* GetParkAnalyser(){return &analyser;}} guideWorld;
GuideWorld* gGameWorld=&guideWorld;
struct GuideBalance {struct Value {int mInteger=0;float mFloat=0;} mValues[18];} gMainBalance;
uint32_t gEntryPriceFee=80;
namespace admission {bool Enabled(){return true;}}
#include "../tpw-port/overrides/src/game/ui/admission_guide.inc"
int main(){
    InterfaceWindow root;root.mRect={280,150,1768,900}; // nonzero gate origin reproduces the misplaced relative children
    gMainBalance.mValues[13].mInteger=4;gMainBalance.mValues[14].mInteger=20;
    gMainBalance.mValues[15].mFloat=.75f;gMainBalance.mValues[16].mFloat=1.25f;gMainBalance.mValues[17].mFloat=2.f;
    guideWorld.analyser.points=293;
    admission::Build(&root);
    auto* frame=root.GetWindow(admission::id);assert(frame);
    for(auto* row:frame->children){assert(!row->label.empty());
        assert(row->mRect.mLeft>=frame->mRect.mLeft && row->mRect.mRight<=frame->mRect.mRight);
        assert(row->mRect.mTop>=frame->mRect.mTop && row->mRect.mBottom<=frame->mRect.mBottom);
    }
    assert(frame->children.size()==11);
    assert(frame->GetWindow(admission::id+101)->label==u"$68-93");
    assert(frame->GetWindow(admission::id+102)->label==u"$0-58");
    assert(frame->GetWindow(admission::id+103)->label==u"$59-97");
    assert(frame->GetWindow(admission::id+104)->label==u"$98-155");
    assert(frame->GetWindow(admission::id+105)->label==u"$156+");
    for(int i=1;i<5;++i){assert(frame->GetWindow(admission::id+1+i)->mRect.mLeft==frame->GetWindow(admission::id+1)->mRect.mLeft);
        assert(frame->GetWindow(admission::id+101+i)->mRect.mLeft==frame->GetWindow(admission::id+101)->mRect.mLeft);}
    guideWorld.analyser.points=240;admission::Refresh(&root);assert(frame->GetWindow(admission::id+101)->label==u"$60-80");
    guideWorld.analyser.points=0;admission::Refresh(&root);
    assert(frame->GetWindow(admission::id+102)->label==u"-");
    assert(frame->GetWindow(admission::id+103)->label==u"$0-24");
    InterfaceWindow reopened;admission::Build(&reopened);assert(!reopened.GetWindow(admission::id)->GetWindow(admission::id+101)->label.empty());
    for(uint32_t points=0;points<=4096;++points) {
        auto summary=admission::Summarize(points,4,20,.75f,1.25f,2.f);
        assert(summary.idealLow==20+points/6 && summary.idealHigh==20+points/4);
        for(uint32_t price=0;price<=2*summary.idealHigh+1;++price) {
            int votes[4]={0,0,0,0};
            for(uint32_t roll=4;roll<=6;++roll){auto b=admission::Calculate(points,roll,20,.75f,1.25f,2.f);
                int outcome=(b.ideal<=20 && price<=20)?3:price>=b.refuse?0:price>=b.complain?1:price<=b.cheap?2:3;++votes[outcome];}
            auto b=summary.typical;int typical=(b.ideal<=20 && price<=20)?3:price>=b.refuse?0:price>=b.complain?1:price<=b.cheap?2:3;
            assert(votes[typical]>=2); // the middle roll is the majority outcome at every price for the original settings
        }
    }
    std::cout<<"PASS: aligned compact guide inside nonzero-origin gate, exact ideal bounds, majority bands for 4,097 scores and every integer price, zero-attraction exception and reopening\n";
}

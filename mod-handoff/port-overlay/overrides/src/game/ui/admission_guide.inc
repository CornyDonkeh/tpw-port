#include "../../../../platform/AdmissionGuide.h"
// GPL-3.0-or-later. TPW_MOD_HOOK admission_guide: display only, no simulation RNG calls.
namespace admission {
bool Enabled();
constexpr int id = 0x6e100;
static std::u16string cached[6];
std::u16string N(uint32_t n) { auto s=std::to_string(n); return {s.begin(),s.end()}; }
std::u16string Range(uint32_t lo,uint32_t hi) {
    return lo>hi?u"-":lo==hi?u"$"+N(lo):u"$"+N(lo)+u"-"+N(hi);
}
void Value(InterfaceWindow* root,int row,const std::u16string& text) {
    auto* frame=root->GetWindow(id);
    auto* w=frame?frame->GetWindow(id+101+row):nullptr;
    if(!w || cached[row]==text) return;
    cached[row]=text;
    w->SetClientDrawText(const_cast<char16_t*>(cached[row].c_str()));
}
void Refresh(InterfaceWindow* root) {
    if(!root || !root->GetWindow(id)) return;
    const uint32_t points=static_cast<uint32_t>(gGameWorld->GetParkAnalyser()->GetTotalParkAttractionPoints());
    const uint32_t offset=static_cast<uint32_t>(gMainBalance.mValues[14].mInteger);
    const auto summary=Summarize(points,static_cast<uint32_t>(gMainBalance.mValues[13].mInteger),offset,
        gMainBalance.mValues[15].mFloat,gMainBalance.mValues[16].mFloat,gMainBalance.mValues[17].mFloat);
    const auto& b=summary.typical;
    Value(root,0,Range(summary.idealLow,summary.idealHigh));
    Value(root,1,b.ideal<=offset?u"-":Range(0,b.cheap));
    Value(root,2,Range(b.ideal<=offset?0:b.cheap+1,b.complain-1));
    Value(root,3,Range(b.complain,b.refuse-1));
    Value(root,4,u"$"+N(b.refuse)+u"+");
    Value(root,5,u"Typical prices; visitors vary.");
}
void Build(InterfaceWindow* root) {
    // Gate children use absolute layout coordinates. Relative coordinates add the gate's
    // own nonzero origin a second time, pushing text outside its background.
    constexpr int left=760, top=635, right=1260, bottom=859;
    auto* frame=root->CreateObject(1,1,id,left,top,right,bottom);
    frame->SetDrawObject(DrawObjectLibrary::FindDrawObject(const_cast<char*>("!f_plain")));
    frame->setZ(static_cast<int16_t>(root->mZ+2));
    auto text=[&](int key,int l,int t,int r,int b,const char16_t* initial,bool highlight) {
        auto* w=frame->CreateObject(1,1,key,l,t,r,b);
        w->SetClientDrawObject(new InterfaceTextObjectSprite(nullptr));
        w->SetFont(GetFontTableEntry(4));
        w->SetFontJust(0,1);w->SetFontWrap(1,0);
        w->SetFontColour(highlight?255:176,highlight?220:200,highlight?64:216,255);
        w->setZ(static_cast<int16_t>(root->mZ+3));
        if(initial) w->SetClientDrawText(const_cast<char16_t*>(initial));
    };
    static const char16_t* names[]={u"Ideal:",u"Cheap:",u"Reasonable:",u"Expensive:",u"Overpriced:"};
    for(int row=0;row<5;++row) {
        cached[row].clear();const int y=top+10+row*34;
        text(id+1+row,left+20,y,left+215,y+32,names[row],row==0);
        text(id+101+row,left+235,y,right-20,y+32,nullptr,row==0);
    }
    cached[5].clear();
    text(id+106,left+20,top+180,right-20,top+214,nullptr,false);
    Refresh(root);
}
} // namespace admission

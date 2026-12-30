// GPL-3.0-or-later. Native F10 interface over the game's existing cheat action table.
namespace cheat_menu {
bool Available();bool Cheating();void SetCheating(bool);int RunAction(int);
void UpdateTargetPointer(int32_t);bool ValidTarget(Target);
constexpr int base=0x70200;
static InterfaceWindow* menu=nullptr;
static InterfaceWindow* prompt=nullptr;
static int group=0,pending=-1;
static bool eatRelease=false,f10Held=false,eatEscape=false;
static std::u16string status;
static std::vector<int> visible;
static const char16_t* descriptions[]={
 u"Loans still use the bank's normal approval rules.",
 u"Spawn buttons let you click a path. Guest cheats open closed gates first.",
 u"Placement buttons let you choose a path or ride.",
 u"Adjust the game's weather quality or restore its automatic weather.",
 u"Each built-in ticket can only be earned once.",
 u"Original strike, winning-scene and bankruptcy actions."
};
int32_t Callback(InterfaceWindow*,int32_t,int32_t,int32_t);
void Refresh();
InterfaceWindow* Text(InterfaceWindow* parent,int id,int l,int t,int r,int b,const char16_t* text,bool gold=false) {
    auto* w=parent->CreateObject(1,1,id,l,t,r,b);
    w->SetClientDrawObject(new InterfaceTextObjectSprite(nullptr));w->SetFont(GetFontTableEntry(4));
    w->SetFontJust(0,1);w->SetFontWrap(1,1);
    w->SetFontColour(gold?255:176,gold?235:200,gold?100:216,255);
    w->setZ(static_cast<int16_t>(parent->mZ+3));
    if(text) w->SetClientDrawText(const_cast<char16_t*>(text));return w;
}
InterfaceWindow* Button(int id,int l,int t,int r,int b,const char16_t* text) {
    auto* w=menu->CreateObject(2,1,id,l,t,r,b);
    MAKECOLUMNBUTTON(w,const_cast<char16_t*>(text),4,176,200,216,-1);
    static_cast<InterfaceButton*>(w)->SetTextDownColour({255,235,100,255});
    w->setZ(static_cast<int16_t>(menu->mZ+3));return w;
}
void ClosePrompt() {if(prompt){auto* old=prompt;prompt=nullptr;old->Show(0);UI_SendMessage(old,4,0,0);}}
void CancelTarget() {pending=-1;eatRelease=false;ClosePrompt();}
void Dismiss() {
    if(!menu) return;
    auto* old=menu;menu=nullptr;old->Show(0);
    UIMain_SetPanel(nullptr);UI_SendMessage(old,4,0,0);UIMain_DecideKbCapture();
}
void Reset() {CancelTarget();Dismiss();f10Held=false;eatEscape=false;}
void Refresh() {
    if(!menu) return;
    auto* mode=menu->GetWindow(base+2);
    mode->SetClientDrawText(const_cast<char16_t*>(Cheating()?u"Cheats ON - click to disable":u"Enable built-in cheats"));
    visible.clear();for(const auto& a:actions) if(a.group==group) visible.push_back(a.id);
    for(int i=0;i<6;++i) static_cast<InterfaceButton*>(menu->GetWindow(base+10+i))->SetState(i==group,1);
    for(int i=0;i<10;++i) {
        auto* button=menu->GetWindow(base+30+i);
        if(i>=int(visible.size())) {button->Show(0);continue;}
        const auto* action=Find(visible[i]);button->Show(1);button->Enable(Cheating()||group==4);
        button->SetClientDrawText(const_cast<char16_t*>(action->name));
    }
    const char16_t* note=status.empty()?(!Cheating() && group!=4?u"Enable cheats above. Cheat mode is saved with the park.":descriptions[group]):status.c_str();
    menu->GetWindow(base+3)->SetClientDrawText(const_cast<char16_t*>(note));
}
void Open() {
    if(!Enabled() || !Available()) return;
    CancelTarget();UIMain_CheckPanel();status.clear();
    menu=gUIRootWindow->CreateObject(1,1,base,450,220,1598,1190);
    menu->SetDrawObject(DrawObjectLibrary::FindDrawObject(const_cast<char*>("!frame")));
    menu->setZ(static_cast<int16_t>(gUIRootWindow->mZ+30));menu->SetCallbackFunction(Callback);
    Text(menu,base+1,480,240,1568,300,u"CHEATS  -  F10",true);
    Button(base+2,480,315,1210,375,u"Enable built-in cheats");
    Button(base+4,1230,315,1568,375,u"Close (F10 / Esc)");
    for(int i=0;i<6;++i){int x=480+(i%3)*365,y=395+(i/3)*65;Button(base+10+i,x,y,x+350,y+56,groups[i]);}
    for(int i=0;i<10;++i){int x=480+(i%2)*550,y=545+(i/2)*76;Button(base+30+i,x,y,x+530,y+65,u"-");}
    Text(menu,base+3,480,945,1568,1040,u"",false);
    Text(menu,base+5,480,1055,1568,1140,u"Placement: click a path or ride. Esc / right-click cancels.",false);
    UIMain_SetPanel(menu);menu->CaptureKb(0);Refresh();
}
void Choose(int id) {
    const auto* action=Find(id);if(!action || (!Cheating() && action->group!=4)) return;
    if(action->target!=Target::None) {
        Dismiss();pending=id;eatRelease=false;
        prompt=gUIRootWindow->CreateObject(1,1,base+80,440,70,1610,175);
        prompt->SetDrawObject(DrawObjectLibrary::FindDrawObject(const_cast<char*>("!f_plain")));
        prompt->setZ(static_cast<int16_t>(gUIRootWindow->mZ+30));
        status=std::u16string(action->name)+(action->target==Target::Ride?u": click a ride. Esc / right-click cancels.":u": click a path. Esc / right-click cancels.");
        Text(prompt,base+81,465,80,1585,165,status.c_str(),true);
        gGameWindow->CaptureKb(0);return;
    }
    // Scene transitions may replace the park's UI; close the menu first.
    if(action->group==5) Dismiss();
    const int result=RunAction(id);
    if(id==1000){
        if(result>0){std::string n=std::to_string(result);status=u"Queued ";for(char c:n)status.push_back(c);status+=u" visitors. Close this menu and let the vehicle unload; entry fees still apply.";}
        else status=u"No guests added: the visitor or entity limit is reached, or this is an online park.";
    }else status=(result?u"Ran: ":u"No change: ")+std::u16string(action->name);
    Refresh();
}
int32_t Callback(InterfaceWindow* window,int32_t message,int32_t a,int32_t b) {
    if(message==0x14) {
        if(menu==window){menu=nullptr;UIMain_SetPanel(nullptr);UIMain_DecideKbCapture();}
        return window->CallDefaultWindowHandler(message,a,b);
    }
    if(message==5){Dismiss();return 0;}
    if(message==0x100) {
        if(a==base+4) Dismiss();
        else if(a==base+2){SetCheating(!Cheating());status.clear();Refresh();}
        else if(a>=base+10 && a<base+16){group=a-base-10;status.clear();Refresh();}
        else if(a>=base+30 && a<base+40){const int index=a-base-30;if(index<int(visible.size())) Choose(visible[index]);}
        return 0;
    }
    if(message==0x1000b && (a==27 || a==0x7900 || a==0x79)){Dismiss();return 0;}
    return window->CallDefaultWindowHandler(message,a,b);
}
bool HandleKey(int32_t key,int32_t flags,bool down) {
    if(!Enabled()) return false;
    const int raw=key&65535,k=(raw&255)?raw&255:raw>>8;
    const int mods=(uint32_t(flags)>>16)&63;
    if(k==0x79 && !mods) {
        if(!down){const bool handled=f10Held;f10Held=false;return handled;}
        if(!Available()) return false;
        if(!f10Held){f10Held=true;if(menu) Dismiss();else Open();}
        return true;
    }
    if(k==27 && !mods) {
        if(!down && eatEscape){eatEscape=false;return true;}
        if(down && (menu || pending>=0)){eatEscape=true;CancelTarget();Dismiss();return true;}
    }
    return false;
}
bool ParkInput(InterfaceWindow*,int32_t message,int32_t a,int32_t b) {
    if(!Enabled()) return false;
    if(message==0x10004 && eatRelease){eatRelease=false;return true;}
    if(pending<0 || message!=0x10005) return false;
    if(a==1){CancelTarget();eatRelease=true;return true;}
    if(a!=0) return false;
    const auto* action=Find(pending);
    if(!Available() || !Cheating() || !action){CancelTarget();eatRelease=true;return true;}
    UpdateTargetPointer(b);eatRelease=true;
    if(!ValidTarget(action->target)) return true;
    const int id=pending;pending=-1;ClosePrompt();RunAction(id);return true;
}
} // namespace cheat_menu

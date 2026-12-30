// Patrol manager for Wayne's local source-port build. GPL-3.0-or-later.
// Uses the game's own column buttons, frame mesh, fonts and map surface.
void MAKECOLUMNBUTTON(InterfaceWindow*, char16_t*, int32_t, int32_t, int32_t, int32_t, int32_t);
namespace patrol {
struct Zone { int id, kind, x0, y0, x1, y1; };
struct Worker { int id, kind, zone; CStaff* staff; };
static InterfaceWindow* root = nullptr;
static InterfaceWindow* pane = nullptr;
static bool shown = false, dragging = false, editing = false, creating = false;
static int kind = 5, selectedZone = 0, selectedWorker = 0, page = 0, nextId = 1;
static int ax = 0, ay = 0, bx = 0, by = 0;
static std::vector<Zone> zones;
static std::vector<Worker> workers;
static std::u16string notice;
static bool consumedDragClick = false;
static int lastClickedWorker = 0;
static uint32_t lastStaffClick = 0;
constexpr int base = 0x6f000;
constexpr int rows = 8;
static char16_t text[32][180];
extern bool Enabled();
int32_t Callback(InterfaceWindow*, int32_t, int32_t, int32_t);
void Refresh();
std::filesystem::path MetadataPath();
void SaveMetadata() {
    const auto path=MetadataPath();if(path.empty()) return;
    std::ofstream out(path,std::ios::trunc);
    if(!out) {notice=u"Could not save zone numbers; staff assignments remain in-game.";return;}
    out<<"PATROL_MANAGER 1\n";
    for(const auto& z:zones) out<<z.id<<' '<<z.kind<<' '<<z.x0<<' '<<z.y0<<' '<<z.x1<<' '<<z.y1<<'\n';
}
void LoadMetadata() {
    const auto path=MetadataPath();if(path.empty()) return;
    std::ifstream in(path);std::string magic;int version=0;
    if(!(in>>magic>>version) || magic!="PATROL_MANAGER" || version!=1) return;
    Zone z{};std::set<int> used;
    while(zones.size()<4096 && in>>z.id>>z.kind>>z.x0>>z.y0>>z.x1>>z.y1) {
        if(z.id<1 || z.id>100000 || z.kind<4 || z.kind>7 || z.x0<1 || z.y0<1 || z.x1>126 || z.y1>126 || z.x0>z.x1 || z.y0>z.y1 || !used.insert(z.id).second) continue;
        zones.push_back(z);nextId=std::max(nextId,z.id+1);
    }
}
std::u16string Number(int n) { auto s = std::to_string(n); return std::u16string(s.begin(), s.end()); }
Zone* Current() { for (auto& z : zones) if (z.id == selectedZone && z.kind == kind) return &z; return nullptr; }
Worker* Selected() { for (auto& w : workers) if (w.id == selectedWorker && w.kind == kind) return &w; return nullptr; }
std::vector<Worker*> Filtered() { std::vector<Worker*> out; for (auto& w : workers) if(w.kind == kind) out.push_back(&w); return out; }
std::vector<Zone*> Areas() { std::vector<Zone*> out; for(auto& z : zones) if(z.kind == kind) out.push_back(&z); return out; }
int Count(int zone) { int n=0; for(auto& w:workers) if(w.zone == zone) ++n; return n; }
void Set(Worker& w, Zone* z) {
    if(w.kind == 8) return; // Researchers work at HQ and have no walking patrol.
    if(z) {
        decltype(w.staff->mPatrolRegionBL) lo{}, hi{};
        lo.mIndex = static_cast<uint16_t>(z->x0 + z->y0 * 128 + 1);
        hi.mIndex = static_cast<uint16_t>(z->x1 + z->y1 * 128 + 1);
        w.staff->SetPatrolArea(lo, hi);
        w.zone = z->id;
    } else { w.staff->CancelPatrolArea(); w.zone=0; }
}
void Scan() {
    workers.clear(); zones.clear(); nextId=1;LoadMetadata();
    for(int id=1; id<kThingArraySize; ++id) {
        auto* thing = gThingArray[id].mThing;
        if(!thing) continue;
        int k = static_cast<const uint8_t*>(thing)[2];
        if(k<4 || k>7) continue;
        auto* staff = static_cast<CStaff*>(thing);
        Worker worker{id,k,0,staff};
        if(k != 8 && staff->HasPatrolArea()) {
            const unsigned a=staff->mPatrolRegionBL.mIndex-1, b=staff->mPatrolRegionTR.mIndex-1;
            Zone z{0,k,int(a&127),int(a>>7),int(b&127),int(b>>7)};
            if(z.x0<=z.x1 && z.y0<=z.y1 && z.x1<128 && z.y1<128) {
                for(auto& old:zones) if(old.kind==k && old.x0==z.x0 && old.y0==z.y0 && old.x1==z.x1 && old.y1==z.y1) worker.zone=old.id;
                if(!worker.zone) { z.id=nextId++; zones.push_back(z); worker.zone=z.id; }
            }
        }
        workers.push_back(worker);
    }
}
void Label(int id, const std::u16string& value) {
    int slot=id-base;
    if(slot<0 || slot>=32 || !pane) return;
    const size_t n=std::min(value.size(),size_t(179));
    std::copy_n(value.data(),n,text[slot]); text[slot][n]=0;
    if(auto* w=pane->GetWindow(id)) w->SetClientDrawText(text[slot]);
}
InterfaceWindow* Button(InterfaceWindow* parent,int id,int l,int t,int r,int b,const char16_t* label) {
    auto* w=parent->CreateObject(2,parent==pane?0x401:1,id,l,t,r,b);
    MAKECOLUMNBUTTON(w,const_cast<char16_t*>(label),4,0xb0,0xc8,0xd8,-1);
    static_cast<InterfaceButton*>(w)->SetTextDownColour({0xff,0xf0,0x40,0xff});
    w->setZ(static_cast<int16_t>(parent->mZ+3));
    return w;
}
InterfaceWindow* Caption(int id,int l,int t,int r,int b,const char16_t* label) {
    auto* w=pane->CreateObject(1,0x401,id,l,t,r,b);
    w->SetClientDrawObject(new InterfaceTextObjectSprite(nullptr));
    w->SetFont(GetFontTableEntry(4));
    w->SetFontJust(1,1);w->SetFontWrap(0,0);
    w->SetFontColour(176,200,216,255);
    w->setZ(static_cast<int16_t>(pane->mZ+3));
    w->SetClientDrawText(const_cast<char16_t*>(label));return w;
}
void Refresh() {
    if(!pane) return;
    auto list=Filtered(); auto areas=Areas();
    if(!creating && !Current()) selectedZone=areas.empty()?0:areas.front()->id;
    if(!Selected()) selectedWorker=list.empty()?0:list.front()->id;
    page=std::clamp(page,0,std::max(0,(int(list.size())-1)/rows));
    Label(base+1,kind==5?u"JANITORS":kind==4?u"MECHANICS":kind==6?u"SECURITY":u"ENTERTAINERS");
    for(int i=0;i<rows;++i) {
        int index=page*rows+i;
        auto* button=static_cast<InterfaceButton*>(pane->GetWindow(base+10+i));
        if(index>=int(list.size())) { Label(base+10+i,u"-"); button->Show(0); continue; }
        auto& w=*list[index];
        std::u16string name=w.staff->GetName();
        if(name.size()>23) name=name.substr(0,22)+u".";
        Label(base+10+i,name+u"   "+(w.zone?u"#"+Number(w.zone):u"Free roam"));
        button->Show(1); button->Enable(1); button->SetState(w.id==selectedWorker,1);
    }
    auto* z=Current();
    Label(base+4,z?u"ZONE #"+Number(z->id)+u"   "+Number(Count(z->id))+u" staff":u"No patrol zones");
    Label(base+5,Number(list.empty()?0:page*rows+1)+u"-"+Number(std::min(int(list.size()),(page+1)*rows))+u" / "+Number(int(list.size())));
    Label(base+6,u"Tab/Shift+Tab: cycle | Double-click: info");

}
void MakePane() {
    pane=root->CreateObject(1,1,base+30,100,185,665,1255);
    pane->SetDrawObject(DrawObjectLibrary::FindDrawObject(const_cast<char*>("!frame")));
    pane->setZ(static_cast<int16_t>(root->mZ+15));
    pane->SetCallbackFunction(Callback);
    Caption(base+1,25,25,535,88,u"JANITORS");
    Button(pane,base+2,25,95,270,150,u"< Staff type");
    Button(pane,base+3,285,95,535,150,u"Staff type >");
    Caption(base+4,25,165,535,225,u"No patrol zones");
    Button(pane,base+7,25,230,270,285,u"< Zone");
    Button(pane,base+8,285,230,535,285,u"Zone >");
    for(int i=0;i<rows;++i) Button(pane,base+10+i,25,300+i*57,535,353+i*57,u"-");
    Button(pane,base+9,25,765,155,815,u"< Staff");
    Caption(base+5,160,765,400,815,u"Staff");
    Button(pane,base+18,405,765,535,815,u"Staff >");
    Button(pane,base+20,25,830,270,890,u"(N)ew zone");
    Button(pane,base+21,285,830,535,890,u"Redraw zone");
    Button(pane,base+22,25,895,270,955,u"(A)ssign staff");
    Button(pane,base+23,285,895,535,955,u"Free roam");
    Button(pane,base+24,25,960,270,1020,u"Delete zone");
    Button(pane,base+25,285,960,535,1020,u"Close list");
    Caption(base+6,25,1025,535,1060,u"Tab/Shift+Tab: cycle | Double-click: info");
    // Action notices use the map's existing bottom title field.
    Refresh();
}
void Open(InterfaceWindow* window) {
    if(!Enabled()) return;
    root=window; pane=nullptr; shown=false; dragging=false; editing=false; notice.clear();creating=false;
    const int filter=Field<int32_t>(&gUI2DMap,0x1c);
    kind=filter==1?4:filter==2?5:filter==3?7:filter==4?6:5;
    Scan(); selectedZone=0; selectedWorker=0; page=0;lastClickedWorker=0;
    Button(root,base,105,95,480,163,u"Patrol manager");
}
void Close() { if(root) SaveMetadata();root=nullptr; pane=nullptr; shown=false; dragging=false; editing=false; workers.clear(); zones.clear(); }
void ShowNotice() {
    if(root) if(auto* title=root->GetWindow(0x991)) {
        const auto s=notice.empty()?(shown?u"Choose staff and a numbered patrol zone.":u""):notice;
        // SetText copies into the text object's own formatter.
        title->SetClientDrawText(const_cast<char16_t*>(s.c_str()));
    }
}
void CycleWorker(bool backwards) {
    lastClickedWorker=0;
    auto list=Filtered();if(list.empty()) return;
    int index=-1;for(int i=0;i<int(list.size());++i) if(list[i]->id==selectedWorker) {index=i;break;}
    index=index<0?(backwards?int(list.size())-1:0):(index+(backwards?int(list.size())-1:1))%int(list.size());
    selectedWorker=list[index]->id;page=index/rows;
    notice.clear();Refresh();gUI2DMap.UpdateMap();ShowNotice();
}
bool Panel(InterfaceWindow*,int32_t msg,int32_t a,int32_t b) {
    if(!Enabled()) return false;
    if(msg==-1) return shown;
    if(shown && (msg==0x1000a || msg==0x1000b)) {
        const int modifiers=(uint32_t(b)>>16)&0xff;
        const int raw=a&0xffff, key=(raw&255)?raw&255:raw>>8;
        if((modifiers&0x3c)==0 && (key=='A' || key=='a' || key=='N' || key=='n' || key==9)) {
            if(msg==0x1000a) {
                lastClickedWorker=0;
                if(key==9) CycleWorker((modifiers&3)!=0);
                else Callback(pane,0x100,base+((key=='A'||key=='a')?22:20),0);
            }
            return true;
        }
    }
    if(shown && msg==0x1000b && a==0x1b && editing) { editing=false;dragging=false;creating=false;notice=u"Drawing cancelled.";gUI2DMap.UpdateMap();ShowNotice();return true; }
    if(msg==0x100 && a==base) {
        shown=!shown; dragging=false; editing=false; creating=false; notice.clear();
        if(shown && !pane) MakePane();
        if(pane) pane->Show(shown?1:0);
        if(auto* toggle=root->GetWindow(base)) toggle->Show(shown?0:1);
        root->CaptureKb(0);
        gUI2DMap.UpdateMap(); ShowNotice(); return true;
    }
    if(msg==0x101 && shown) { // Follow the original map's job filters.
        int k=a==0x98f?5:a==0x98e?4:a==0x98c?7:a==0x98d?6:0;
        if(k) {kind=k; selectedZone=0;selectedWorker=0;page=0;notice.clear();Refresh();}
    }
    return false;
}
int32_t Callback(InterfaceWindow* window,int32_t msg,int32_t a,int32_t b) {
    if((msg==0x1000a || msg==0x1000b) && Panel(window,msg,a,b)) return 0;
    if(msg!=0x100) return window->CallDefaultWindowHandler(msg,a,b);
    notice.clear(); auto list=Filtered();
    if(a<base+10 || a>=base+10+rows) lastClickedWorker=0;
    if(a==base+2 || a==base+3 || a==base+1) {
        const int types[]={5,4,6,7}; int index=0;while(index<4 && types[index]!=kind) ++index;
        kind=types[(index+(a==base+2?3:1))%4];page=0;selectedZone=0;selectedWorker=0;editing=false;dragging=false;creating=false;
    } else if(a==base+7 || a==base+8 || a==base+4) {
        auto areas=Areas(); if(!areas.empty()) {int index=0;while(index<int(areas.size()) && areas[index]->id!=selectedZone) ++index; selectedZone=areas[(index+(a==base+7?int(areas.size())-1:1))%areas.size()]->id;}
    } else if(a>=base+10 && a<base+10+rows) {
        int index=page*rows+a-base-10;
        if(index<int(list.size())) {
            auto* worker=list[index];selectedWorker=worker->id;
            const uint32_t now=IveGotTicks();
            if(lastClickedWorker==worker->id && now-lastStaffClick<static_cast<uint32_t>(std::max(0,gUIDoubleClickTime))) {
                auto* staff=worker->staff;lastClickedWorker=0;SaveMetadata();
                UI_SendMessage(root,4,0,0);
                UIMain_GotoStatusPanelForThing(staff);
                return 0;
            }
            lastClickedWorker=worker->id;lastStaffClick=now;
        }
    } else if(a==base+9) --page;
    else if(a==base+18) ++page;
    else if(a==base+20 || a==base+21) {
        if(kind==8) notice=u"Researchers work at HQ; no patrol.";
        else if(a==base+21 && !Current()) notice=u"Choose a zone to redraw.";
        else {editing=true;dragging=false;creating=(a==base+20);if(creating) selectedZone=0;notice=u"Drag on the map. Right-click cancels.";}
    } else if(a==base+22) {
        if(auto* w=Selected()) {if(auto* z=Current()) {Set(*w,z);notice=u"Worker assigned to zone #"+Number(z->id);} else notice=u"Create or choose a zone first.";}
    } else if(a==base+23) {if(auto* w=Selected()) {Set(*w,nullptr);notice=u"Worker now roams freely.";}}
    else if(a==base+24) {if(auto* z=Current()) {int id=z->id;for(auto& w:workers) if(w.zone==id) Set(w,nullptr);zones.erase(std::remove_if(zones.begin(),zones.end(),[&](const Zone& v){return v.id==id;}),zones.end());selectedZone=0;notice=u"Zone removed; its staff roam freely.";}}
    else if(a==base+25) {shown=false;editing=false;dragging=false;creating=false;pane->Show(0);if(auto* toggle=root->GetWindow(base)) toggle->Show(1);}
    if(root) root->CaptureKb(0);
    SaveMetadata();Refresh();gUI2DMap.UpdateMap();ShowNotice();return 0;
}
std::pair<int,int> Point(CUI2DMap* map) {
    const int ux=gPortWideMap?gUIUnitWidth:2048, uy=gPortWideMap?gUIUnitHeight:1536;
    const float sw=static_cast<float>(gScreenWidth), sh=static_cast<float>(gScreenHeight);
    const float zoom=Field<float>(map,0x5c)*MapPixels();
    const int mw=Field<int32_t>(map,0x24), mh=Field<int32_t>(map,0x28);
    const float x=Field<float>(map,0x54)+(Field<int32_t>(map,0x10)*sw/ux-sw*0.5f)/(zoom*(480.0f/mw));
    const float y=Field<float>(map,0x58)+((uy-Field<int32_t>(map,0x14))*sh/uy-sh*0.5f)/(zoom*(425.0f/mh));
    return {std::clamp(int(std::floor(x)),1,std::min(126,mw-2)), std::clamp(int(std::floor(y)),1,std::min(126,mh-2))};
}
bool MapInput(CUI2DMap* map,int32_t msg,int32_t a,int32_t) {
    if(!Enabled() || !shown) return false;
    if(msg==0x10001 || msg==0x10003) {
        Field<int32_t>(map,0x10)=int(uint32_t(a)>>16);Field<int32_t>(map,0x14)=int(uint32_t(a)&65535);
        if(dragging) {auto p=Point(map);bx=p.first;by=p.second;map->UpdateMap();}
        ShowNotice();return true;
    }
    if((msg==0x10005 || msg==0x10006) && a==1 && editing) {editing=false;dragging=false;creating=false;notice=u"Drawing cancelled.";map->UpdateMap();ShowNotice();return true;}
    if(msg==0x10005 && a==0) consumedDragClick=false;
    if(msg==0x10005 && a==0 && editing) {auto p=Point(map);ax=bx=p.first;ay=by=p.second;dragging=true;map->UpdateMap();return true;}
    if(msg==0x10004 && a==0 && dragging) {
        auto p=Point(map);bx=p.first;by=p.second;
        int x0=std::min(ax,bx),y0=std::min(ay,by),x1=std::max(ax,bx),y1=std::max(ay,by);
        if(LLCC_IsPatrolAreaLegal(x0,y0,x1,y1)) {
            auto* z=creating?nullptr:Current();
            if(!z) {zones.push_back({nextId++,kind,x0,y0,x1,y1});selectedZone=zones.back().id;z=&zones.back();}
            else {z->x0=x0;z->y0=y0;z->x1=x1;z->y1=y1;for(auto& w:workers) if(w.zone==z->id) Set(w,z);}
            notice=u"Zone #"+Number(selectedZone)+u" ready. Select staff, then Assign.";
        } else notice=u"No accessible park land in that area.";
        dragging=false;editing=false;creating=false;consumedDragClick=true;SaveMetadata();Refresh();map->UpdateMap();ShowNotice();return true;
    }
    if(msg==0x10006 && a==0 && consumedDragClick) {consumedDragClick=false;return true;}
    if(msg==0x10006 && a==0) { // Select overlapping areas in turn on repeated clicks.
        auto p=Point(map); std::vector<int> hit;
        for(auto& z:zones) if(z.kind==kind && p.first>=z.x0 && p.first<=z.x1 && p.second>=z.y0 && p.second<=z.y1) hit.push_back(z.id);
        if(!hit.empty()) {auto it=std::find(hit.begin(),hit.end(),selectedZone);selectedZone=(it==hit.end() || ++it==hit.end())?hit.front():*it;}
        Refresh();map->UpdateMap();ShowNotice();return true;
    }
    return false;
}
void Draw(CUI2DMap* map,bfl::draw::CDraw& draw) {
    if(!Enabled() || !shown) return;
    auto* ctx=UI2DMapDrawOps(draw.mRenderContext);if(!ctx) return;
    int px=int(480.0f/Field<int32_t>(map,0x24)),py=int(425.0f/Field<int32_t>(map,0x28));
    auto rect=[&](int x0,int y0,int x1,int y1,int id,bool active) {
        int r[4]={15+px*x0,42+py*y0,15+px*(x1+1),42+py*(y1+1)};
        static const uint8_t palette[6][3]={{75,145,255},{255,195,65},{210,105,235},{75,220,205},{245,125,85},{145,210,90}};
        auto& rgb=palette[(std::max(1,id)-1)%6];bfl::draw::CColour c{};c.mRed=active?255:rgb[0];c.mGreen=active?245:rgb[1];c.mBlue=active?130:rgb[2];c.mAlpha=255;
        ctx->Slot24(&draw.mViewPort,&draw.mClipRect,12,r,&c);
        // Compact 3x5 digits use the same low-resolution map surface as the paths.
        static const char* digits[10]={"111101101101111","010110010010111","111001111100111","111001111001111","101101111001001","111100111001111","111100111101111","111001001001001","111101111101111","111101111001111"};
        int at=r[0]+2;
        for(char ch:std::to_string(id)) {
            int bg[4]={at-1,r[1]+1,at+4,r[1]+8};bfl::draw::CColour black{};black.mAlpha=255;
            ctx->Slot28(&draw.mViewPort,&draw.mClipRect,8,bg,&black);
            for(int y=0;y<5;++y) for(int x=0;x<3;++x) if(digits[ch-'0'][y*3+x]=='1') {
                int dot[4]={at+x,r[1]+2+y,at+x+1,r[1]+3+y};ctx->Slot28(&draw.mViewPort,&draw.mClipRect,8,dot,&c);
            }
            at+=5;
        }
        // A second inner outline makes the current zone clear without covering paths.
        if(active && r[2]-r[0]>3 && r[3]-r[1]>3) {++r[0];++r[1];--r[2];--r[3];ctx->Slot24(&draw.mViewPort,&draw.mClipRect,12,r,&c);}
    };
    for(auto& z:zones) if(z.kind==kind) rect(z.x0,z.y0,z.x1,z.y1,z.id,z.id==selectedZone);
    if(dragging) rect(std::min(ax,bx),std::min(ay,by),std::max(ax,bx),std::max(ay,by),nextId,true);
}
} // namespace patrol

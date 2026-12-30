// Optional obelisk transport. GPL-3.0-or-later.
#pragma once
#include <cstdint>
class CPerson; class CObject; class ShopStatusPanel; class CMapCell;
namespace teleport_pad {
bool Enabled(); bool IsPad(uint16_t);
uint16_t Destination(const CObject*); int Excitement(const CObject*);
bool Accepts(const CPerson*,const CObject*); bool Exit(CPerson*,CObject*);
bool Open(void*); bool Input(int,int,int,uint16_t); void Draw();
void SetExcitement(CObject*,int);
void ConfigurePanel(ShopStatusPanel*);
bool PanelMessage(ShopStatusPanel*,int,int,int);
bool NaturalGround(const CMapCell*);
void RefreshFootprint(CObject*,bool force=false);
void RefreshLoadedFootprints();
}

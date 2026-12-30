// Optional pinned guest statistics, drawn only on the presented copy. GPL-3.0-or-later.
#include "mods.h"
#include "GuestInspector.h"
#include "ThingReceivers.h"
#include "World.h"
#include "TPCamera.h"
#include "platform.h"
#include "platform/opengl.h"
#include "gdi_text.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <vector>
namespace tpw::mods {void SwitchOn_guest_inspector(Hooks& h){h.guestInspector=true;}}
namespace guest_inspector {
namespace {
CWorld* park=nullptr;CThing* expected=nullptr;uint16_t id=0;uint32_t arrival=0;
bool cameraFollow=true;
GLuint texture=0;uint32_t painted=~0u;std::unique_ptr<tpw::gdi_text::Font> font;
constexpr int W=310,H=286;
template<class T>T Read(const void* p,int offset){T out;std::memcpy(&out,static_cast<const uint8_t*>(p)+offset,sizeof out);return out;}
int Meter(int offset){float v=Read<float>(expected,offset);return std::isfinite(v)?std::clamp(static_cast<int>(v),0,100):0;}
void Quad(float x,float y,float w,float h){glBegin(GL_QUADS);glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();}
}
bool Pin(CThing* person,bool followCamera){
 if(!Enabled()||!gWorld||!person||person->mKind!=1||person->mDead)return false;
 if(expected==person&&park==gWorld){expected=nullptr;return true;}
 park=gWorld;expected=person;id=person->GetThingId().mIndex;arrival=Read<uint32_t>(person,0x1d4);painted=~0u;cameraFollow=followCamera;
 return true;
}
void FollowCamera(){
 if(!Enabled()||!cameraFollow||!expected||!gWorld||gWorld!=park||!id||gThingArray[id].mThing!=expected)return;
 if(expected->mDead||expected->mKind!=1||Read<uint32_t>(expected,0x1d4)!=arrival)return;
 if(gFirstPersonFlags&0x16u)return;
 float x,y,z;uint32_t stamp;
 reinterpret_cast<CPeep*>(expected)->GetInterpolatedPeepPosition(1.0f,1,x,y,z,stamp);
 if(std::isfinite(x)&&std::isfinite(z))SetCameraPOI(&x,&z,nullptr,nullptr,nullptr);
}
void Draw(){
 if(!Enabled()||!expected)return;
 // An ID may be reused after a visitor leaves. Never retain a dangling guest pointer or follow its replacement.
 if(!gWorld||gWorld!=park||!id||gThingArray[id].mThing!=expected){expected=nullptr;return;}
 if(expected->mDead||expected->mKind!=1||Read<uint32_t>(expected,0x1d4)!=arrival){expected=nullptr;return;}
 tpw::CursorPlace place;if(!tpw::CursorPlacement(place))return;
 float scale=std::max(0.75f,std::min(place.surfaceWide/1024.0f,place.surfaceHigh/768.0f));
 float x=place.surfaceWide-W*scale-16*scale,y=place.surfaceHigh-H*scale-45*scale;
 glPushAttrib(GL_ALL_ATTRIB_BITS);glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();
 glOrtho(0,place.surfaceWide,place.surfaceHigh,0,-1,1);glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
 glViewport(0,0,place.surfaceWide,place.surfaceHigh);glDisable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDisable(GL_FOG);glDisable(GL_ALPHA_TEST);glDisable(GL_LIGHTING);glDepthMask(0);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDisable(GL_TEXTURE_2D);
 glColor4f(0.02f,0.06f,0.12f,0.94f);Quad(x,y,W*scale,H*scale);
 glColor4f(0.3f,0.86f,0.77f,1);Quad(x,y,W*scale,3*scale);
 if(painted!=gWorld->mTurn||!texture){
  if(!font){tpw::gdi_text::Style style;style.face="Arial";style.height=16;font=tpw::gdi_text::Font::Create(style);}
  std::vector<uint8_t> ink(W*H,0),rgba(W*H*4,255);
  auto line=[&](int row,const std::string& text){if(font)font->Draw(ink.data(),W,H,12,25+row*21,1,text.c_str(),static_cast<int>(text.size()));};
  char text[100];std::snprintf(text,sizeof text,"FOLLOWING GUEST #%u",id);line(0,text);
  std::snprintf(text,sizeof text,"Cash: $%u     State: %d",Read<uint32_t>(expected,0x1a0),Read<int32_t>(expected,0x220));line(1,text);
  int seconds=std::max(0,Read<int32_t>(expected,0x1bc));std::snprintf(text,sizeof text,"Time remaining: %d:%02d",seconds/60,seconds%60);line(2,text);
  const char* labels[]={"Happiness (higher is better)","Thirst","Hunger","Toilet need","Nausea","Garbage","Fatigue"};
  const int offsets[]={0x19c,0x1a4,0x1a8,0x1ac,0x1b0,0x1b4,0x1b8};
  for(int i=0;i<7;++i){std::snprintf(text,sizeof text,"%s: %d/100",labels[i],Meter(offsets[i]));line(3+i,text);}
  line(10,"Needs: lower is better");line(11,"Ctrl-click same guest to close");
  for(size_t i=0;i<ink.size();++i)rgba[i*4+3]=ink[i];
  if(!texture)glGenTextures(1,&texture);glBindTexture(GL_TEXTURE_2D,texture);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glPixelStorei(GL_UNPACK_ALIGNMENT,1);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,W,H,0,GL_RGBA,GL_UNSIGNED_BYTE,rgba.data());painted=gWorld->mTurn;
 }
 glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,texture);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);glColor4f(1,1,1,1);
 glBegin(GL_QUADS);glTexCoord2f(0,0);glVertex2f(x,y);glTexCoord2f(1,0);glVertex2f(x+W*scale,y);glTexCoord2f(1,1);glVertex2f(x+W*scale,y+H*scale);glTexCoord2f(0,1);glVertex2f(x,y+H*scale);glEnd();
 glMatrixMode(GL_MODELVIEW);glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glPopAttrib();
}
}

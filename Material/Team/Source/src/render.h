#pragma once
#include "game.h"
#include <vector>
namespace sf {
struct Renderer {
 std::vector<uint32_t> pixels,uiPixels,presentationWorld;int width=ScreenW,height=ScreenH;bool isUi=false;Language language=Language::Chinese;Renderer();Renderer(int w,int h):pixels(w*h),width(w),height(h),isUi(true){}
 std::vector<uint32_t> farBank,previousPlace;
 uint32_t lastPassage=0;
 bool hasPlace=false;
 void cross(const Game&);
 void render(const Game& g);void characterAtlas(const Game& g);
 void beginUi();void endUi();void blendAt(size_t index,uint32_t color,float alpha);
 std::string localized(const std::string&s)const{return translate(s,language);}
 void clear(uint32_t c);void pixel(int x,int y,uint32_t c);void rect(int x,int y,int w,int h,uint32_t c);void line(int x0,int y0,int x1,int y1,uint32_t c);void circle(int x,int y,int r,uint32_t c);void blend(int x,int y,int w,int h,uint32_t c,float a);void glow(int x,int y,int radius,uint32_t c,float strength=0.4f);
 void text(int x,int y,const std::string& s,uint32_t c=0xffffff,int scale=1);int textWidth(const std::string&s,int scale=1)const;void centered(int y,const std::string&s,uint32_t c=0xffffff,int scale=1);
 void background(const Game&g);void world(const Game&g);void actors(const Game&g);void hud(const Game&g);void overlay(const Game&g);void mapOverlay(const Game&g);void questOverlay(const Game&g);void playerSprite(int x,int y,Body b,int facing,float t,bool moving,bool spirit,const Game* pose=nullptr);void enemySprite(int x,int y,const Enemy&e,float t,bool shade=false);void panel(int x,int y,int w,int h,const std::string& title="");
};
}

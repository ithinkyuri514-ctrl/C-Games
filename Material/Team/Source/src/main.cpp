#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include "test_saves.h"
#include <windows.h>
#include <shellapi.h>
#include <imm.h>
#include "game.h"
#include "render.h"
#include "audio.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <thread>
#include <vector>

namespace {
struct InstanceLock {
 HANDLE handle=nullptr;bool exists=false;
 InstanceLock(){handle=CreateMutexW(nullptr,FALSE,L"Local\\SoulforgeGameWindow");if(!handle)throw std::runtime_error("Could not acquire the Soulforge application lock.");exists=GetLastError()==ERROR_ALREADY_EXISTS;}
 ~InstanceLock(){if(handle)CloseHandle(handle);}
};
POINT pointerToUi(POINT point,RECT viewport){
 if(viewport.right<=viewport.left||viewport.bottom<=viewport.top)return{-1,-1};
 return{(point.x-viewport.left)*sf::UiW/(viewport.right-viewport.left),(point.y-viewport.top)*sf::UiH/(viewport.bottom-viewport.top)};
}
struct Display {
 HWND window=nullptr; sf::Renderer* renderer=nullptr; bool running=true,fullscreen=false;
 HDC backDC=nullptr;HBITMAP backBitmap=nullptr;HGDIOBJ originalBitmap=nullptr;int backWidth=0,backHeight=0;
 HDC uiDC=nullptr;HBITMAP uiBitmap=nullptr;HGDIOBJ originalUiBitmap=nullptr;uint32_t* uiBits=nullptr;
 std::array<bool,256> keyPressed{},inputDown{};bool leftClick=false,rightClick=false,leftDown=false,rightDown=false,ignoreReturn=false;POINT clickPosition{};
 WINDOWPLACEMENT placement{};
 ~Display(){releaseBackbuffer();releaseUiBuffer();}
 void resetInput(){keyPressed.fill(false);inputDown.fill(false);leftClick=rightClick=leftDown=rightDown=ignoreReturn=false;}
 bool latchKey(WPARAM key,LPARAM flags){
  if(key>=inputDown.size())return false;
  const bool repeated=inputDown[key]||(flags&(1L<<30));inputDown[key]=true;
  if(repeated)return false;
  keyPressed[key]=true;return true;
 }
 void releaseUiBuffer(){
  if(uiDC&&originalUiBitmap)SelectObject(uiDC,originalUiBitmap);
  if(uiBitmap)DeleteObject(uiBitmap);
  if(uiDC)DeleteDC(uiDC);
  uiDC=nullptr;uiBitmap=nullptr;originalUiBitmap=nullptr;uiBits=nullptr;
 }
 bool ensureUiBuffer(HDC target){
  if(uiDC&&uiBitmap&&uiBits)return true;
  releaseUiBuffer();uiDC=CreateCompatibleDC(target);if(!uiDC)return false;
  BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=sf::UiW;info.bmiHeader.biHeight=-sf::UiH;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;
  void* bits=nullptr;uiBitmap=CreateDIBSection(target,&info,DIB_RGB_COLORS,&bits,nullptr,0);
  if(!uiBitmap||!bits){releaseUiBuffer();return false;}
  originalUiBitmap=SelectObject(uiDC,uiBitmap);uiBits=static_cast<uint32_t*>(bits);return true;
 }
 void releaseBackbuffer(){
  if(backDC&&originalBitmap)SelectObject(backDC,originalBitmap);
  if(backBitmap)DeleteObject(backBitmap);
  if(backDC)DeleteDC(backDC);
  backDC=nullptr;backBitmap=nullptr;originalBitmap=nullptr;backWidth=backHeight=0;
 }
 bool ensureBackbuffer(HDC target,int width,int height){
  if(backDC&&backBitmap&&width==backWidth&&height==backHeight)return true;
  releaseBackbuffer();if(width<=0||height<=0)return false;
  backDC=CreateCompatibleDC(target);if(!backDC)return false;
  backBitmap=CreateCompatibleBitmap(target,width,height);
  if(!backBitmap){releaseBackbuffer();return false;}
  originalBitmap=SelectObject(backDC,backBitmap);backWidth=width;backHeight=height;return true;
 }
 RECT view()const {
  RECT r{};GetClientRect(window,&r);int w=r.right,h=r.bottom;
  if(w*sf::ScreenH>h*sf::ScreenW){w=h*sf::ScreenW/sf::ScreenH;}else{h=w*sf::ScreenH/sf::ScreenW;}
  int x=(r.right-w)/2,y=(r.bottom-h)/2;return{x,y,x+w,y+h};
 }
 void present(HDC dc) {
  RECT client{};GetClientRect(window,&client);
  if(!renderer||!ensureBackbuffer(dc,int(client.right),int(client.bottom)))return;
  // Compose the entire frame off screen. Clearing the visible HDC before drawing
  // exposes a black frame and visibly flickers even though the pixel renderer is buffered.
  FillRect(backDC,&client,static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
  BITMAPINFO bi{};bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);bi.bmiHeader.biWidth=sf::ScreenW;
  bi.bmiHeader.biHeight=-sf::ScreenH;bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;bi.bmiHeader.biCompression=BI_RGB;
  RECT v=view();SetStretchBltMode(backDC,COLORONCOLOR);
  const auto& world=renderer->presentationWorld.size()==size_t(sf::ScreenW*sf::ScreenH)?renderer->presentationWorld:renderer->pixels;
  StretchDIBits(backDC,v.left,v.top,v.right-v.left,v.bottom-v.top,0,0,sf::ScreenW,sf::ScreenH,world.data(),&bi,DIB_RGB_COLORS,SRCCOPY);
  // UI is scaled once from its native 640x360 layout directly to the client.
  // The world retains finer 960x540 pixels without resampling the UI twice.
  if(renderer->uiPixels.size()==size_t(sf::UiW*sf::UiH)&&ensureUiBuffer(dc)){
   for(size_t i=0;i<renderer->uiPixels.size();++i){
    const uint32_t color=renderer->uiPixels[i],a=color>>24;
    if(a==0){uiBits[i]=0;continue;}if(a==255){uiBits[i]=color;continue;}
    const uint32_t r=(((color>>16)&255)*a+127)/255,g=(((color>>8)&255)*a+127)/255,b=((color&255)*a+127)/255;
    uiBits[i]=(a<<24)|(r<<16)|(g<<8)|b;
   }
   const BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};
   AlphaBlend(backDC,v.left,v.top,v.right-v.left,v.bottom-v.top,uiDC,0,0,sf::UiW,sf::UiH,blend);
  }
  BitBlt(dc,0,0,client.right,client.bottom,backDC,0,0,SRCCOPY);
 }
 void toggleFullscreen(){
  if(!fullscreen){
   placement.length=sizeof(placement);GetWindowPlacement(window,&placement);MONITORINFO mi{};mi.cbSize=sizeof(mi);
   GetMonitorInfoW(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST),&mi);
   SetWindowLongPtrW(window,GWL_STYLE,WS_POPUP|WS_VISIBLE);
   SetWindowPos(window,HWND_TOP,mi.rcMonitor.left,mi.rcMonitor.top,mi.rcMonitor.right-mi.rcMonitor.left,mi.rcMonitor.bottom-mi.rcMonitor.top,SWP_FRAMECHANGED|SWP_NOOWNERZORDER);
  }else{
   SetWindowLongPtrW(window,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);SetWindowPlacement(window,&placement);
   SetWindowPos(window,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOOWNERZORDER|SWP_FRAMECHANGED);
  }fullscreen=!fullscreen;
 }
};
LRESULT CALLBACK windowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 Display* d=reinterpret_cast<Display*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
 if(msg==WM_NCCREATE){auto cs=reinterpret_cast<CREATESTRUCTW*>(lp);d=static_cast<Display*>(cs->lpCreateParams);d->window=hwnd;SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(d));}
 if(!d)return DefWindowProcW(hwnd,msg,wp,lp);
 switch(msg){
 case WM_CREATE:ImmAssociateContext(hwnd,nullptr);return 0;
 case WM_CLOSE:d->running=false;return 0;
 case WM_DESTROY:d->running=false;PostQuitMessage(0);return 0;
 case WM_ERASEBKGND:return 1;
 case WM_KILLFOCUS:if(GetCapture()==hwnd)ReleaseCapture();d->resetInput();return 0;
 case WM_LBUTTONDOWN:if(d->leftDown)return 0;SetFocus(hwnd);d->leftDown=true;d->leftClick=true;d->clickPosition={short(LOWORD(lp)),short(HIWORD(lp))};if(IsWindowVisible(hwnd))SetCapture(hwnd);return 0;
 case WM_RBUTTONDOWN:if(d->rightDown)return 0;SetFocus(hwnd);d->rightDown=true;d->rightClick=true;d->clickPosition={short(LOWORD(lp)),short(HIWORD(lp))};if(IsWindowVisible(hwnd))SetCapture(hwnd);return 0;
 case WM_LBUTTONUP:d->leftDown=false;if(!d->rightDown&&GetCapture()==hwnd)ReleaseCapture();return 0;
 case WM_RBUTTONUP:d->rightDown=false;if(!d->leftDown&&GetCapture()==hwnd)ReleaseCapture();return 0;
 case WM_CAPTURECHANGED:d->leftDown=d->rightDown=false;return 0;
 case WM_PAINT:{PAINTSTRUCT ps{};HDC dc=BeginPaint(hwnd,&ps);d->present(dc);EndPaint(hwnd,&ps);return 0;}
 case WM_GETMINMAXINFO:{auto m=reinterpret_cast<MINMAXINFO*>(lp);RECT minimum{0,0,sf::UiW,sf::UiH};AdjustWindowRect(&minimum,WS_OVERLAPPEDWINDOW,FALSE);m->ptMinTrackSize={minimum.right-minimum.left,minimum.bottom-minimum.top};return 0;}
 case WM_SYSKEYDOWN:{const bool fresh=d->latchKey(wp,lp);if(wp==VK_RETURN){d->keyPressed[VK_RETURN]=false;if(fresh){d->ignoreReturn=true;d->toggleFullscreen();}return 0;}if(wp==VK_F10)return 0;break;}
 case WM_KEYDOWN:{const bool fresh=d->latchKey(wp,lp);if(wp==VK_F11){d->keyPressed[VK_F11]=false;if(fresh)d->toggleFullscreen();return 0;}if(wp==VK_F10)return 0;break;}
 case WM_KEYUP:case WM_SYSKEYUP:if(wp<d->inputDown.size())d->inputDown[wp]=false;return 0;
 case WM_SYSCOMMAND:if((wp&0xfff0)==SC_KEYMENU)return 0;break;
 default:break;
 }return DefWindowProcW(hwnd,msg,wp,lp);
}

struct Keyboard {
 bool hadMouse=false;POINT previousMouse{};
 sf::Input sample(Display& d){
  if(GetForegroundWindow()!=d.window){hadMouse=false;d.resetInput();return {};}
  std::array<bool,256> current{};
  for(int k=0;k<256;++k)current[k]=(GetAsyncKeyState(k)&0x8000)!=0;
  POINT mouse{};GetCursorPos(&mouse);return collect(d,current,mouse);
 }
 sf::Input collect(Display& d,const std::array<bool,256>& current,POINT mouse){
  sf::Input in;
  auto held=[&](int a,int b=0){return current[a]||(b&&current[b]);};
  // Message edges are authoritative. Async polling is exclusively a held-state
  // source; mixing both can report one physical press before and after its WM event.
  auto edge=[&](int a,int b=0){return d.keyPressed[a]||(b&&d.keyPressed[b]);};
  in.left=held('A',VK_LEFT);in.right=held('D',VK_RIGHT);in.up=held('W',VK_UP);in.down=held('S',VK_DOWN);
  in.jump=held(VK_SPACE);in.attack=held('J');in.cast=held('K');in.dash=held(VK_SHIFT,'L');in.shift=held('Q');in.interact=held('E');in.heal=held('R');
  in.leftPressed=edge('A',VK_LEFT);in.rightPressed=edge('D',VK_RIGHT);in.upPressed=edge('W',VK_UP);in.downPressed=edge('S',VK_DOWN);
  in.jumpPressed=edge(VK_SPACE);in.attackPressed=edge('J');in.castPressed=edge('K');in.dashPressed=edge(VK_SHIFT,'L');in.shiftPressed=edge('Q');in.interactPressed=edge('E');in.healPressed=edge('R');
  in.linePressed=edge('Z');in.casePressed=edge('C');in.skillPressed=edge('X');in.memorialPressed=edge('N');in.fieldPressed=edge('H');in.inventoryPressed=edge('B','I');in.harvest=held('F');in.harvestPressed=edge('F');in.buildPressed=edge('G');
  in.mapPressed=edge('M');in.codexPressed=edge(VK_TAB);in.questPressed=edge('V');in.escPressed=edge(VK_ESCAPE);in.enterPressed=edge(VK_RETURN)&&!current[VK_MENU];in.mutePressed=edge(VK_F10);
  if(d.ignoreReturn){in.enterPressed=false;if(!current[VK_RETURN])d.ignoreReturn=false;}
  for(int i=0;i<4;++i)in.numberPressed[i]=edge('1'+i,VK_NUMPAD1+i);
  in.mouseMoved=hadMouse&&(mouse.x!=previousMouse.x||mouse.y!=previousMouse.y);previousMouse=mouse;hadMouse=true;
  ScreenToClient(d.window,&mouse);RECT v=d.view();
  if(d.leftClick||d.rightClick)mouse=d.clickPosition;
  const POINT ui=pointerToUi(mouse,v);in.mouseX=ui.x;in.mouseY=ui.y;
  in.mouseHeld=d.leftDown;in.mousePressed=d.leftClick;in.rightMousePressed=d.rightClick;
  d.leftClick=d.rightClick=false;d.keyPressed.fill(false);return in;
 }
};

void mergeEdges(sf::Input& dst,const sf::Input& src){
 if((src.mousePressed||src.rightMousePressed)&&!(dst.mousePressed||dst.rightMousePressed)){dst.mouseX=src.mouseX;dst.mouseY=src.mouseY;}
#define SF_EDGE(name) dst.name=dst.name||src.name
 SF_EDGE(linePressed);SF_EDGE(casePressed);SF_EDGE(skillPressed);SF_EDGE(memorialPressed);SF_EDGE(fieldPressed);SF_EDGE(inventoryPressed);SF_EDGE(harvestPressed);SF_EDGE(buildPressed);
 SF_EDGE(jumpPressed);SF_EDGE(attackPressed);SF_EDGE(castPressed);SF_EDGE(dashPressed);SF_EDGE(shiftPressed);SF_EDGE(interactPressed);SF_EDGE(healPressed);
 SF_EDGE(mapPressed);SF_EDGE(codexPressed);SF_EDGE(questPressed);SF_EDGE(escPressed);SF_EDGE(enterPressed);SF_EDGE(upPressed);SF_EDGE(downPressed);SF_EDGE(leftPressed);SF_EDGE(rightPressed);SF_EDGE(mutePressed);SF_EDGE(mousePressed);SF_EDGE(rightMousePressed);SF_EDGE(mouseMoved);
#undef SF_EDGE
 for(int i=0;i<4;++i)dst.numberPressed[i]=dst.numberPressed[i]||src.numberPressed[i];
}
void clearEdges(sf::Input& in){
 in.linePressed=in.casePressed=in.skillPressed=in.memorialPressed=in.fieldPressed=in.inventoryPressed=in.harvestPressed=in.buildPressed=false;
 in.jumpPressed=in.attackPressed=in.castPressed=in.dashPressed=in.shiftPressed=in.interactPressed=in.healPressed=false;
 in.mapPressed=in.codexPressed=in.questPressed=in.escPressed=in.enterPressed=in.upPressed=in.downPressed=in.leftPressed=in.rightPressed=in.mutePressed=in.mousePressed=in.rightMousePressed=in.mouseMoved=false;in.numberPressed.fill(false);
}

bool writeBitmap(const std::filesystem::path& path,const sf::Renderer& renderer){
 if(!path.parent_path().empty())std::filesystem::create_directories(path.parent_path());
 std::ofstream f(path,std::ios::binary);if(!f)return false;
 BITMAPFILEHEADER header{};header.bfType=0x4d42;header.bfOffBits=sizeof(header)+sizeof(BITMAPINFOHEADER);header.bfSize=header.bfOffBits+sf::ScreenW*sf::ScreenH*4;
 BITMAPINFOHEADER info{};info.biSize=sizeof(info);info.biWidth=sf::ScreenW;info.biHeight=-sf::ScreenH;info.biPlanes=1;info.biBitCount=32;info.biCompression=BI_RGB;info.biSizeImage=sf::ScreenW*sf::ScreenH*4;
 f.write(reinterpret_cast<const char*>(&header),sizeof(header));f.write(reinterpret_cast<const char*>(&info),sizeof(info));
 f.write(reinterpret_cast<const char*>(renderer.pixels.data()),sf::ScreenW*sf::ScreenH*4);return bool(f);
}

HICON makeSoulIcon(){
 // Original 32px forge/soul sigil. BGRA pixels are used by the Windows icon compositor.
 BITMAPINFO bi{};bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);bi.bmiHeader.biWidth=32;bi.bmiHeader.biHeight=-32;bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;bi.bmiHeader.biCompression=BI_RGB;
 void* data=nullptr;HBITMAP color=CreateDIBSection(nullptr,&bi,DIB_RGB_COLORS,&data,nullptr,0);if(!color)return nullptr;
 auto pixels=static_cast<uint32_t*>(data);
 for(int y=0;y<32;++y)for(int x=0;x<32;++x){
  uint32_t c=0;const int dx=std::abs(x-15),dy=std::abs(y-15);
  if(dx+dy<=15)c=0xff10252f;
  if(dx+dy==15||dx+dy==14)c=0xffb78b54;
  if(y>=9&&y<=22&&dx<=(y<15?(y-6)/3:(24-y)/2))c=0xff44c7bf;
  if(y>=12&&y<=19&&dx<=1)c=0xffd7fff1;
  if(y==24&&dx<=7)c=0xffd5ad68;
  if(y==25&&dx<=4)c=0xff967048;
  if(y==5&&x==16)c=0xfff7e2a8;
  pixels[y*32+x]=c;
 }
 HBITMAP mask=CreateBitmap(32,32,1,1,nullptr);ICONINFO ii{};ii.fIcon=TRUE;ii.hbmColor=color;ii.hbmMask=mask;HICON icon=CreateIconIndirect(&ii);DeleteObject(color);DeleteObject(mask);return icon;
}

#include "review.inc"
#include "review_bell.inc"
#include "review_tow.inc"
#include "review_duet.inc"
#include "review_ferry.inc"
#include "review_fathom.inc"
#include "review_cast.inc"
#include "review_roof.inc"
#include "review_palm.inc"
#include "review_motion.inc"

int runHeadless(const std::vector<std::wstring>& args){
 sf::checks::SaveSandbox saves;
 const auto& isolated=saves.path();
 sf::Game game;sf::Renderer renderer;
 if(args[1]==L"--take")return takeFilm(game,renderer,args);
 if(args[1]==L"--platform-test"){
  std::ofstream log(args.size()>2?std::filesystem::path(args[2]):std::filesystem::path("platform-test.log"));int failures=0;
  auto check=[&](bool ok,const std::string& name){log<<(ok?"PASS ":"FAIL ")<<name<<'\n';if(!ok)++failures;};
  HINSTANCE instance=GetModuleHandleW(nullptr);WNDCLASSW wc{};wc.lpfnWndProc=windowProc;wc.hInstance=instance;wc.lpszClassName=L"SoulforgeHiddenPlatformTest";
  if(!RegisterClassW(&wc))return 3;
  Display display;display.renderer=&renderer;
  RECT initialSize{0,0,1280,720};AdjustWindowRect(&initialSize,WS_OVERLAPPEDWINDOW,FALSE);
  HWND window=CreateWindowExW(0,wc.lpszClassName,L"Soulforge hidden platform regression",WS_OVERLAPPEDWINDOW,0,0,initialSize.right-initialSize.left,initialSize.bottom-initialSize.top,nullptr,nullptr,instance,&display);
  if(!window){UnregisterClassW(wc.lpszClassName,instance);return 3;}
  HIMC inputContext=ImmGetContext(window);check(inputContext==nullptr,"game window alone detaches IME so letter controls remain direct key messages");if(inputContext)ImmReleaseContext(window,inputContext);
  HDC target=GetDC(window);const DWORD baseline=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
  renderer.clear(0x2a759c);renderer.presentationWorld=renderer.pixels;std::fill(renderer.uiPixels.begin(),renderer.uiPixels.end(),0u);display.present(target);RECT v=display.view();
  check(GetPixel(display.backDC,(v.left+v.right)/2,(v.top+v.bottom)/2)==RGB(0x2a,0x75,0x9c),"complete RGB frame composed in offscreen backbuffer");
  log<<"GDI baseline: "<<baseline<<"; after first presentation: "<<GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS)<<'\n';
  HDC originalDC=display.backDC;HBITMAP originalImage=display.backBitmap;display.present(target);
  check(display.backDC==originalDC&&display.backBitmap==originalImage,"same-size frame reuses persistent GDI objects");
  for(int yy=20;yy<28;++yy)for(int xx=20;xx<28;++xx)renderer.uiPixels[yy*sf::UiW+xx]=0x80ff0000;
  renderer.uiPixels[42*sf::UiW+40]=0xffffffff;std::fill(renderer.pixels.begin(),renderer.pixels.end(),0xff00ffu);display.present(target);
  const COLORREF alphaPixel=GetPixel(display.backDC,v.left+48,v.top+48);
  check(std::abs(int(GetRValue(alphaPixel))-149)<=1&&std::abs(int(GetGValue(alphaPixel))-58)<=1&&std::abs(int(GetBValue(alphaPixel))-78)<=1,"straight RGBA UI is premultiplied and alpha blended exactly once");
  check(GetPixel(display.backDC,v.left+80,v.top+84)==RGB(255,255,255)&&GetPixel(display.backDC,v.left+81,v.top+84)==RGB(255,255,255)&&GetPixel(display.backDC,v.left+82,v.top+84)==RGB(0x2a,0x75,0x9c),"one UI pixel occupies exactly two client pixels without intermediate world scaling");
  check(GetPixel(display.backDC,(v.left+v.right)/2,(v.top+v.bottom)/2)==RGB(0x2a,0x75,0x9c),"native presentation uses the raw world before the screenshot UI composite");
  renderer.pixels=renderer.presentationWorld;std::fill(renderer.uiPixels.begin(),renderer.uiPixels.end(),0u);
  // Warm the native window's resize/theme cache before measuring our allocations.
  SetWindowPos(window,nullptr,0,0,800,600,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);display.present(target);
  const DWORD resizeBaseline=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);DWORD resizeMaximum=resizeBaseline;
  for(int i=0;i<30;++i){SetWindowPos(window,nullptr,0,0,800+(i%3)*117,600+(i%4)*59,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);display.present(target);resizeMaximum=std::max(resizeMaximum,GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS));}
  log<<"GDI after resize warmup: "<<resizeBaseline<<"; maximum during thirty resizes: "<<resizeMaximum<<'\n';
  check(resizeMaximum<=resizeBaseline,"thirty resizes do not leak GDI objects");
  v=display.view();check(GetPixel(display.backDC,(v.left+v.right)/2,(v.top+v.bottom)/2)==RGB(0x2a,0x75,0x9c),"resized backbuffer retains completed frame");
  if(v.left>0||v.top>0)check(GetPixel(display.backDC,0,0)==RGB(0,0,0),"letterbox clear happens inside offscreen frame");
  const DWORD beforeRelease=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);display.releaseBackbuffer();
  const DWORD afterRelease=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);log<<"GDI before/after backbuffer release: "<<beforeRelease<<'/'<<afterRelease<<'\n';
  check(afterRelease+2==beforeRelease,"backbuffer destruction releases both owned GDI objects");
  display.releaseUiBuffer();check(GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS)+2==afterRelease,"UI bitmap and memory DC are also released without leaks");
  SendMessageW(window,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(123,87));SendMessageW(window,WM_LBUTTONUP,0,MAKELPARAM(123,87));
  check(display.leftClick&&display.clickPosition.x==123&&display.clickPosition.y==87,"quick mouse down/up remains latched with original coordinates");
  SendMessageW(window,WM_KEYDOWN,'E',1);SendMessageW(window,WM_KEYUP,'E',1);
  check(display.keyPressed['E'],"quick keyboard down/up remains latched");display.keyPressed['E']=false;
  SendMessageW(window,WM_KEYDOWN,'E',1L<<30);check(!display.keyPressed['E'],"key autorepeat does not generate fresh action edges");
  display.resetInput();Keyboard eventReader;std::array<bool,256> heldState{};heldState['E']=true;
  const auto earlyHeld=eventReader.collect(display,heldState,{0,0});
  SendMessageW(window,WM_KEYDOWN,'E',1);const auto delayedMessage=eventReader.collect(display,heldState,{0,0});
  const auto laterHeld=eventReader.collect(display,heldState,{0,0});
  check(earlyHeld.interact&&!earlyHeld.interactPressed&&delayedMessage.interactPressed&&!laterHeld.interactPressed,"early async held state followed by a delayed WM event produces exactly one action");
  SendMessageW(window,WM_KEYDOWN,'E',1);const auto duplicateKey=eventReader.collect(display,heldState,{0,0});
  check(!duplicateKey.interactPressed,"duplicate key-down messages are ignored until key-up");
  SendMessageW(window,WM_KEYUP,'E',1);SendMessageW(window,WM_KEYDOWN,'E',1);
  check(eventReader.collect(display,heldState,{0,0}).interactPressed,"key-up rearms exactly one new keyboard action");
  display.resetInput();heldState.fill(false);heldState[VK_LBUTTON]=true;
  const auto earlyMouse=eventReader.collect(display,heldState,{0,0});SendMessageW(window,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(123,87));
  const auto delayedMouse=eventReader.collect(display,heldState,{0,0});SendMessageW(window,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(123,87));
  const auto duplicateMouse=eventReader.collect(display,heldState,{0,0});
  check(!earlyMouse.mousePressed&&delayedMouse.mousePressed&&!duplicateMouse.mousePressed,"mouse polling and duplicate button-down cannot double-activate a control");
  SendMessageW(window,WM_LBUTTONUP,0,MAKELPARAM(123,87));SendMessageW(window,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(123,87));
  check(eventReader.collect(display,heldState,{0,0}).mousePressed,"button-up rearms exactly one new mouse action");
  SendMessageW(window,WM_KEYDOWN,'E',1);SendMessageW(window,WM_KILLFOCUS,0,0);
  check(!display.inputDown['E']&&!display.keyPressed['E']&&!display.leftDown&&!display.rightDown&&!display.leftClick&&!display.rightClick,"focus loss clears all physical-down states and pending message edges");
  sf::Input click{};click.mousePressed=true;click.mouseX=123;click.mouseY=87;click.mouseMoved=true;sf::Input next{};next.mouseX=500;next.mouseY=200;mergeEdges(next,click);
  check(next.mousePressed&&next.mouseMoved&&next.mouseX==123&&next.mouseY==87,"pending click survives fixed-step input accumulation");clearEdges(next);
  check(!next.mousePressed&&!next.rightMousePressed&&!next.mouseMoved,"click and hover edges are consumed once per simulation tick");
  const RECT uiViewport{37,19,1317,739};POINT uiCenter=pointerToUi({677,379},uiViewport),uiClose=pointerToUi({1085,155},uiViewport);
  check(uiCenter.x==320&&uiCenter.y==180,"higher world resolution preserves the 640x360 UI pointer coordinate space");
  check(uiClose.x==524&&uiClose.y==68,"letterboxed pointer maps exactly onto the settings close button");
  ReleaseDC(window,target);DestroyWindow(window);UnregisterClassW(wc.lpszClassName,instance);log<<"Failures: "<<failures<<'\n';return failures?1:0;
 }
 if(args[1]==L"--benchmark"){
  std::filesystem::path output=args.size()>2?std::filesystem::path(args[2]):std::filesystem::path("benchmark.txt");
  if(!output.parent_path().empty())std::filesystem::create_directories(output.parent_path());
  std::ofstream log(output);if(!log)return 3;
  log<<"SOULFORGE SOFTWARE SIMULATION + RENDER BENCHMARK\n";
  log<<"Resolution: "<<sf::ScreenW<<" x "<<sf::ScreenH<<". Fixed simulation step: 1/60 second. Samples: 180 frames per region.\n";
  log<<"Headless fixture: excludes window presentation, audio and real user input. Results do not measure end-to-end display latency.\n\n";
  log<<std::fixed<<std::setprecision(3);game.newGame(87421);double total=0;int frames=0;
  auto measure=[&](std::string label,bool shifting=false){
   game.player.invuln=999;game.player.hp=game.player.maxHp;
   for(int i=0;i<30;++i){game.update(1.f/60.f,{});renderer.render(game);}
   auto begin=std::chrono::steady_clock::now();
   for(int i=0;i<180;++i){
    sf::Input key;key.shiftPressed=shifting&&i%40==0;
    game.update(1.f/60.f,key);renderer.render(game);
   }
   double milliseconds=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();total+=milliseconds;frames+=180;
   log<<label<<": "<<milliseconds/180<<" ms/frame; "<<180000/milliseconds<<" frames/s\n";
  };
  for(int id:{0,1,2,3,9,5,12,4,6,8,11}){
   game.mode=sf::Mode::Playing;game.spirit=id==3;game.enterRoom(id,id==0?288.f:570.f,128);
   measure(game.regionName());
  }
  game.spirit=false;game.enterRoom(0,162,448);measure("Inn / five Q transitions",true);
  game.enterRoom(0,1170,448);measure("Mainland / boundary");
  game.enterRoom(0,440,1670);measure("Fossil / whale",true);
  game.save.city.unlocked=119;
  sf::city::enter(game,0,0);game.route.panel=sf::city::Panel::None;measure("Downbell street",true);
  sf::city::enter(game,119,9);game.route.panel=sf::city::Panel::None;measure("Last ward");
  game.newGame(87421);
  for(int i=0;i<sf::wake::count;i++){
   sf::wake::enter(game,i);
   int x=(sf::wake::shaft(i)+sf::wake::mouth(i))/2;
   game.enterRoom(sf::wake::room,float(x*16+8),float(sf::wake::vault(i)*16));
   measure("Workshop "+std::to_string(i+1),true);
  }
  log<<"\nOverall mean: "<<total/frames<<" ms/frame; "<<frames*1000/total<<" frames/s\n";
  return 0;
 }
 if(args[1]==L"--gallery"||args[1]==L"--cast-gallery"||args[1]==L"--bell-gallery"||args[1]==L"--tow-gallery"||args[1]==L"--duet-gallery"||args[1]==L"--river-gallery"||args[1]==L"--tide-gallery"||args[1]==L"--home-gallery"||args[1]==L"--roof-gallery"||args[1]==L"--palm-gallery"){
  if(args.size()<3)return 2;
  std::filesystem::path directory=args[2];std::filesystem::create_directories(directory);bool ok=true;
  auto capture=[&](const std::wstring& name){if(name.find(L"quest-accepted")!=0&&name!=L"quest-ready")game.questNoticeTime=0;game.player.invuln=0;game.time=3.2f;game.shake=0;renderer.render(game);ok=writeBitmap(directory/(name+L".bmp"),renderer)&&ok;};
  // The review suites below enter the world and create a test save.
  // Capture the actual fresh-start menu before any suite changes it.
  if(args[1]==L"--gallery"){
    capture(L"title");game.language=sf::Language::English;
    capture(L"title-en");game.language=sf::Language::Chinese;
    game.mode=sf::Mode::Settings;
    for(auto lang:{sf::Language::Chinese,sf::Language::English}){
     game.language=lang;
     const bool zh=lang==sf::Language::Chinese;
     game.selected=0;game.screenShake=true;game.reducedMotion=false;capture(zh?L"settings-zh":L"settings-en");
     game.selected=sf::SettingsMenu::Shake;game.screenShake=false;capture(zh?L"settings-camera-zh":L"settings-camera-en");
     game.selected=sf::SettingsMenu::Motion;game.reducedMotion=true;capture(zh?L"settings-motion-zh":L"settings-motion-en");
    }
    game.mode=sf::Mode::Title;game.language=sf::Language::Chinese;game.selected=0;
    game.reducedMotion=false;game.screenShake=true;
  }
  if(args[1]==L"--cast-gallery"||args[1]==L"--bell-gallery"){
    reviewCompany(game,capture);renderer.characterAtlas(game);
    ok=writeBitmap(directory/L"bell-cast-atlas.bmp",renderer)&&ok;
    if(args[1]==L"--cast-gallery")return ok?0:3;
  }
  if(args[1]==L"--tide-gallery"||args[1]==L"--bell-gallery")reviewShore(game,capture);
  if(args[1]==L"--tide-gallery")return ok?0:3;
  if(args[1]==L"--river-gallery"||args[1]==L"--bell-gallery")reviewFerry(game,capture);
  if(args[1]==L"--river-gallery")return ok?0:3;
  if(args[1]==L"--home-gallery"){reviewBell(game,capture,true);return ok?0:3;}
  if(args[1]==L"--bell-gallery"||args[1]==L"--palm-gallery")reviewPalm(game,capture);
  if(args[1]==L"--palm-gallery")return ok?0:3;
  if(args[1]==L"--bell-gallery"||args[1]==L"--roof-gallery")reviewRoof(game,capture);
  if(args[1]==L"--roof-gallery")return ok?0:3;
  if(args[1]!=L"--tow-gallery")reviewDuet(game,capture);
  if(args[1]==L"--duet-gallery")return ok?0:3;
  reviewTow(game,capture);
  if(args[1]==L"--tow-gallery")return ok?0:3;
  reviewBell(game,capture);
  if(args[1]==L"--bell-gallery")return ok?0:3;
  game.newGame(87421);
  for(int id:{0,1,2,3,9,5,12,4,6,8,11}){
   game.mode=sf::Mode::Playing;game.spirit=false;game.enterRoom(id,id==0?288.f:570.f,128);game.player.invuln=999;
   game.player.body=sf::Body(id%4);game.player.hp=game.player.maxHp;game.player.energy=game.player.maxEnergy;
   for(int i=0;i<120;++i)game.update(1.f/60.f,{});
   game.roomBanner=0;game.messageTime=0;game.toastTime=0;capture(L"region-"+std::to_wstring(id));
   if(id==3){game.spirit=true;capture(L"veil-cathedral");}
   if(id==8){game.enterRoom(id,570,352);game.roomBanner=0;game.nearObject=-1;capture(L"starbridge-material");game.spirit=true;capture(L"starbridge-spirit");}
  }
  for(int id:{0,2,4,6,11}){
   game.mode=sf::Mode::Playing;game.spirit=id==11;game.enterRoom(id,500,672);game.roomBanner=0;game.messageTime=0;game.toastTime=0;game.nearObject=-1;
   game.player.body=id==2||id==10?sf::Body::Eel:sf::Body::Vessel;capture(L"cavern-"+std::to_wstring(id));
  }
  game.mode=sf::Mode::Playing;game.enterRoom(0,528,400);game.roomBanner=0;game.messageTime=0;game.toastTime=0;game.nearObject=-1;
  game.save.collected[43]=false;game.player.body=sf::Body::Vessel;game.spirit=false;capture(L"sanctum-material");game.spirit=true;capture(L"sanctum-spirit");game.spirit=false;
  for(const auto& district:game.rooms[0].districts)if(district.x>0){game.enterRoom(0,float(district.x+8),448);game.roomBanner=0;game.messageTime=0;game.nearObject=-1;capture(L"mainland-seam-"+std::to_wstring(district.sourceRoom));}
  game.save.bodies.fill(true);game.save.souls.fill(true);game.save.weapons.fill(true);game.save.visited.fill(true);game.save.traits={0,3,5};game.save.shards=89;game.applyTraits();
  game.enterRoom(0,288,448);game.roomBanner=0;game.messageTime=0;game.player.body=sf::Body::Moth;game.mode=sf::Mode::Forge;game.forgeTab=0;game.selected=1;capture(L"forge-body");
  game.forgeTab=1;game.selected=1;capture(L"forge-soul");game.forgeTab=3;game.selected=1;capture(L"forge-arsenal");game.forgeTab=2;game.selected=0;capture(L"forge-lineage");
  game.mode=sf::Mode::Shop;game.selected=0;capture(L"shop-zh");game.language=sf::Language::English;capture(L"shop-en");game.language=sf::Language::Chinese;
  {auto remembered=game.save;game.save.weapons.fill(false);game.save.souls.fill(false);game.save.bosses.fill(false);game.save.shards=5;game.mode=sf::Mode::Shop;game.selected=5;capture(L"shop-locked");game.selected=0;capture(L"shop-insufficient");game.save.shards=100;capture(L"shop-available");game.language=sf::Language::English;capture(L"shop-available-en");game.language=sf::Language::Chinese;game.save=remembered;}
  game.forgeTab=1;game.selected=5;game.mode=sf::Mode::Forge;capture(L"forge-void");game.forgeTab=3;game.selected=5;capture(L"forge-chain");
  for(int layer:{850,1200}){game.mode=sf::Mode::Playing;game.enterRoom(0,640,float(layer));game.roomBanner=game.messageTime=game.toastTime=0;game.nearObject=-1;capture(L"depth-"+std::to_wstring(layer));game.spirit=true;capture(L"depth-spirit-"+std::to_wstring(layer));game.spirit=false;}
  for(int kind=10;kind<=12;kind++){game.mode=sf::Mode::Playing;game.enterRoom(kind==10?1:kind==11?3:5,696,448);game.roomBanner=game.messageTime=game.toastTime=0;game.nearObject=-1;for(auto&e:game.enemies)if(e.kind==kind){e.phase=1;e.attackPattern=kind==10?0:kind==11?2:1;e.telegraph=e.timer=.8f;e.aimX=game.player.x;e.aimY=game.player.y;}capture(L"boss-warning-"+std::to_wstring(kind));}
  game.enterRoom(0,288,448);
  game.mode=sf::Mode::Map;capture(L"map");game.mode=sf::Mode::Codex;game.lorePage=0;capture(L"journal");
  game.save.collected[10]=true;game.save.collected[11]=true;game.lorePage=1;capture(L"journal-lore");
  game.mode=sf::Mode::Dialogue;game.npcId=0;game.dialogueNode=0;game.selected=0;capture(L"dialogue-keeper");
  game.language=sf::Language::English;capture(L"dialogue-en");game.language=sf::Language::Chinese;
  game.npcId=4;capture(L"dialogue-wanderer");
  game.spirit=true;game.npcId=6;capture(L"dialogue-ferryman");game.npcId=7;capture(L"dialogue-unwritten");game.spirit=false;
  game.npcId=0;game.dialogueNode=0;sf::chooseDialogue(game,1);capture(L"quest-accepted-dialogue");game.mode=sf::Mode::Playing;capture(L"quest-accepted");
  game.mode=sf::Mode::Quests;game.selected=1;game.questScroll=0;capture(L"quests-active");
  game.language=sf::Language::English;capture(L"quests-active-en");game.selected=2;capture(L"quests-pages-en");game.selected=7;capture(L"quests-page-2-en");game.language=sf::Language::Chinese;capture(L"quests-page-2-zh");game.selected=1;
  const auto beforeMemories=sf::questEntries(game);for(int id=10;id<=13;++id)game.save.collected[id]=true;game.updateQuestProgress(beforeMemories);game.mode=sf::Mode::Playing;capture(L"quest-ready");
  game.mode=sf::Mode::Dialogue;game.dialogueNode=0;capture(L"quest-turn-in-dialogue");sf::chooseDialogue(game,1);game.mode=sf::Mode::Quests;capture(L"quests-completed");game.language=sf::Language::English;capture(L"quests-en");game.language=sf::Language::Chinese;
  game.questNoticeTime=0;
  game.mode=sf::Mode::Choice;game.choices={1,6,9};game.selected=1;capture(L"inheritance");
  game.mode=sf::Mode::Ending;game.save.bosses.fill(true);game.selected=0;
  for(int outcome=1;outcome<=4;++outcome){game.save.endingOutcome=outcome;capture(L"ending-"+std::to_wstring(outcome));}
  capture(L"ending");
  for(int outcome=1;outcome<=4;++outcome){game.save.endingOutcome=outcome;game.mode=sf::Mode::Playing;game.spirit=false;game.enterRoom(12,570,448);game.roomBanner=0;game.nearObject=-1;capture(L"dawn-outcome-"+std::to_wstring(outcome));}
  game.save.endingOutcome=4;game.mode=sf::Mode::Dialogue;game.spirit=true;game.npcId=7;game.dialogueNode=0;capture(L"dialogue-after-dawn");
  ok=reviewCampaign(game,renderer,capture)&&ok;
  renderer.characterAtlas(game);ok=writeBitmap(directory/L"character-atlas.bmp",renderer)&&ok;
  game.language=sf::Language::English;renderer.characterAtlas(game);ok=writeBitmap(directory/L"character-atlas-en.bmp",renderer)&&ok;
  std::ofstream note(directory/L"README.txt");note<<"Deterministic renderer fixtures for visual review. These images show real game rendering with seeded test states; they are not a recorded playthrough.\n";
  return ok?0:3;
 }
 if(args[1]==L"--smoke-test"){
  std::ofstream log("smoke-test.log");int failures=0;
  auto check=[&](bool ok,const std::string& name){log<<(ok?"PASS ":"FAIL ")<<name<<'\n';if(!ok)++failures;};
  check(std::count_if(game.rooms.begin(),game.rooms.end(),[](const sf::Room& room){return room.playable;})==5,"one continuous mainland and four exploration areas");
  check(game.rooms[0].districts.size()==7,"seven seamless mainland districts");
  for(const auto& room:game.rooms)if(room.playable){
   check(room.tiles.size()==size_t(room.w*room.h),"room "+std::to_string(room.id)+" tile dimensions");
   for(const auto& o:room.objects)if(o.kind==sf::ObjectKind::Door)check(o.targetRoom>=0&&o.targetRoom<int(game.rooms.size()),"door target in "+room.name);
  }
  game.newGame();check(game.mode==sf::Mode::Playing,"new journey enters gameplay");
  sf::Input in{};for(int i=0;i<120;++i)game.update(1.f/60.f,in);
  check(std::isfinite(game.player.x)&&std::isfinite(game.player.y),"simulation stable after settling");
  const float startX=game.player.x;in.right=true;for(int i=0;i<24;++i)game.update(1.f/60.f,in);check(game.player.x>startX+10,"movement advances player");
  in={};float startY=game.player.y;in.jumpPressed=true;in.jump=true;game.update(1.f/60.f,in);in.jumpPressed=false;for(int i=0;i<10;++i)game.update(1.f/60.f,in);
  check(game.player.y<startY-3,"jump lifts player");
  renderer.render(game);check(renderer.pixels.size()==size_t(sf::ScreenW*sf::ScreenH),"native framebuffer dimensions");
  bool variation=false;for(auto p:renderer.pixels)if(p!=renderer.pixels[0]){variation=true;break;}check(variation,"frame contains rendered artwork");
  game.writeSave();check(std::filesystem::exists(isolated/"soulforge.sav"),"save written inside isolated test directory");
  log<<"Isolated save directory: "<<isolated.string()<<"\n";log<<"Failures: "<<failures<<"\n";
  return failures?1:0;
 }
 int pathIndex=2;
 if(args[1]==L"--play-screenshot"||args[1]==L"--scene-screenshot"){
  game.newGame(87421);
  if(args[1]==L"--scene-screenshot"){
   if(args.size()<4)return 2;
   int roomId=std::stoi(args[2]);if(roomId<0||roomId>=int(game.rooms.size()))return 2;
   game.enterRoom(roomId,128,128);pathIndex=3;
  }
  for(int i=0;i<60;++i)game.update(1.f/60.f,{});
 }
 if(args.size()<=size_t(pathIndex))return 2;
 game.time=3;game.player.invuln=0;renderer.render(game);return writeBitmap(args[pathIndex],renderer)?0:3;
}
}

int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR,int show){
 bool headless=false;
 try {
  int argc=0;LPWSTR* argv=CommandLineToArgvW(GetCommandLineW(),&argc);std::vector<std::wstring> args;
  if(argv){for(int i=0;i<argc;++i)args.emplace_back(argv[i]);LocalFree(argv);}
 headless=args.size()>1&&(args[1]==L"--take"||args[1]==L"--smoke-test"||args[1]==L"--screenshot"||args[1]==L"--play-screenshot"||args[1]==L"--scene-screenshot"||args[1]==L"--gallery"||args[1]==L"--cast-gallery"||args[1]==L"--bell-gallery"||args[1]==L"--tow-gallery"||args[1]==L"--duet-gallery"||args[1]==L"--river-gallery"||args[1]==L"--tide-gallery"||args[1]==L"--home-gallery"||args[1]==L"--roof-gallery"||args[1]==L"--palm-gallery"||args[1]==L"--benchmark"||args[1]==L"--platform-test");
  if(headless)return runHeadless(args);
  InstanceLock instanceLock;
  HWND existing=FindWindowW(L"SoulforgeWindow",nullptr);
  if(instanceLock.exists||existing){if(existing){if(IsIconic(existing))ShowWindow(existing,SW_RESTORE);SetForegroundWindow(existing);}return 0;}
  SetProcessDPIAware();sf::Game game;sf::Renderer renderer;sf::Audio audio;Display display;display.renderer=&renderer;
  WNDCLASSEXW wc{};wc.cbSize=sizeof(wc);wc.style=CS_HREDRAW|CS_VREDRAW;wc.lpfnWndProc=windowProc;wc.hInstance=instance;
  HICON icon=static_cast<HICON>(LoadImageW(instance,MAKEINTRESOURCEW(1),IMAGE_ICON,32,32,0));
  if(!icon)icon=makeSoulIcon();
  wc.hCursor=LoadCursorW(nullptr,MAKEINTRESOURCEW(32512));wc.hIcon=icon;wc.hIconSm=icon;wc.hbrBackground=static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));wc.lpszClassName=L"SoulforgeWindow";
  if(!RegisterClassExW(&wc))return 1;
  RECT size{0,0,1280,720};AdjustWindowRect(&size,WS_OVERLAPPEDWINDOW,FALSE);
  int x=std::max(0,(GetSystemMetrics(SM_CXSCREEN)-int(size.right-size.left))/2),y=std::max(0,(GetSystemMetrics(SM_CYSCREEN)-int(size.bottom-size.top))/2);
  HWND window=CreateWindowExW(0,wc.lpszClassName,L"SOULFORGE 0.8 — Until Morning",WS_OVERLAPPEDWINDOW,x,y,size.right-size.left,size.bottom-size.top,nullptr,nullptr,instance,&display);
  if(!window)return 2;
  renderer.render(game);
  if(game.toggleFullscreenRequested){if(display.fullscreen!=game.fullscreen)display.toggleFullscreen();game.toggleFullscreenRequested=false;}
  game.fullscreen=display.fullscreen;ShowWindow(window,show);UpdateWindow(window);
  Keyboard keyboard;sf::Input pending;auto last=std::chrono::steady_clock::now();double accumulator=0;bool wasFocused=true;
  while(display.running&&!game.quit){
   const bool fullscreenBeforeMessages=display.fullscreen;
   MSG msg{};while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){if(msg.message==WM_QUIT)display.running=false;TranslateMessage(&msg);DispatchMessageW(&msg);}
   if(!display.running)break;
   if(display.fullscreen!=fullscreenBeforeMessages){game.fullscreen=display.fullscreen;game.toggleFullscreenRequested=false;game.writeSettings();}
   bool focused=GetForegroundWindow()==window;
   if(!focused&&wasFocused){if(game.mode==sf::Mode::Playing){game.mode=sf::Mode::Pause;game.selected=0;}pending={};}
   wasFocused=focused;
   auto now=std::chrono::steady_clock::now();double elapsed=std::chrono::duration<double>(now-last).count();last=now;
   accumulator+=std::min(elapsed,0.1);sf::Input sampled=keyboard.sample(display);mergeEdges(sampled,pending);pending=sampled;
   bool changed=false;
   while(accumulator>=1.0/60.0){
    if(focused){
     game.update(1.f/60.f,pending);
     if(game.toggleFullscreenRequested){if(display.fullscreen!=game.fullscreen)display.toggleFullscreen();game.fullscreen=display.fullscreen;game.toggleFullscreenRequested=false;game.writeSettings();}
     for(const auto& event:game.sounds)audio.play(event.id,event.volume);
     game.sounds.clear();
    }
    clearEdges(pending);accumulator-=1.0/60.0;changed=true;
   }
   if(changed)audio.setAmbient(game);
   audio.setMuted(game.muted||!focused);
   if(changed&&!IsIconic(window)){renderer.render(game);HDC dc=GetDC(window);display.present(dc);ReleaseDC(window,dc);}
   std::this_thread::sleep_for(std::chrono::milliseconds(focused?1:20));
  }
  if(game.journeyActive)game.writeSave();
  DestroyWindow(window);UnregisterClassW(wc.lpszClassName,instance);if(icon)DestroyIcon(icon);return 0;
 }catch(const std::exception& e){
  if(headless){std::ofstream log("smoke-test.log",std::ios::app);log<<"ERROR "<<e.what()<<'\n';}
  else MessageBoxA(nullptr,e.what(),"Soulforge could not start",MB_OK|MB_ICONERROR);
  return 1;
 }
}

#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
/* GDI+ flat API (declared locally; mingw headers are C++-only) */
typedef int GpStatus; typedef DWORD ARGB;
typedef struct GpGraphics GpGraphics; typedef struct GpPath GpPath;
typedef struct GpBrush GpBrush; typedef struct GpSolidFill GpSolidFill; typedef struct GpPen GpPen;
typedef struct { UINT32 GdiplusVersion; void*DebugEventCallback; BOOL SuppressBackgroundThread; BOOL SuppressExternalCodecs; } GdiplusStartupInput;
__declspec(dllimport) GpStatus WINAPI GdiplusStartup(ULONG_PTR*,const GdiplusStartupInput*,void*);
__declspec(dllimport) GpStatus WINAPI GdipCreateFromHDC(HDC,GpGraphics**);
__declspec(dllimport) GpStatus WINAPI GdipDeleteGraphics(GpGraphics*);
__declspec(dllimport) GpStatus WINAPI GdipSetSmoothingMode(GpGraphics*,int);
__declspec(dllimport) GpStatus WINAPI GdipSetPixelOffsetMode(GpGraphics*,int);
__declspec(dllimport) GpStatus WINAPI GdipCreatePath(int,GpPath**);
__declspec(dllimport) GpStatus WINAPI GdipDeletePath(GpPath*);
__declspec(dllimport) GpStatus WINAPI GdipAddPathArc(GpPath*,float,float,float,float,float,float);
__declspec(dllimport) GpStatus WINAPI GdipClosePathFigure(GpPath*);
__declspec(dllimport) GpStatus WINAPI GdipCreateSolidFill(ARGB,GpSolidFill**);
__declspec(dllimport) GpStatus WINAPI GdipDeleteBrush(GpBrush*);
__declspec(dllimport) GpStatus WINAPI GdipFillPath(GpGraphics*,GpBrush*,GpPath*);
__declspec(dllimport) GpStatus WINAPI GdipCreatePen1(ARGB,float,int,GpPen**);
__declspec(dllimport) GpStatus WINAPI GdipDeletePen(GpPen*);
__declspec(dllimport) GpStatus WINAPI GdipDrawPath(GpGraphics*,GpPen*,GpPath*);
typedef struct { float X,Y,Width,Height; } GpRectF;
__declspec(dllimport) GpStatus WINAPI GdipCreateLineBrushFromRect(const GpRectF*,ARGB,ARGB,int,int,GpBrush**);
__declspec(dllimport) GpStatus WINAPI GdipDrawLine(GpGraphics*,GpPen*,float,float,float,float);
typedef struct { float X,Y; } GpPointF;
__declspec(dllimport) GpStatus WINAPI GdipAddPathLine2(GpPath*,const GpPointF*,int);
__declspec(dllimport) GpStatus WINAPI GdipAddPathEllipse(GpPath*,float,float,float,float);
__declspec(dllimport) GpStatus WINAPI GdipFillEllipse(GpGraphics*,GpBrush*,float,float,float,float);
__declspec(dllimport) GpStatus WINAPI GdipDrawEllipse(GpGraphics*,GpPen*,float,float,float,float);
__declspec(dllimport) GpStatus WINAPI GdipSetPenLineJoin(GpPen*,int);
__declspec(dllimport) GpStatus WINAPI GdipSetPenStartCap(GpPen*,int);
__declspec(dllimport) GpStatus WINAPI GdipSetPenEndCap(GpPen*,int);
#define FillModeAlternate 0
#define SmoothingModeAntiAlias 4
#define PixelOffsetModeHalf 4
#define LineCapRound 2
#define LineJoinRound 2
#define UnitPixel 2
#define Ok 0


#define WM_APP_STATUS (WM_USER+1)
#define WM_APP_CUSTOM_STATUS (WM_USER+2)
#define WM_APP_REC_STATUS (WM_USER+3)

enum {
 ID_H=100,ID_M,ID_S,ID_MS,ID_RAND_MS_CHK,ID_RAND_MS,
 ID_BTN_COMBO,ID_TYPE_COMBO,ID_REPEAT_RADIO,ID_REPEAT_TIMES,ID_UNTIL_RADIO,
 ID_CUR_RADIO,ID_PICK_RADIO,ID_PICK_BTN,ID_X,ID_Y,ID_RAND_PX_CHK,ID_RAND_PX,
 ID_CUSTOM_CAPTURE,ID_CUSTOM_MODE,ID_CUSTOM_START,ID_CUSTOM_LABEL,
 ID_START,ID_STOP,ID_HOTKEY,ID_RECORD,ID_STATUS,
 ID_REC_RECORD,ID_REC_STOP,ID_REC_PLAY,ID_REC_CLEAR,ID_REC_CLOSE,ID_REC_STATUS,ID_REC_REPEAT_CHK,ID_REC_REPEAT,ID_REC_SAVE,ID_REC_LOAD,ID_REC_FILE,
 ID_HK_MAIN,ID_HK_CUSTOM,ID_HK_RECORD,ID_HK_PLAY,ID_HK_CLOSE,ID_HK_STATUS,ID_REC_HINT,
 ID_SEG_LEFT,ID_SEG_RIGHT,ID_SEG_MID,ID_SEG_SINGLE,ID_SEG_DOUBLE,ID_SEG_UNTIL,ID_SEG_TIMES,
 ID_SEG_CUR,ID_SEG_PICK,ID_SEG_CCLICK,ID_SEG_CDOUBLE,ID_SEG_CHOLD,ID_TOG_RANDMS,ID_TOG_RANDPX,ID_ABOUT_FB,ID_ABOUT_IG,ID_ABOUT_GH,ID_ABOUT_REPO
};
static int stRandMs=0,stButton=0,stType=0,stUntil=1,stPick=0,stRandPx=0,stCustomMode=2;

static HWND g_main=NULL,g_rec=NULL,g_hk=NULL,g_about=NULL;
static HINSTANCE g_inst;
static HFONT fTitle,fSection,fNormal,fSmall,fBtn,fEdit,fSub;
static HBRUSH brBg,brCard,brEdit;
static COLORREF cBg,cCard,cEdit,cText,cMuted,cAccent,cAccentDark,cTonal,cDanger,
 cBorder,cDisabled,cDangerFill,cPrimaryText;
/* White / light theme only (no dark theme, no toggle). Default palette
   stays as-is; About uses these same colours so it matches the main UI. */
static void applyThemeColors(void){
 cBg=RGB(246,247,251);cCard=RGB(255,255,255);cEdit=RGB(232,235,245);
 cText=RGB(24,27,38);cMuted=RGB(96,102,120);cAccent=RGB(70,90,158);
 cAccentDark=RGB(56,72,130);cTonal=RGB(227,231,245);cDanger=RGB(176,42,42);
 cBorder=RGB(226,229,240);cDisabled=RGB(224,228,238);cDangerFill=RGB(253,232,232);
 cPrimaryText=RGB(255,255,255);
 if(brBg)DeleteObject(brBg);if(brCard)DeleteObject(brCard);if(brEdit)DeleteObject(brEdit);
 brBg=CreateSolidBrush(cBg);brCard=CreateSolidBrush(cCard);brEdit=CreateSolidBrush(cEdit);
}
static int hotMain=VK_F6,hotCustom=VK_F7,hotRecord=VK_F8,hotPlay=VK_F6; /* playback shares F6 with main by default */
static volatile LONG mainRunning=0,customRunning=0,playRunning=0,recording=0;
static volatile LONG mainStop=0,customStop=0,playStop=0;
static int customType=0; /*0 key 1 mouse*/
static int customCode=VK_SPACE;
static int captureMode=0; /*1 pick 2 custom 3 hkMain 4 hkCustom 5 hkRecord 6 hkPlay*/
static void hkRefresh(void);
static HHOOK hookMouse=NULL,hookKey=NULL,recHookMouse=NULL,recHookKey=NULL;

typedef struct { long interval; int randMs; int button; int dbl; int until; long repeat; int pick; int x,y; int randPx; } MainCfg;
typedef struct { int type; int code; int mode; long interval; int randMs; int until; long repeat; } CustomCfg;

typedef struct { DWORD t; int type; int x,y; int code; int data; } RecEvent;
static RecEvent *recEvents=NULL; static size_t recCount=0,recCap=0; static DWORD recStart=0;
static CRITICAL_SECTION recLock;

static HWND ctl(HWND p,int id){return GetDlgItem(p,id);}
/* Flicker fix: never invalidate the whole window for a control change.
   Repainting the parent + every child at 60fps is what made the animation
   flicker/cut. Only the control(s) that actually changed get invalidated. */
static void invalCtl(HWND p,int id){HWND h=p?GetDlgItem(p,id):NULL;if(h)InvalidateRect(h,NULL,FALSE);}
static int getInt(HWND p,int id,int def){char b[64];GetWindowTextA(ctl(p,id),b,sizeof b);if(!b[0])return def;return atoi(b);}
static void setInt(HWND p,int id,int v){char b[64];wsprintfA(b,"%d",v);SetWindowTextA(ctl(p,id),b);}
static int randRange(int n){if(n<=0)return 0;return (rand()%(2*n+1))-n;}
static void sleepStop(long ms,volatile LONG*stop){while(ms>0&&!*stop){DWORD s=ms>5?5:(DWORD)ms;Sleep(s);ms-=s;}}
static void keyName(int vk,char*out,int n){
 UINT scan=MapVirtualKeyA(vk,MAPVK_VK_TO_VSC);
 LONG lp=(LONG)(scan<<16); if(vk>=VK_PRIOR&&vk<=VK_DOWN)lp|=(1<<24);
 if(!GetKeyNameTextA(lp,out,n))wsprintfA(out,"Key %d",vk);
}
static void hotkeyText(int vk,char*out,int n){keyName(vk,out,n);}
static void updateButtons(void){
 char a[128],b[128],n1[64],n2[64];hotkeyText(hotMain,n1,sizeof n1);hotkeyText(hotCustom,n2,sizeof n2);
 wsprintfA(a,"Start  (%s)",n1);wsprintfA(b,"Stop  (%s)",n1);
 if(g_main){SetWindowTextA(ctl(g_main,ID_START),a);SetWindowTextA(ctl(g_main,ID_STOP),b);
  EnableWindow(ctl(g_main,ID_START),!mainRunning&&!playRunning&&!recording);EnableWindow(ctl(g_main,ID_STOP),mainRunning||playRunning);
  char c[128];wsprintfA(c,"%s Custom  (%s)",customRunning?"Stop":"Start",n2);
  SetWindowTextA(ctl(g_main,ID_CUSTOM_START),c);invalCtl(g_main,ID_START);invalCtl(g_main,ID_STOP);invalCtl(g_main,ID_CUSTOM_START);}
}
static void setStatus(const char*s){if(g_main)SetWindowTextA(ctl(g_main,ID_STATUS),s);}
static void customLabel(void){
 char name[96],buf[192];
 if(customType==1)wsprintfA(name,"%s Mouse Button",customCode==0?"Left":customCode==1?"Right":"Middle");
 else keyName(customCode,name,sizeof name);
 wsprintfA(buf,"Selected:  %s",name);
 if(g_main)SetWindowTextA(ctl(g_main,ID_CUSTOM_LABEL),buf);
}
static void registerHotkeys(void){
 if(!g_main)return;
 UnregisterHotKey(g_main,1);UnregisterHotKey(g_main,2);UnregisterHotKey(g_main,3);UnregisterHotKey(g_main,4);
 /* Playback defaults to F6, the same key as main: register each distinct
    key once; WM_HOTKEY dispatches by key, so the shared F6 toggles
    playback when a recording is loaded, otherwise the auto clicker. */
 RegisterHotKey(g_main,1,MOD_NOREPEAT,hotMain);
 if(hotCustom!=hotMain)RegisterHotKey(g_main,2,MOD_NOREPEAT,hotCustom);
 if(hotRecord!=hotMain&&hotRecord!=hotCustom)RegisterHotKey(g_main,3,MOD_NOREPEAT,hotRecord);
 if(hotPlay!=hotMain&&hotPlay!=hotCustom&&hotPlay!=hotRecord)RegisterHotKey(g_main,4,MOD_NOREPEAT,hotPlay);
}
/* No settings persistence at all: nothing is written to disk anywhere.
   Every launch starts from these defaults. */
static void loadSettings(void){
 setInt(g_main,ID_H,0);setInt(g_main,ID_M,0);setInt(g_main,ID_S,0);setInt(g_main,ID_MS,100);
 stRandMs=0;setInt(g_main,ID_RAND_MS,40);
 stButton=0;stType=0;
 stUntil=1;setInt(g_main,ID_REPEAT_TIMES,1);
 stPick=0;
 setInt(g_main,ID_X,0);setInt(g_main,ID_Y,0);
 stRandPx=0;setInt(g_main,ID_RAND_PX,5);
 customType=0;customCode=VK_SPACE;
 stCustomMode=2;
 hotMain=VK_F6;hotCustom=VK_F7;hotRecord=VK_F8;hotPlay=VK_F6;
}
static void sendMouseButton(int btn,int down){
 INPUT in;ZeroMemory(&in,sizeof in);in.type=INPUT_MOUSE;
 in.mi.dwFlags=btn==0?(down?MOUSEEVENTF_LEFTDOWN:MOUSEEVENTF_LEFTUP):
               btn==1?(down?MOUSEEVENTF_RIGHTDOWN:MOUSEEVENTF_RIGHTUP):
                      (down?MOUSEEVENTF_MIDDLEDOWN:MOUSEEVENTF_MIDDLEUP);
 SendInput(1,&in,sizeof in);
}
static void sendKeyCode(int vk,int down){
 INPUT in;ZeroMemory(&in,sizeof in);in.type=INPUT_KEYBOARD;
 in.ki.wVk=(WORD)vk;in.ki.wScan=(WORD)MapVirtualKeyA(vk,MAPVK_VK_TO_VSC);
 in.ki.dwFlags=KEYEVENTF_SCANCODE|(down?0:KEYEVENTF_KEYUP);
 if(vk>=VK_PRIOR&&vk<=VK_DOWN)in.ki.dwFlags|=KEYEVENTF_EXTENDEDKEY;
 if(!in.ki.wScan)in.ki.dwFlags=down?0:KEYEVENTF_KEYUP;
 SendInput(1,&in,sizeof in);
}
static long readInterval(void){
 long t=((long)getInt(g_main,ID_H,0)*3600+getInt(g_main,ID_M,0)*60+getInt(g_main,ID_S,0))*1000L+getInt(g_main,ID_MS,0);
 return t<1?10:t;
}
static DWORD WINAPI mainThread(LPVOID p){
 MainCfg c=*(MainCfg*)p;free(p);long done=0;
 if(c.dbl==2){ /* hold mouse button */
  int x,y;
  if(c.pick){x=c.x;y=c.y;}else{POINT pt;GetCursorPos(&pt);x=pt.x;y=pt.y;}
  SetCursorPos(x,y);sendMouseButton(c.button,1);
  PostMessageA(g_main,WM_APP_STATUS,1,0);
  while(!mainStop)Sleep(10);
  sendMouseButton(c.button,0);
  InterlockedExchange(&mainRunning,0);PostMessageA(g_main,WM_APP_STATUS,1,1);return 0;
 }
 while(!mainStop&&(c.until||done<c.repeat)){
  int x,y;
  if(c.pick){x=c.x;y=c.y;}else{POINT pt;GetCursorPos(&pt);x=pt.x;y=pt.y;}
  if(c.randPx){x+=randRange(c.randPx);y+=randRange(c.randPx);}
  SetCursorPos(x,y);
  sendMouseButton(c.button,1);Sleep(15);sendMouseButton(c.button,0);
  if(c.dbl==1&&!mainStop){Sleep(60);sendMouseButton(c.button,1);Sleep(15);sendMouseButton(c.button,0);}
  done++;PostMessageA(g_main,WM_APP_STATUS,(WPARAM)done,0);
  if(!c.until&&done>=c.repeat)break;
  long wait=c.interval+(c.randMs?randRange(c.randMs):0);if(wait<1)wait=1;
  sleepStop(wait,&mainStop);
 }
 InterlockedExchange(&mainRunning,0);PostMessageA(g_main,WM_APP_STATUS,(WPARAM)done,1);return 0;
}
static void startMain(void){
 if(mainRunning||recording||playRunning)return;
 MainCfg*c=malloc(sizeof *c);
 c->interval=readInterval();
 c->randMs=stRandMs?getInt(g_main,ID_RAND_MS,0):0;
 c->button=stButton;c->dbl=stType; /*0 single 1 double 2 hold*/c->until=stUntil;
 c->repeat=getInt(g_main,ID_REPEAT_TIMES,1);if(c->repeat<1)c->repeat=1;
 c->pick=stPick;
 c->x=getInt(g_main,ID_X,0);c->y=getInt(g_main,ID_Y,0);
 c->randPx=stRandPx?getInt(g_main,ID_RAND_PX,0):0;
 mainStop=0;InterlockedExchange(&mainRunning,1);updateButtons();setStatus("Running...");
 CloseHandle(CreateThread(NULL,0,mainThread,c,0,NULL));
}
static void stopMain(void){mainStop=1;}
static void customPress(CustomCfg*c,int down){
 if(c->type==1)sendMouseButton(c->code,down);else sendKeyCode(c->code,down);
}
static DWORD WINAPI customThread(LPVOID p){
 CustomCfg c=*(CustomCfg*)p;free(p);long done=0;
 if(c.mode==2){ /* hold */
  customPress(&c,1);PostMessageA(g_main,WM_APP_CUSTOM_STATUS,0,0);
  while(!customStop)Sleep(10);
  customPress(&c,0);
 }else{
  while(!customStop&&(c.until||done<c.repeat)){
   customPress(&c,1);Sleep(20);customPress(&c,0);
   if(c.mode==1&&!customStop){Sleep(60);customPress(&c,1);Sleep(20);customPress(&c,0);}
   done++;PostMessageA(g_main,WM_APP_CUSTOM_STATUS,(WPARAM)done,0);
   if(!c.until&&done>=c.repeat)break;
   long wait=c.interval+(c.randMs?randRange(c.randMs):0);if(wait<1)wait=1;
   sleepStop(wait,&customStop);
  }
 }
 InterlockedExchange(&customRunning,0);PostMessageA(g_main,WM_APP_CUSTOM_STATUS,(WPARAM)done,1);return 0;
}
static void startCustom(void){
 if(customRunning)return;
 CustomCfg*c=malloc(sizeof *c);c->type=customType;c->code=customCode;
 c->mode=stType; /* follows Click Options Single/Double/Hold */
 c->interval=readInterval();
 c->randMs=stRandMs?getInt(g_main,ID_RAND_MS,0):0;
 c->until=stUntil;
 c->repeat=getInt(g_main,ID_REPEAT_TIMES,1);if(c->repeat<1)c->repeat=1;
 customStop=0;InterlockedExchange(&customRunning,1);updateButtons();
 CloseHandle(CreateThread(NULL,0,customThread,c,0,NULL));
}
static void stopCustom(void){customStop=1;}

/* ---------- Record and Play ---------- */
static void recAdd(int type,int x,int y,int code,int data){
 EnterCriticalSection(&recLock);
 if(recCount>=recCap){recCap=recCap?recCap*2:4096;recEvents=realloc(recEvents,recCap*sizeof(RecEvent));}
 if(recEvents&&recCount<500000){
  RecEvent*e=&recEvents[recCount++];e->t=GetTickCount()-recStart;e->type=type;e->x=x;e->y=y;e->code=code;e->data=data;
 }
 LeaveCriticalSection(&recLock);
}
static int pointInOurWindow(POINT pt){
 HWND h=WindowFromPoint(pt);if(!h)return 0;HWND root=GetAncestor(h,GA_ROOT);
 return root==g_main||root==g_rec||root==g_hk;
}
static LRESULT CALLBACK recMouseProc(int code,WPARAM wp,LPARAM lp){
 if(code>=0&&recording){
  MSLLHOOKSTRUCT*m=(MSLLHOOKSTRUCT*)lp;
  if(!(m->flags&LLMHF_INJECTED)&&!pointInOurWindow(m->pt)){
   if(wp==WM_MOUSEMOVE)recAdd(0,m->pt.x,m->pt.y,0,0);
   else if(wp==WM_LBUTTONDOWN)recAdd(1,m->pt.x,m->pt.y,0,0);
   else if(wp==WM_LBUTTONUP)recAdd(2,m->pt.x,m->pt.y,0,0);
   else if(wp==WM_RBUTTONDOWN)recAdd(1,m->pt.x,m->pt.y,1,0);
   else if(wp==WM_RBUTTONUP)recAdd(2,m->pt.x,m->pt.y,1,0);
   else if(wp==WM_MBUTTONDOWN)recAdd(1,m->pt.x,m->pt.y,2,0);
   else if(wp==WM_MBUTTONUP)recAdd(2,m->pt.x,m->pt.y,2,0);
   else if(wp==WM_MOUSEWHEEL)recAdd(3,m->pt.x,m->pt.y,0,(short)HIWORD(m->mouseData));
   else if(wp==WM_MOUSEHWHEEL)recAdd(6,m->pt.x,m->pt.y,0,(short)HIWORD(m->mouseData));
   else if(wp==WM_XBUTTONDOWN)recAdd(1,m->pt.x,m->pt.y,HIWORD(m->mouseData)==XBUTTON1?3:4,0);
   else if(wp==WM_XBUTTONUP)recAdd(2,m->pt.x,m->pt.y,HIWORD(m->mouseData)==XBUTTON1?3:4,0);
  }
 }
 return CallNextHookEx(recHookMouse,code,wp,lp);
}
static LRESULT CALLBACK recKeyProc(int code,WPARAM wp,LPARAM lp){
 if(code>=0&&recording){
  KBDLLHOOKSTRUCT*k=(KBDLLHOOKSTRUCT*)lp;
  HWND fg=GetForegroundWindow();
  if(!(k->flags&LLKHF_INJECTED)&&fg!=g_main&&fg!=g_rec&&fg!=g_hk
     &&(int)k->vkCode!=hotRecord&&(int)k->vkCode!=hotMain&&(int)k->vkCode!=hotCustom&&(int)k->vkCode!=hotPlay){
   int ext=(k->flags&LLKHF_EXTENDED)?1:0;
   if(wp==WM_KEYDOWN||wp==WM_SYSKEYDOWN)recAdd(4,0,0,(int)k->vkCode,(int)k->scanCode|(ext<<16));
   else if(wp==WM_KEYUP||wp==WM_SYSKEYUP)recAdd(5,0,0,(int)k->vkCode,(int)k->scanCode|(ext<<16));
  }
 }
 return CallNextHookEx(recHookKey,code,wp,lp);
}
static void recStatus(void){
 if(!g_rec)return;char b[256];
 DWORD dur=recCount?recEvents[recCount-1].t:0;
 wsprintfA(b,"%s   Events: %u   Duration: %lu.%03lu s",
  recording?"Recording...":playRunning?"Playing...":"Ready",
  (unsigned)recCount,dur/1000,dur%1000);
 SetWindowTextA(ctl(g_rec,ID_REC_STATUS),b);
 EnableWindow(ctl(g_rec,ID_REC_RECORD),!recording&&!playRunning);
 EnableWindow(ctl(g_rec,ID_REC_PLAY),!recording&&!playRunning&&recCount>0);
 EnableWindow(ctl(g_rec,ID_REC_CLEAR),!recording&&!playRunning&&recCount>0);
 EnableWindow(ctl(g_rec,ID_REC_STOP),recording||playRunning);
 EnableWindow(ctl(g_rec,ID_REC_SAVE),!recording&&!playRunning&&recCount>0);
 EnableWindow(ctl(g_rec,ID_REC_LOAD),!recording&&!playRunning);
 {char n1[64],n2[64],b2[192];keyName(hotPlay,n1,sizeof n1);keyName(hotRecord,n2,sizeof n2);
  SetWindowTextA(ctl(g_rec,ID_REC_PLAY),"Play");
  wsprintfA(b2,"Tip: %s record / stop,  %s play / stop playback.",n2,n1);
  SetWindowTextA(ctl(g_rec,ID_REC_HINT),b2);invalCtl(g_rec,ID_REC_PLAY);invalCtl(g_rec,ID_REC_HINT);}
 invalCtl(g_rec,ID_REC_STATUS);
 updateButtons();
}
static void startRecording(void){
 if(recording||playRunning)return;
 /* Record mode takes over: main auto clicker turns off so its clicks
    cannot interfere with the recording. */
 stopMain();
 EnterCriticalSection(&recLock);recCount=0;LeaveCriticalSection(&recLock);
 recStart=GetTickCount();InterlockedExchange(&recording,1);
 recHookMouse=SetWindowsHookExA(WH_MOUSE_LL,recMouseProc,g_inst,0);
 recHookKey=SetWindowsHookExA(WH_KEYBOARD_LL,recKeyProc,g_inst,0);
 setStatus("Recording... main auto clicker off.");
 recStatus();
}
static void stopRecording(void){
 if(!recording)return;InterlockedExchange(&recording,0);
 if(recHookMouse)UnhookWindowsHookEx(recHookMouse);recHookMouse=NULL;
 if(recHookKey)UnhookWindowsHookEx(recHookKey);recHookKey=NULL;
 if(!mainRunning&&!playRunning)setStatus("Ready.");
 recStatus();
}
static void playEvent(RecEvent*e){
 INPUT in;ZeroMemory(&in,sizeof in);
 int vx=GetSystemMetrics(SM_XVIRTUALSCREEN),vy=GetSystemMetrics(SM_YVIRTUALSCREEN);
 int vw=GetSystemMetrics(SM_CXVIRTUALSCREEN),vh=GetSystemMetrics(SM_CYVIRTUALSCREEN);
 if(e->type<=3||e->type==6){
  in.type=INPUT_MOUSE;
  in.mi.dx=vw>1?(LONG)((e->x-vx)*65535/(vw-1)):0;
  in.mi.dy=vh>1?(LONG)((e->y-vy)*65535/(vh-1)):0;
  in.mi.dwFlags=MOUSEEVENTF_MOVE|MOUSEEVENTF_ABSOLUTE|MOUSEEVENTF_VIRTUALDESK;
  if(e->type==1){in.mi.dwFlags|=e->code==0?MOUSEEVENTF_LEFTDOWN:e->code==1?MOUSEEVENTF_RIGHTDOWN:e->code==2?MOUSEEVENTF_MIDDLEDOWN:MOUSEEVENTF_XDOWN;
   if(e->code>=3)in.mi.mouseData=e->code==3?XBUTTON1:XBUTTON2;}
  else if(e->type==2){in.mi.dwFlags|=e->code==0?MOUSEEVENTF_LEFTUP:e->code==1?MOUSEEVENTF_RIGHTUP:e->code==2?MOUSEEVENTF_MIDDLEUP:MOUSEEVENTF_XUP;
   if(e->code>=3)in.mi.mouseData=e->code==3?XBUTTON1:XBUTTON2;}
  else if(e->type==3){in.mi.dwFlags|=MOUSEEVENTF_WHEEL;in.mi.mouseData=(DWORD)e->data;}
  else if(e->type==6){in.mi.dwFlags|=MOUSEEVENTF_HWHEEL;in.mi.mouseData=(DWORD)e->data;}
  SendInput(1,&in,sizeof in);
 }else{
  in.type=INPUT_KEYBOARD;in.ki.wVk=(WORD)e->code;in.ki.wScan=(WORD)(e->data&0xFFFF);
  in.ki.dwFlags=KEYEVENTF_SCANCODE|(e->type==5?KEYEVENTF_KEYUP:0)|((e->data>>16)?KEYEVENTF_EXTENDEDKEY:0);
  if(!in.ki.wScan)in.ki.dwFlags=e->type==5?KEYEVENTF_KEYUP:0;
  SendInput(1,&in,sizeof in);
 }
}
static DWORD WINAPI playThread(LPVOID p){
 long repeat=(long)(INT_PTR)p; /* -1 = play until stopped */
 EnterCriticalSection(&recLock);size_t n=recCount;
 RecEvent*copy=malloc((n?n:1)*sizeof(RecEvent));if(copy&&n)memcpy(copy,recEvents,n*sizeof(RecEvent));
 LeaveCriticalSection(&recLock);
 for(long r=0;(repeat<0||r<repeat)&&!playStop&&copy;r++){
  DWORD start=GetTickCount();
  for(size_t i=0;i<n&&!playStop;i++){
   DWORD target=start+copy[i].t;
   while(!playStop){DWORD now=GetTickCount();if((LONG)(target-now)<=0)break;Sleep((target-now)>5?5:(target-now));}
   if(!playStop)playEvent(&copy[i]);
  }
 }
 free(copy);InterlockedExchange(&playRunning,0);
 if(g_rec)PostMessageA(g_rec,WM_APP_REC_STATUS,0,0);
 if(g_main)PostMessageA(g_main,WM_APP_REC_STATUS,0,0);
 return 0;
}
static void startPlayback(void){
 if(playRunning||recording||!recCount)return;
 stopMain();
 long repeat=-1;
 if(!stUntil){repeat=g_main?getInt(g_main,ID_REPEAT_TIMES,1):1;if(repeat<1)repeat=1;} /* follows main window repeat */
 playStop=0;InterlockedExchange(&playRunning,1);setStatus("Playing recording...");recStatus();
 CloseHandle(CreateThread(NULL,0,playThread,(LPVOID)(INT_PTR)repeat,0,NULL));
}


/* ---------- Save / Load recording file (.acrec) ---------- */
#define REC_FILE_MAGIC "ACREC001"
typedef struct { char magic[8]; DWORD version; DWORD count; DWORD durationMs; } RecFileHeader;
static void recFileLabel(const char*path){
 if(!g_rec)return;
 const char*base=path?strrchr(path,'\\'):NULL;
 char b[MAX_PATH+32];
 if(path)wsprintfA(b,"File: %s",base?base+1:path);
 else wsprintfA(b,"No recording file loaded.");
 SetWindowTextA(ctl(g_rec,ID_REC_FILE),b);invalCtl(g_rec,ID_REC_FILE);
}
static void saveRecording(void){
 if(recording||playRunning||!recCount)return;
 char path[MAX_PATH]="recording.acrec";
 OPENFILENAMEA ofn;ZeroMemory(&ofn,sizeof ofn);
 ofn.lStructSize=sizeof ofn;ofn.hwndOwner=g_rec;
 ofn.lpstrFilter="Auto Clicker Recording (*.acrec)\0*.acrec\0All Files (*.*)\0*.*\0";
 ofn.lpstrFile=path;ofn.nMaxFile=sizeof path;
 ofn.lpstrDefExt="acrec";ofn.lpstrTitle="Save Recording";
 ofn.Flags=OFN_OVERWRITEPROMPT|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
 if(!GetSaveFileNameA(&ofn))return;
 EnterCriticalSection(&recLock);size_t n=recCount;
 RecEvent*copy=malloc((n?n:1)*sizeof(RecEvent));
 if(copy&&n)memcpy(copy,recEvents,n*sizeof(RecEvent));
 LeaveCriticalSection(&recLock);
 if(!copy){MessageBoxA(g_rec,"Could not save the recording.","Record & Play",MB_ICONERROR);return;}
 FILE*f=fopen(path,"wb");
 if(!f){free(copy);MessageBoxA(g_rec,"Could not create that file.","Record & Play",MB_ICONERROR);return;}
 RecFileHeader hdr;memcpy(hdr.magic,REC_FILE_MAGIC,8);
 hdr.version=1;hdr.count=(DWORD)n;hdr.durationMs=n?copy[n-1].t:0;
 int ok=fwrite(&hdr,sizeof hdr,1,f)==1&&(!n||fwrite(copy,sizeof(RecEvent),n,f)==n);
 fclose(f);free(copy);
 if(!ok){MessageBoxA(g_rec,"Saving failed.","Record & Play",MB_ICONERROR);return;}
 recFileLabel(path);recStatus();
}
static void loadRecording(void){
 if(recording||playRunning)return;
 char path[MAX_PATH]="";
 OPENFILENAMEA ofn;ZeroMemory(&ofn,sizeof ofn);
 ofn.lStructSize=sizeof ofn;ofn.hwndOwner=g_rec;
 ofn.lpstrFilter="Auto Clicker Recording (*.acrec)\0*.acrec\0All Files (*.*)\0*.*\0";
 ofn.lpstrFile=path;ofn.nMaxFile=sizeof path;
 ofn.lpstrDefExt="acrec";ofn.lpstrTitle="Load Recording";
 ofn.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
 if(!GetOpenFileNameA(&ofn))return;
 FILE*f=fopen(path,"rb");
 if(!f){MessageBoxA(g_rec,"Could not open that file.","Record & Play",MB_ICONERROR);return;}
 RecFileHeader hdr;
 if(fread(&hdr,sizeof hdr,1,f)!=1||memcmp(hdr.magic,REC_FILE_MAGIC,8)||hdr.version!=1||hdr.count>500000){
  fclose(f);MessageBoxA(g_rec,"That is not a valid Auto Clicker recording file.","Record & Play",MB_ICONERROR);return;}
 RecEvent*buf=malloc((hdr.count?hdr.count:1)*sizeof(RecEvent));
 if(!buf||(hdr.count&&fread(buf,sizeof(RecEvent),hdr.count,f)!=hdr.count)){
  free(buf);fclose(f);MessageBoxA(g_rec,"That recording file is damaged.","Record & Play",MB_ICONERROR);return;}
 fclose(f);
 for(DWORD i=0;i<hdr.count;i++)
  if(buf[i].type<0||buf[i].type>6){free(buf);
   MessageBoxA(g_rec,"That recording file is damaged.","Record & Play",MB_ICONERROR);return;}
 EnterCriticalSection(&recLock);
 free(recEvents);recEvents=buf;recCount=hdr.count;recCap=hdr.count?hdr.count:1;
 LeaveCriticalSection(&recLock);
 recFileLabel(path);recStatus();
}

/* ---------- Capture (pick / custom / hotkey) ---------- */
static void endCapture(void){
 captureMode=0;
 if(hookMouse)UnhookWindowsHookEx(hookMouse);hookMouse=NULL;
 if(hookKey)UnhookWindowsHookEx(hookKey);hookKey=NULL;
 registerHotkeys();updateButtons();
}
static LRESULT CALLBACK capMouseProc(int code,WPARAM wp,LPARAM lp){
 if(code>=0&&captureMode){
  MSLLHOOKSTRUCT*m=(MSLLHOOKSTRUCT*)lp;
  if(wp==WM_LBUTTONDOWN||wp==WM_RBUTTONDOWN||wp==WM_MBUTTONDOWN){
   if(captureMode==1){
    setInt(g_main,ID_X,(int)m->pt.x);setInt(g_main,ID_Y,(int)m->pt.y);
    stPick=1;invalCtl(g_main,ID_SEG_CUR);invalCtl(g_main,ID_SEG_PICK);
    setStatus("Location picked.");endCapture();return 1;
   }else if(captureMode==2){
    customType=1;customCode=wp==WM_LBUTTONDOWN?0:wp==WM_RBUTTONDOWN?1:2;
    customLabel();setStatus("Custom mouse button captured.");endCapture();return 1;
   }
  }
 }
 return CallNextHookEx(hookMouse,code,wp,lp);
}
static LRESULT CALLBACK capKeyProc(int code,WPARAM wp,LPARAM lp){
 if(code>=0&&captureMode&&(wp==WM_KEYDOWN||wp==WM_SYSKEYDOWN)){
  KBDLLHOOKSTRUCT*k=(KBDLLHOOKSTRUCT*)lp;int vk=(int)k->vkCode;
  if(vk==VK_ESCAPE){setStatus("Capture cancelled.");if(g_hk)SetWindowTextA(ctl(g_hk,ID_HK_STATUS),"Cancelled.");endCapture();return 1;}
  if(vk==VK_SHIFT||vk==VK_CONTROL||vk==VK_MENU||vk==VK_LWIN||vk==VK_RWIN)
   return CallNextHookEx(hookKey,code,wp,lp);
  if(captureMode==2){customType=0;customCode=vk;customLabel();setStatus("Custom key captured.");endCapture();return 1;}
  if(captureMode>=3){
   if(captureMode==3)hotMain=vk;else if(captureMode==4)hotCustom=vk;else if(captureMode==5)hotRecord=vk;else hotPlay=vk;
   endCapture();hkRefresh();if(g_rec)recStatus();
   if(g_hk){char n[64],b[128];keyName(vk,n,sizeof n);wsprintfA(b,"Hotkey set to %s",n);
    SetWindowTextA(ctl(g_hk,ID_HK_STATUS),b);invalCtl(g_hk,ID_HK_STATUS);}
   return 1;
  }
 }
 return CallNextHookEx(hookKey,code,wp,lp);
}
static void beginCapture(int mode){
 if(captureMode)endCapture();
 captureMode=mode;
 UnregisterHotKey(g_main,1);UnregisterHotKey(g_main,2);UnregisterHotKey(g_main,3);UnregisterHotKey(g_main,4);
 hookMouse=SetWindowsHookExA(WH_MOUSE_LL,capMouseProc,g_inst,0);
 hookKey=SetWindowsHookExA(WH_KEYBOARD_LL,capKeyProc,g_inst,0);
 if(mode==1)setStatus("Click anywhere on screen to pick location... (Esc cancels)");
 else if(mode==2)setStatus("Press any key or mouse button to capture... (Esc cancels)");
 else if(g_hk)SetWindowTextA(ctl(g_hk,ID_HK_STATUS),"Press a key... (Esc cancels)");
}

/* ---------- UI helpers ---------- */
static HWND mk(HWND p,const char*cls,const char*txt,DWORD style,int x,int y,int w,int h,int id,HFONT font){
 HWND hnd=CreateWindowExA(0,cls,txt,WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS|style,x,y,w,h,p,(HMENU)(INT_PTR)id,g_inst,NULL);
 SendMessageA(hnd,WM_SETFONT,(WPARAM)font,TRUE);return hnd;
}
static HWND label(HWND p,const char*t,int x,int y,int w,int h){return mk(p,"STATIC",t,SS_LEFT,x,y,w,h,-1,fNormal);}
static HWND muted(HWND p,const char*t,int x,int y,int w,int h){HWND hnd=mk(p,"STATIC",t,SS_LEFT,x,y,w,h,-1,fSub);(void)hnd;return hnd;}
static HWND section(HWND p,const char*t,int x,int y){return mk(p,"STATIC",t,SS_LEFT,x,y,260,20,-1,fSection);}
static RECT fieldRects[32];static int fieldCount=0;
static HWND edit(HWND p,int x,int y,int w,int id){
 if(fieldCount<32){RECT r={x,y,x+w,y+30};fieldRects[fieldCount++]=r;}
 return mk(p,"EDIT","0",ES_NUMBER|ES_CENTER,x+8,y+5,w-16,20,id,fEdit);}
static HWND btn(HWND p,const char*t,int x,int y,int w,int h,int id){return mk(p,"BUTTON",t,BS_OWNERDRAW,x,y,w,h,id,fBtn);}
static ULONG_PTR g_gdip=0;
static GpStatus gpRoundPath(GpPath**out,RECT r,int rad){
 if(rad>(r.right-r.left))rad=r.right-r.left;
 if(rad>(r.bottom-r.top))rad=r.bottom-r.top;
 if(rad<2)rad=2;
 GpPath*path=NULL;GdipCreatePath(FillModeAlternate,&path);
 float x=(float)r.left,y=(float)r.top,w=(float)(r.right-r.left-1),h=(float)(r.bottom-r.top-1),d=(float)rad;
 GdipAddPathArc(path,x,y,d,d,180,90);
 GdipAddPathArc(path,x+w-d,y,d,d,270,90);
 GdipAddPathArc(path,x+w-d,y+h-d,d,d,0,90);
 GdipAddPathArc(path,x,y+h-d,d,d,90,90);
 GdipClosePathFigure(path);*out=path;return Ok;
}
static ARGB argbOf(COLORREF c,int a){return ((ARGB)a<<24)|((ARGB)GetRValue(c)<<16)|((ARGB)GetGValue(c)<<8)|GetBValue(c);}
/* Liquid glass: soft shadow, translucent vertical gradient, bright top edge highlight */
static void drawRound(HDC dc,RECT r,int rad,COLORREF fill,COLORREF border){
 if(g_gdip){
  GpGraphics*g=NULL;
  if(GdipCreateFromHDC(dc,&g)==Ok&&g){
   GdipSetSmoothingMode(g,SmoothingModeAntiAlias);
   GdipSetPixelOffsetMode(g,PixelOffsetModeHalf);
   /* soft layered shadow */
   for(int i=2;i>=1;i--){
    RECT sr={r.left+1,r.top+i+1,r.right+1,r.bottom+i+1};
    GpPath*sp=NULL;gpRoundPath(&sp,sr,rad);
    GpSolidFill*sb=NULL;GdipCreateSolidFill(argbOf(RGB(30,38,70),17),&sb);
    GdipFillPath(g,(GpBrush*)sb,sp);
    GdipDeleteBrush((GpBrush*)sb);GdipDeletePath(sp);
   }
   GpPath*path=NULL;gpRoundPath(&path,r,rad);
   /* Flat solid fill (no gradient/sheen): labels and edits paint an opaque
      solid background for sharp ClearType, and over a gradient that showed
      as a white rectangle under the text. Solid fill matches exactly, so
      no box is visible. Depth comes from shadow + border + top highlight. */
   {GpSolidFill*br=NULL;GdipCreateSolidFill(argbOf(fill,255),&br);
    GdipFillPath(g,(GpBrush*)br,path);GdipDeleteBrush((GpBrush*)br);}
   /* border + top highlight edge */
   GpPen*pen=NULL;GdipCreatePen1(argbOf(border,200),1.0f,UnitPixel,&pen);
   GdipDrawPath(g,pen,path);GdipDeletePen(pen);
   int inset=rad/2+4; if(inset<8)inset=8;
   GpPen*hi=NULL;GdipCreatePen1(argbOf(RGB(255,255,255),120),1.0f,UnitPixel,&hi);
   GdipDrawLine(g,hi,(float)(r.left+inset),(float)(r.top+1),(float)(r.right-inset),(float)(r.top+1));
   GdipDeletePen(hi);
   GdipDeletePath(path);GdipDeleteGraphics(g);
   return;
  }
 }
 HBRUSH b=CreateSolidBrush(fill);HPEN pen=CreatePen(PS_SOLID,1,border);
 HGDIOBJ ob=SelectObject(dc,b),op=SelectObject(dc,pen);
 RoundRect(dc,r.left,r.top,r.right,r.bottom,rad,rad);
 SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(b);DeleteObject(pen);
}
static void gpFillPoly(GpGraphics*g,GpBrush*br,const GpPointF*pts,int n){
 GpPath*p=NULL;if(GdipCreatePath(FillModeAlternate,&p)!=Ok||!p)return;
 GdipAddPathLine2(p,pts,n);GdipClosePathFigure(p);GdipFillPath(g,br,p);GdipDeletePath(p);}
static void gpStrokePoly(GpGraphics*g,GpPen*pen,const GpPointF*pts,int n,int close){
 GpPath*p=NULL;if(GdipCreatePath(FillModeAlternate,&p)!=Ok||!p)return;
 GdipAddPathLine2(p,pts,n);if(close)GdipClosePathFigure(p);
 GdipDrawPath(g,pen,p);GdipDeletePath(p);}
/* Root-cause fix for black About/Record windows: they are created hidden
   and were shown with AnimateWindow, which snapshots the window before its
   first WM_PAINT. WM_ERASEBKGND used to return 1 without painting, so the
   snapshot background stayed black and only the child controls (which paint
   themselves) showed as white strips. Now erase actually fills the same
   light background as the main window, and the popups are shown normally
   (forced repaint) with a layered alpha fade instead of AnimateWindow. */
static LRESULT eraseBg(HWND hwnd,WPARAM wp){
 RECT rc;GetClientRect(hwnd,&rc);FillRect((HDC)wp,&rc,brBg);return 1;
}
#define FADE_TIMER 998
static int fadeAlphaAbout=255,fadeAlphaRec=255;
static void fadeTick(HWND hwnd,int*alpha){
 *alpha+=32;if(*alpha>=255){*alpha=255;KillTimer(hwnd,FADE_TIMER);}
 SetLayeredWindowAttributes(hwnd,0,(BYTE)*alpha,LWA_ALPHA);
}
static void showWithFade(HWND hwnd,int*alpha){
 *alpha=0;SetLayeredWindowAttributes(hwnd,0,0,LWA_ALPHA);
 ShowWindow(hwnd,SW_SHOW);
 InvalidateRect(hwnd,NULL,TRUE);UpdateWindow(hwnd); /* paint light bg+card before fading in */
 SetTimer(hwnd,FADE_TIMER,15,NULL);
}
static RECT cardsMain[]={{14,58,426,174},{14,180,426,318},{14,324,426,424},{14,430,426,534}};
static void paintCards(HWND hwnd,RECT*cards,int n){
 PAINTSTRUCT ps;HDC hdc=BeginPaint(hwnd,&ps);RECT rc;GetClientRect(hwnd,&rc);
 HDC dc=CreateCompatibleDC(hdc);
 HBITMAP bmp=CreateCompatibleBitmap(hdc,rc.right,rc.bottom);
 HGDIOBJ obmp=SelectObject(dc,bmp);
 FillRect(dc,&rc,brBg);
 for(int i=0;i<n;i++)drawRound(dc,cards[i],20,cCard,cBorder);
 if(hwnd==g_about){
  /* PC/monitor icon in a tonal chip beside the "Auto Clicker" title,
     same style as the main window header chip. */
  RECT chip={66,18,102,54};drawRound(dc,chip,11,cTonal,cTonal);
  if(g_gdip){GpGraphics*g=NULL;
   if(GdipCreateFromHDC(dc,&g)==Ok&&g){
    GdipSetSmoothingMode(g,SmoothingModeAntiAlias);
    GdipSetPixelOffsetMode(g,PixelOffsetModeHalf);
    GpPen*mp=NULL;GdipCreatePen1(argbOf(cAccent,255),2.4f,UnitPixel,&mp);
    if(mp){GdipSetPenLineJoin(mp,LineJoinRound);
     GdipSetPenStartCap(mp,LineCapRound);GdipSetPenEndCap(mp,LineCapRound);
     RECT scr={74,26,95,43};GpPath*sp=NULL;gpRoundPath(&sp,scr,5);
     if(sp){GdipDrawPath(g,mp,sp);GdipDeletePath(sp);}
     GdipDrawLine(g,mp,84.5f,43.0f,84.5f,47.5f);
     GdipDrawLine(g,mp,78.0f,48.5f,91.0f,48.5f);
     GdipDeletePen(mp);}
    GpSolidFill*db=NULL;GdipCreateSolidFill(argbOf(cAccent,255),&db);
    GdipFillEllipse(g,(GpBrush*)db,82.8f,32.8f,3.4f,3.4f);
    if(db)GdipDeleteBrush((GpBrush*)db);
    GdipDeleteGraphics(g);}}
 }
 if(hwnd==g_main){
  RECT chip={14,10,54,50};drawRound(dc,chip,12,cTonal,cTonal);
  /* cursor glyph in chip (GDI+ anti-aliased, not jagged GDI Polygon) */
  if(g_gdip){GpGraphics*g=NULL;
   if(GdipCreateFromHDC(dc,&g)==Ok&&g){
    GdipSetSmoothingMode(g,SmoothingModeAntiAlias);
    GdipSetPixelOffsetMode(g,PixelOffsetModeHalf);
    GpPointF pt[7]={{27,18},{27,42},{33,36},{37,45},{41,43},{38,35},{47,35}};
    GpSolidFill*fb=NULL;GdipCreateSolidFill(argbOf(cText,255),&fb);
    GpPen*op2=NULL;GdipCreatePen1(argbOf(cText,255),1.6f,UnitPixel,&op2);
    if(op2)GdipSetPenLineJoin(op2,LineJoinRound);
    gpFillPoly(g,(GpBrush*)fb,pt,7);gpStrokePoly(g,op2,pt,7,1);
    if(op2)GdipDeletePen(op2);
    if(fb)GdipDeleteBrush((GpBrush*)fb);
    GdipDeleteGraphics(g);}}
  for(int i=0;i<fieldCount;i++)drawRound(dc,fieldRects[i],15,cEdit,cEdit);
 }
 BitBlt(hdc,0,0,rc.right,rc.bottom,dc,0,0,SRCCOPY); /* full client: a partial rcPaint left unpainted (black) areas */
 SelectObject(dc,obmp);DeleteObject(bmp);DeleteDC(dc);
 EndPaint(hwnd,&ps);
}
/* Button icons: GDI+ vector shapes, anti-aliased at exact device pixels
   (plain GDI Polygon/Ellipse/LineTo has no AA and looked jagged). */
static void drawBtnIcon(HDC dc,int id,const char*txt,int cx,int cy,COLORREF col){
 if(!g_gdip)return;
 GpGraphics*g=NULL;if(GdipCreateFromHDC(dc,&g)!=Ok||!g)return;
 GdipSetSmoothingMode(g,SmoothingModeAntiAlias);
 GdipSetPixelOffsetMode(g,PixelOffsetModeHalf);
 float x=(float)cx,y=(float)cy;
 GpSolidFill*br=NULL;GdipCreateSolidFill(argbOf(col,255),&br);
 GpPen*pen=NULL;GdipCreatePen1(argbOf(col,255),1.8f,UnitPixel,&pen);
 if(pen){GdipSetPenLineJoin(pen,LineJoinRound);
  GdipSetPenStartCap(pen,LineCapRound);GdipSetPenEndCap(pen,LineCapRound);}
 if(id==ID_ABOUT_FB){ /* Facebook logo: UI-accent circle, white f */
  GpSolidFill*fb=NULL;GdipCreateSolidFill(argbOf(cAccent,255),&fb);
  GdipFillEllipse(g,(GpBrush*)fb,x-13.0f,y-13.0f,26.0f,26.0f);
  if(fb)GdipDeleteBrush((GpBrush*)fb);
  GpPen*wp=NULL;GdipCreatePen1(argbOf(RGB(255,255,255),255),3.4f,UnitPixel,&wp);
  if(wp){GdipSetPenStartCap(wp,LineCapRound);GdipSetPenEndCap(wp,LineCapRound);
   GdipDrawLine(g,wp,x+3.5f,y-8.0f,x+0.5f,y-8.0f);
   GdipDrawLine(g,wp,x+0.5f,y-8.0f,x+0.5f,y+10.0f);
   GdipDrawLine(g,wp,x-3.5f,y-2.5f,x+4.0f,y-2.5f);
   GdipDeletePen(wp);}
 }
 else if(id==ID_ABOUT_IG){ /* Instagram logo: UI-accent squircle, white camera */
  RECT ir={cx-13,cy-13,cx+14,cy+14};GpPath*ip=NULL;gpRoundPath(&ip,ir,16);
  GpSolidFill*gb=NULL;GdipCreateSolidFill(argbOf(cAccent,255),&gb);
  if(ip&&gb)GdipFillPath(g,(GpBrush*)gb,ip);
  if(gb)GdipDeleteBrush((GpBrush*)gb); if(ip)GdipDeletePath(ip);
  GpPen*wp=NULL;GdipCreatePen1(argbOf(RGB(255,255,255),255),2.2f,UnitPixel,&wp);
  if(wp){GdipSetPenLineJoin(wp,LineJoinRound);
   RECT cr={cx-8,cy-8,cx+9,cy+9};GpPath*cp=NULL;gpRoundPath(&cp,cr,11);
   if(cp){GdipDrawPath(g,wp,cp);GdipDeletePath(cp);}
   GdipDrawEllipse(g,wp,x-4.0f,y-4.0f,8.0f,8.0f);
   GdipDeletePen(wp);}
  GpSolidFill*wb=NULL;GdipCreateSolidFill(argbOf(RGB(255,255,255),255),&wb);
  GdipFillEllipse(g,(GpBrush*)wb,x+4.2f,y-7.2f,3.0f,3.0f);
  if(wb)GdipDeleteBrush((GpBrush*)wb);
 }
 else if(id==ID_ABOUT_GH||id==ID_ABOUT_REPO){ /* GitHub: Material accent squircle (like FB/IG), white octocat mark */
  RECT gr={cx-13,cy-13,cx+14,cy+14};GpPath*gp=NULL;gpRoundPath(&gp,gr,16);
  GpSolidFill*gb=NULL;GdipCreateSolidFill(argbOf(cAccent,255),&gb);
  if(gp&&gb)GdipFillPath(g,(GpBrush*)gb,gp);
  if(gb)GdipDeleteBrush((GpBrush*)gb); if(gp)GdipDeletePath(gp);
  GpSolidFill*wb=NULL;GdipCreateSolidFill(argbOf(RGB(255,255,255),255),&wb);
  GpPen*wp=NULL;GdipCreatePen1(argbOf(RGB(255,255,255),255),2.6f,UnitPixel,&wp);
  if(wp){GdipSetPenLineJoin(wp,LineJoinRound);GdipSetPenStartCap(wp,LineCapRound);GdipSetPenEndCap(wp,LineCapRound);}
  if(wb){
   /* ears */
   GpPointF earL[3]={{x-6.8f,y-3.8f},{x-7.8f,y-9.2f},{x-2.6f,y-6.8f}};
   GpPointF earR[3]={{x+6.8f,y-3.8f},{x+7.8f,y-9.2f},{x+2.6f,y-6.8f}};
   gpFillPoly(g,(GpBrush*)wb,earL,3);gpFillPoly(g,(GpBrush*)wb,earR,3);
   if(wp){gpStrokePoly(g,wp,earL,3,1);gpStrokePoly(g,wp,earR,3,1);}
   /* head */
   GdipFillEllipse(g,(GpBrush*)wb,x-7.6f,y-7.8f,15.2f,13.6f);
   /* body / tentacle tail */
   GpPointF body[7]={{x-3.4f,y+3.2f},{x+3.4f,y+3.2f},{x+2.8f,y+10.6f},{x+0.9f,y+8.6f},{x-0.9f,y+8.6f},{x-2.8f,y+10.6f},{x-3.4f,y+3.2f}};
   gpFillPoly(g,(GpBrush*)wb,body,7);
   if(wp)gpStrokePoly(g,wp,body,7,1);
   GdipDeleteBrush((GpBrush*)wb);}
  if(wp)GdipDeletePen(wp);
  /* eyes cut out in accent */
  GpSolidFill*eb=NULL;GdipCreateSolidFill(argbOf(cAccent,255),&eb);
  if(eb){GdipFillEllipse(g,(GpBrush*)eb,x-4.6f,y-2.6f,2.6f,3.4f);
   GdipFillEllipse(g,(GpBrush*)eb,x+2.0f,y-2.6f,2.6f,3.4f);
   GdipDeleteBrush((GpBrush*)eb);}
 }
 int play=(id==ID_START||id==ID_REC_PLAY||(id==ID_CUSTOM_START&&txt[0]=='S'&&txt[1]=='t'&&txt[2]=='a'));
 int stop=(id==ID_STOP||id==ID_REC_STOP||(id==ID_CUSTOM_START&&!play));
 if(play){GpPointF pt[3]={{x-4.5f,y-6.5f},{x-4.5f,y+6.5f},{x+6.5f,y}};
  gpFillPoly(g,(GpBrush*)br,pt,3);gpStrokePoly(g,pen,pt,3,1);}
 else if(stop){RECT r={cx-5,cy-5,cx+6,cy+6};GpPath*p=NULL;gpRoundPath(&p,r,5);
  if(p){GdipFillPath(g,(GpBrush*)br,p);GdipDeletePath(p);}}
 else if(id==ID_RECORD||id==ID_REC_RECORD){
  GdipFillEllipse(g,(GpBrush*)br,x-6.5f,y-6.5f,13.0f,13.0f);}
 else if(id==ID_HOTKEY){ /* gear */
  for(int i=0;i<8;i++){double a=i*0.7853981633974483;
   GdipDrawLine(g,pen,x+(float)(6.5*cos(a)),y+(float)(6.5*sin(a)),
                     x+(float)(9.0*cos(a)),y+(float)(9.0*sin(a)));}
  GdipDrawEllipse(g,pen,x-5.5f,y-5.5f,11.0f,11.0f);
  GdipFillEllipse(g,(GpBrush*)br,x-2.0f,y-2.0f,4.0f,4.0f);}
 else if(id==ID_PICK_BTN||id==ID_CUSTOM_CAPTURE){ /* crosshair */
  GdipDrawEllipse(g,pen,x-6.5f,y-6.5f,13.0f,13.0f);
  GdipDrawLine(g,pen,x-10.0f,y,x-3.5f,y);GdipDrawLine(g,pen,x+3.5f,y,x+10.0f,y);
  GdipDrawLine(g,pen,x,y-10.0f,x,y-3.5f);GdipDrawLine(g,pen,x,y+3.5f,x,y+10.0f);}
 else if(id==ID_REC_SAVE){ /* down arrow into tray */
  GdipDrawLine(g,pen,x,y-8.0f,x,y+3.0f);
  GdipDrawLine(g,pen,x-4.5f,y-1.5f,x,y+3.0f);
  GdipDrawLine(g,pen,x+4.5f,y-1.5f,x,y+3.0f);
  GdipDrawLine(g,pen,x-8.0f,y+7.5f,x+8.0f,y+7.5f);}
 else if(id==ID_REC_LOAD){ /* up arrow out of tray */
  GdipDrawLine(g,pen,x,y+3.0f,x,y-8.0f);
  GdipDrawLine(g,pen,x-4.5f,y-3.5f,x,y-8.0f);
  GdipDrawLine(g,pen,x+4.5f,y-3.5f,x,y-8.0f);
  GdipDrawLine(g,pen,x-8.0f,y+7.5f,x+8.0f,y+7.5f);}
 else if(id==ID_REC_CLEAR){ /* trash */
  GdipDrawLine(g,pen,x-7.0f,y-6.0f,x+7.0f,y-6.0f);
  GdipDrawLine(g,pen,x-3.0f,y-8.5f,x+3.0f,y-8.5f);
  GpPointF pt[4]={{x-5.5f,y-4.0f},{x+5.5f,y-4.0f},{x+4.5f,y+8.0f},{x-4.5f,y+8.0f}};
  gpStrokePoly(g,pen,pt,4,1);
  GdipDrawLine(g,pen,x,y-1.0f,x,y+5.0f);}
 else if(id==ID_REC_CLOSE||id==ID_HK_CLOSE){
  GdipDrawLine(g,pen,x-5.0f,y-5.0f,x+5.0f,y+5.0f);
  GdipDrawLine(g,pen,x+5.0f,y-5.0f,x-5.0f,y+5.0f);}
 if(pen)GdipDeletePen(pen);
 if(br)GdipDeleteBrush((GpBrush*)br);
 GdipDeleteGraphics(g);
}
static int segSelected(int id){
 switch(id){
  case ID_SEG_LEFT:return stButton==0;case ID_SEG_RIGHT:return stButton==1;case ID_SEG_MID:return stButton==2;
  case ID_SEG_SINGLE:return stType==0;case ID_SEG_DOUBLE:return stType==1;case ID_SEG_CHOLD:return stType==2;
  case ID_SEG_UNTIL:return stUntil;case ID_SEG_TIMES:return !stUntil;
  case ID_SEG_CUR:return !stPick;case ID_SEG_PICK:return stPick;
  case ID_SEG_CCLICK:return 0;case ID_SEG_CDOUBLE:return 0;
 }return 0;}
static int isSeg(int id){return id>=ID_SEG_LEFT&&id<=ID_SEG_CHOLD;}
static int insideCard(HWND h);

/* ---------- Smooth animations (60fps timer, ease-out cubic) ---------- */
#define ANIM_MS 360 /* toggle: longer, springy */
#define ANIM_TIMER 999
typedef struct{int from,to;DWORD start;int active;} SegAnim;
static SegAnim segAnims[4];
typedef struct{int id;float from,to;DWORD start;int active;} TogAnim;
static TogAnim togAnims[2]={{ID_TOG_RANDMS,0,0,0,0},{ID_TOG_RANDPX,0,0,0,0}};
static int segGroupOf(int id,int*idx){
 static const int g[4][3]={{ID_SEG_LEFT,ID_SEG_RIGHT,ID_SEG_MID},
  {ID_SEG_SINGLE,ID_SEG_DOUBLE,ID_SEG_CHOLD},
  {ID_SEG_UNTIL,ID_SEG_TIMES,0},{ID_SEG_CUR,ID_SEG_PICK,0}};
 for(int i=0;i<4;i++)for(int j=0;j<3;j++)if(g[i][j]==id){*idx=j;return i;}
 return -1;
}
static float easeOutCubic(float t){if(t<0)t=0;if(t>1)t=1;float u=1-t;return 1-u*u*u;}
/* Spring with a gentle overshoot past the target, then settle.
   c1 controls how far it overshoots (~4% here, stays inside the track). */
static float springEase(float t){if(t<0)t=0;if(t>1)t=1;float u=t-1;
 return 1+2.35f*u*u*u+1.35f*u*u;}
static float clamp01(float t){return t<0?0:t>1?1:t;}
/* Segmented pop scale: grows fast from 66% to full size, then bounces
   (dips to ~94%) and settles back to 100% -- all inside the pill, so
   nothing ever spills into the neighbouring segment / white barrier. */
static float popScale(float t){
 if(t<=0)return 0.66f;
 if(t>=1)return 1.0f;
 if(t<0.45f)return 0.66f+0.34f*easeOutCubic(t/0.45f);
 float u=(t-0.45f)/0.55f;
 return 1.0f-0.06f*(float)sin(3.14159265*u)*(1.0f-0.4f*u);
}
/* Raw 0..1 progress; callers apply their own easing. */
static float animProgress(DWORD start,int*done){
 float t=(GetTickCount()-start)/(float)ANIM_MS;
 if(t>=1){*done=1;return 1;} *done=0; return t;
}
#define SEG_ANIM_MS 340 /* segmented pop + bounce settle */
static float segProgress(DWORD start,int*done){
 float t=(GetTickCount()-start)/(float)SEG_ANIM_MS;
 if(t>=1){*done=1;return 1;} *done=0; return t;
}
static COLORREF lerpColor(COLORREF a,COLORREF b,float t){
 return RGB((int)(GetRValue(a)+(GetRValue(b)-GetRValue(a))*t),
            (int)(GetGValue(a)+(GetGValue(b)-GetGValue(a))*t),
            (int)(GetBValue(a)+(GetBValue(b)-GetBValue(a))*t));
}
static void startSegAnim(HWND parent,int clickedId){
 int idx;int grp=segGroupOf(clickedId,&idx);if(grp<0)return;
 int cur=-1;
 static const int g[4][3]={{ID_SEG_LEFT,ID_SEG_RIGHT,ID_SEG_MID},
  {ID_SEG_SINGLE,ID_SEG_DOUBLE,ID_SEG_CHOLD},
  {ID_SEG_UNTIL,ID_SEG_TIMES,0},{ID_SEG_CUR,ID_SEG_PICK,0}};
 for(int j=0;j<3;j++)if(g[grp][j]&&segSelected(g[grp][j]))cur=j;
 if(cur<0||cur==idx)return;
 segAnims[grp].from=cur;segAnims[grp].to=idx;
 segAnims[grp].start=GetTickCount();segAnims[grp].active=1;
 SetTimer(parent,ANIM_TIMER,16,NULL); /* ~60fps */
}
static void startTogAnim(HWND parent,int id,int curOn){
 for(int i=0;i<2;i++)if(togAnims[i].id==id){
  togAnims[i].from=curOn?1.0f:0.0f;togAnims[i].to=curOn?0.0f:1.0f;
  togAnims[i].start=GetTickCount();togAnims[i].active=1;
  SetTimer(parent,ANIM_TIMER,16,NULL);return;}
}
static const int segGroups[4][3]={{ID_SEG_LEFT,ID_SEG_RIGHT,ID_SEG_MID},
 {ID_SEG_SINGLE,ID_SEG_DOUBLE,ID_SEG_CHOLD},
 {ID_SEG_UNTIL,ID_SEG_TIMES,0},{ID_SEG_CUR,ID_SEG_PICK,0}};
static void animTick(HWND hwnd){
 int any=0;
 for(int i=0;i<4;i++)if(segAnims[i].active){
  int done;segProgress(segAnims[i].start,&done);
  if(done)segAnims[i].active=0;else any=1;
  /* only this group's pills repaint (incl. final frame), nothing else */
  for(int j=0;j<3;j++)if(segGroups[i][j])invalCtl(hwnd,segGroups[i][j]);}
 for(int i=0;i<2;i++)if(togAnims[i].active){
  int done;animProgress(togAnims[i].start,&done);
  if(done)togAnims[i].active=0;else any=1;
  invalCtl(hwnd,togAnims[i].id);}
 if(!any)KillTimer(hwnd,ANIM_TIMER);
}
static LRESULT drawButton(LPARAM lp){
 DRAWITEMSTRUCT*d=(DRAWITEMSTRUCT*)lp;char txt[128];GetWindowTextA(d->hwndItem,txt,sizeof txt);
 /* Owner-draw: collapse the mnemonic escape "&&" to a single "&" BEFORE
    measuring, otherwise "Record && Play" measures one "&" too wide and
    the label sits off-centre. Drawn with DT_NOPREFIX below. */
 {char*rd=txt,*wr=txt;while(*rd){if(rd[0]=='&'&&rd[1]=='&')rd++;*wr++=*rd++;}*wr=0;}
 /* Double buffer: the whole pill (fill, shadow, highlight, icon, text) is
    composed off-screen and blitted in one go. Drawing those steps straight
    to the screen DC showed every intermediate frame = flicker. */
 HDC screenDC=d->hDC;
 int bw2=d->rcItem.right-d->rcItem.left,bh2=d->rcItem.bottom-d->rcItem.top;
 HDC memDC=CreateCompatibleDC(screenDC);
 HBITMAP memBmp=CreateCompatibleBitmap(screenDC,bw2>0?bw2:1,bh2>0?bh2:1);
 HGDIOBJ oldBmp=SelectObject(memDC,memBmp);
 SetViewportOrgEx(memDC,-d->rcItem.left,-d->rcItem.top,NULL);
 d->hDC=memDC;
 int id=GetDlgCtrlID(d->hwndItem);int h=d->rcItem.bottom-d->rcItem.top;
 int primary=(id==ID_START||id==ID_CUSTOM_START||id==ID_REC_RECORD||id==ID_REC_PLAY);
 int danger=(id==ID_STOP||id==ID_REC_STOP);
 int seg=isSeg(id),sel=seg&&segSelected(id);
 int tog=(id==ID_TOG_RANDMS||id==ID_TOG_RANDPX);
 int togOn=id==ID_TOG_RANDMS?stRandMs:stRandPx;
 FillRect(d->hDC,&d->rcItem,insideCard(d->hwndItem)?brCard:brBg);
 COLORREF fill=!IsWindowEnabled(d->hwndItem)?cDisabled:
  (d->itemState&ODS_SELECTED)&&!seg?cAccentDark:primary||sel?cAccent:danger?cDangerFill:seg?cEdit:cTonal;
 COLORREF tc=(primary||sel)&&IsWindowEnabled(d->hwndItem)?cPrimaryText:
  danger&&IsWindowEnabled(d->hwndItem)?cDanger:cText;
 if(!IsWindowEnabled(d->hwndItem))tc=cMuted;
 if(tog){
  /* Material switch + label, no pill background */
  float tv=togOn?1.0f:0.0f;      /* colour value, clamped 0..1 */
  float pos=tv;                   /* knob position, may overshoot a touch */
  float stretch=0;                /* jelly stretch mid-flight */
  int dir=0;
  for(int i=0;i<2;i++)if(togAnims[i].id==id&&togAnims[i].active){
   int done;float raw=animProgress(togAnims[i].start,&done);
   float sp=springEase(raw);
   pos=togAnims[i].from+(togAnims[i].to-togAnims[i].from)*sp;
   tv=clamp01(togAnims[i].from+(togAnims[i].to-togAnims[i].from)*easeOutCubic(raw));
   stretch=(float)sin(3.14159265*raw);
   dir=togAnims[i].to>togAnims[i].from?1:-1;}
  RECT tr={d->rcItem.left,d->rcItem.top+3,d->rcItem.left+42,d->rcItem.top+27};
  COLORREF track=lerpColor(cEdit,cAccent,tv);
  drawRound(d->hDC,tr,24,track,lerpColor(cBorder,cAccent,tv));
  int kx=tr.left+3+(int)((tr.right-22-(tr.left+3))*pos+0.5f);
  int extra=(int)(5.0f*stretch+0.5f);
  int squash=(int)(1.5f*stretch+0.5f);
  RECT kr={kx,tr.top+3+squash,kx+18,tr.bottom-3-squash};
  /* stretch trails behind the direction of travel (jelly thumb),
     so the knob never pushes past the end of the track */
  if(dir>0)kr.left-=extra; else if(dir<0)kr.right+=extra;
  if(kr.left<tr.left+1)kr.left=tr.left+1;
  if(kr.right>tr.right-1)kr.right=tr.right-1;
  COLORREF knob=lerpColor(cMuted,cPrimaryText,tv);
  drawRound(d->hDC,kr,18,knob,knob);
  SetBkMode(d->hDC,TRANSPARENT);SetTextColor(d->hDC,cText);SelectObject(d->hDC,fNormal);
  RECT lr={d->rcItem.left+50,d->rcItem.top,d->rcItem.right,d->rcItem.bottom};
  DrawTextA(d->hDC,txt,-1,&lr,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);
  BitBlt(screenDC,d->rcItem.left,d->rcItem.top,bw2,bh2,memDC,d->rcItem.left,d->rcItem.top,SRCCOPY);
  d->hDC=screenDC;SelectObject(memDC,oldBmp);DeleteObject(memBmp);DeleteDC(memDC);
  return TRUE;
 }
 /* Inset the pill inside the control rect: owner-draw DC is clipped to
    rcItem, so a pill filling it entirely clips the drop shadow (bottom
    Record/Hotkey buttons looked cut off). Leave room for the shadow. */
 int press=((d->itemState&ODS_SELECTED)&&!seg)?2:0;
 int textDy=0; /* label hop during segmented pop */
 RECT pr={d->rcItem.left+1+press,d->rcItem.top+1+press/2,d->rcItem.right-1-press,d->rcItem.bottom-3-press/2};
 if(seg){
  /* Material pop INSIDE each pill: the newly selected pill's accent
     scales up from its own centre (66% -> 100% with a bounce settle)
     while fading in; the old pill's accent shrinks and fades out in place.
     Nothing slides across into the neighbouring pill, so no half-cut
     highlight or white barrier is ever visible between segments. */
  drawRound(d->hDC,pr,pr.bottom-pr.top,cEdit,cEdit);
  int idx;int grp=segGroupOf(id,&idx);
  if(grp>=0&&segAnims[grp].active){
   int done;float t=segProgress(segAnims[grp].start,&done);
   if(idx==segAnims[grp].to){
    /* Pop: accent grows from 66% with a bounce settle, a soft halo
       expands behind it, and the label hops up then lands. */
    float fade=easeOutCubic(clamp01(t/0.45f));
    float s=popScale(t);
    float sy=1.0f-(1.0f-s)*1.25f; if(sy<0.5f)sy=0.5f;
    if(t<0.75f){
     float hs=s+0.10f*(1.0f-t/0.75f); if(hs>1)hs=1;
     float hsy=1.0f-(1.0f-hs)*1.25f; if(hsy<0.5f)hsy=0.5f;
     int hw=(int)((pr.right-pr.left)*(1-hs)/2+0.5f);
     int hh=(int)((pr.bottom-pr.top)*(1-hsy)/2+0.5f);
     RECT halo={pr.left+hw,pr.top+hh,pr.right-hw,pr.bottom-hh};
     COLORREF hc=lerpColor(cAccent,cEdit,0.55f+0.35f*(t/0.75f));
     drawRound(d->hDC,halo,halo.bottom-halo.top,hc,hc);
    }
    int iw=(int)((pr.right-pr.left)*(1-s)/2+0.5f);
    int ih=(int)((pr.bottom-pr.top)*(1-sy)/2+0.5f);
    RECT hr={pr.left+iw,pr.top+ih,pr.right-iw,pr.bottom-ih};
    COLORREF ac=lerpColor(cEdit,cAccent,fade);
    drawRound(d->hDC,hr,hr.bottom-hr.top,ac,ac);
    tc=lerpColor(cText,cPrimaryText,fade);
    textDy=-(int)(2.5f*(float)sin(3.14159265*clamp01(t))+0.5f);
   }else if(idx==segAnims[grp].from){
    float u=clamp01(t/0.6f);
    float s=1-0.24f*easeOutCubic(u);
    float sy=1.0f-(1.0f-s)*1.25f;
    int iw=(int)((pr.right-pr.left)*(1-s)/2+0.5f);
    int ih=(int)((pr.bottom-pr.top)*(1-sy)/2+0.5f);
    RECT hr={pr.left+iw,pr.top+ih,pr.right-iw,pr.bottom-ih};
    COLORREF ac=lerpColor(cAccent,cEdit,easeOutCubic(u));
    drawRound(d->hDC,hr,hr.bottom-hr.top,ac,ac);
    tc=lerpColor(cPrimaryText,cText,easeOutCubic(u));
    textDy=(int)(1.5f*(float)sin(3.14159265*u)+0.5f);
   }
  }else if(sel){
   drawRound(d->hDC,pr,pr.bottom-pr.top,cAccent,cAccent);
  }
 }else{
  drawRound(d->hDC,pr,pr.bottom-pr.top,fill,fill);
 }
 SetBkMode(d->hDC,TRANSPARENT);SetTextColor(d->hDC,tc);
 SelectObject(d->hDC,fBtn);
 SIZE sz;GetTextExtentPoint32A(d->hDC,txt,(int)strlen(txt),&sz);
 int hasIcon=(id==ID_START||id==ID_STOP||id==ID_RECORD||id==ID_REC_RECORD||id==ID_REC_STOP||
  id==ID_REC_PLAY||id==ID_HOTKEY||id==ID_PICK_BTN||id==ID_CUSTOM_CAPTURE||
  id==ID_CUSTOM_START||id==ID_REC_CLEAR||id==ID_REC_CLOSE||id==ID_HK_CLOSE||id==ID_REC_SAVE||id==ID_REC_LOAD||
  id==ID_ABOUT_FB||id==ID_ABOUT_IG||id==ID_ABOUT_GH||id==ID_ABOUT_REPO);
 int total=sz.cx+(hasIcon?30:0);
 int tx=pr.left+((pr.right-pr.left)-total)/2;
 int cy=(pr.top+pr.bottom)/2;
 if(hasIcon)drawBtnIcon(d->hDC,id,txt,txt[0]?tx+8:(pr.left+pr.right)/2,cy,tc);
 RECT tr={tx+(hasIcon?30:0),pr.top+textDy-6,pr.right+8,pr.bottom+textDy+6};
 DrawTextA(d->hDC,txt,-1,&tr,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX|DT_NOCLIP);
 BitBlt(screenDC,d->rcItem.left,d->rcItem.top,bw2,bh2,memDC,d->rcItem.left,d->rcItem.top,SRCCOPY);
 d->hDC=screenDC;SelectObject(memDC,oldBmp);DeleteObject(memBmp);DeleteDC(memDC);
 return TRUE;
}
static RECT cardsRec[]={{14,54,420,122}};
static RECT cardsHk[]={{14,64,346,270}};
static RECT cardsAbout[]={{14,12,306,248}};
static HWND ctlHwnd=NULL;
static int insideCard(HWND h){
 if(!h)return 0;HWND parent=GetParent(h);if(!parent)return 0;
 RECT wr,pr;GetWindowRect(h,&wr);GetWindowRect(parent,&pr);
 POINT pt={(wr.left+wr.right)/2-pr.left,(wr.top+wr.bottom)/2-pr.top};
 /* client offset approx: title bar difference handled by checking y against cards loosely */
 RECT cr;GetClientRect(parent,&cr);
 pt.y-=(pr.bottom-pr.top)-cr.bottom;
 RECT *cards=NULL;int n=0;
 if(parent==g_main){cards=cardsMain;n=4;}
 else if(parent==g_rec){cards=cardsRec;n=1;}
 else if(parent==g_hk){cards=cardsHk;n=1;}
 else if(parent==g_about){cards=cardsAbout;n=1;}
 for(int i=0;i<n;i++)if(PtInRect(&cards[i],pt))return 1;
 return 0;
}
static LRESULT ctlColor(HDC dc,int type){
 int isMuted=ctlHwnd&&(HFONT)SendMessageA(ctlHwnd,WM_GETFONT,0,0)==fSub;
 if(ctlHwnd&&g_about&&GetParent(ctlHwnd)==g_about&&type==CTLCOLOR_STATIC){
  /* About labels never change text: transparent over the white card,
     so no white strip can show around the text. */
  SetTextColor(dc,isMuted?cMuted:cText);SetBkMode(dc,TRANSPARENT);
  return (LRESULT)GetStockObject(NULL_BRUSH);}
 SetTextColor(dc,isMuted?cMuted:cText);
 if(type==CTLCOLOR_EDIT||type==CTLCOLOR_LISTBOX){SetBkMode(dc,OPAQUE);SetBkColor(dc,cEdit);return (LRESULT)brEdit;}
 /* opaque background so ClearType renders sharp (transparent = grey/pixelated text) */
 if(insideCard(ctlHwnd)){SetBkMode(dc,OPAQUE);SetBkColor(dc,cCard);return (LRESULT)brCard;}
 SetBkMode(dc,OPAQUE);SetBkColor(dc,cBg);return (LRESULT)brBg;
}

/* ---------- Record dialog ---------- */
static LRESULT CALLBACK recProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 switch(msg){
 case WM_ERASEBKGND:return eraseBg(hwnd,wp); /* fill same light bg paintCards uses: no black, no flicker */
 case WM_CREATE:{
  mk(hwnd,"STATIC","Record & Play",SS_LEFT|SS_NOPREFIX,14,8,300,38,-1,fTitle); /* 38px: room for the y descender */
  section(hwnd,"Recording",28,62);
  mk(hwnd,"STATIC","Ready",SS_LEFT,28,88,360,20,ID_REC_STATUS,fNormal);
  btn(hwnd,"Record",14,130,97,38,ID_REC_RECORD);
  btn(hwnd,"Stop",117,130,97,38,ID_REC_STOP);
  btn(hwnd,"Play",220,130,97,38,ID_REC_PLAY);
  btn(hwnd,"Clear",323,130,97,38,ID_REC_CLEAR);
  btn(hwnd,"Save",14,176,200,38,ID_REC_SAVE);
  btn(hwnd,"Load",220,176,200,38,ID_REC_LOAD);
  mk(hwnd,"STATIC","No recording file loaded.",SS_LEFT,14,226,406,16,ID_REC_FILE,fSub);
  char hint[128],n[64];keyName(hotRecord,n,sizeof n);
  wsprintfA(hint,"Tip: press %s anytime to start / stop recording.",n);
  mk(hwnd,"STATIC",hint,SS_LEFT,14,248,406,16,ID_REC_HINT,fSub);
  recStatus();return 0;}
 case WM_PAINT:paintCards(hwnd,cardsRec,1);return 0;
 case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:case WM_CTLCOLORLISTBOX:
  ctlHwnd=(HWND)lp;return ctlColor((HDC)wp,msg==WM_CTLCOLOREDIT?CTLCOLOR_EDIT:msg==WM_CTLCOLORLISTBOX?CTLCOLOR_LISTBOX:CTLCOLOR_STATIC);
 case WM_DRAWITEM:return drawButton(lp);
 case WM_APP_REC_STATUS:recStatus();return 0;
 case WM_TIMER:if(wp==FADE_TIMER)fadeTick(hwnd,&fadeAlphaRec);else if(wp==ANIM_TIMER)animTick(hwnd);return 0;
 case WM_COMMAND:
  /* same pop animation as the main window's segmented pills */
  if(isSeg(LOWORD(wp)))startSegAnim(hwnd,LOWORD(wp));
  switch(LOWORD(wp)){
   case ID_REC_RECORD:startRecording();break;
   case ID_REC_STOP:if(recording)stopRecording();playStop=1;recStatus();break;
   case ID_REC_PLAY:startPlayback();break;
   case ID_REC_CLEAR:EnterCriticalSection(&recLock);recCount=0;LeaveCriticalSection(&recLock);
    recFileLabel(NULL);recStatus();break;
   case ID_REC_SAVE:saveRecording();break;
   case ID_REC_LOAD:loadRecording();break;
  }
  if(isSeg(LOWORD(wp))){int idx;int grp=segGroupOf(LOWORD(wp),&idx);
   if(grp>=0)for(int j=0;j<3;j++)if(segGroups[grp][j])invalCtl(hwnd,segGroups[grp][j]);}
  return 0;
 case WM_CLOSE:ShowWindow(hwnd,SW_HIDE);return 0;
 case WM_DESTROY:g_rec=NULL;return 0;
 }
 return DefWindowProcA(hwnd,msg,wp,lp);
}
static void setWindowIcons(HWND hwnd){
 SendMessageA(hwnd,WM_SETICON,ICON_SMALL,(LPARAM)LoadImageA(g_inst,MAKEINTRESOURCEA(1),
  IMAGE_ICON,GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),LR_DEFAULTCOLOR));
 SendMessageA(hwnd,WM_SETICON,ICON_BIG,(LPARAM)LoadImageA(g_inst,MAKEINTRESOURCEA(1),
  IMAGE_ICON,GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CYICON),LR_DEFAULTCOLOR));
}
static void openRecord(void){
 if(!g_rec){
  WNDCLASSA wc;ZeroMemory(&wc,sizeof wc);wc.lpfnWndProc=recProc;wc.hInstance=g_inst;
  wc.lpszClassName="AutoClickerRecord";wc.hCursor=LoadCursor(NULL,IDC_ARROW);
  wc.hIcon=(HICON)LoadImageA(g_inst,MAKEINTRESOURCEA(1),IMAGE_ICON,
   GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CYICON),LR_DEFAULTCOLOR);
  wc.hbrBackground=brBg;
  RegisterClassA(&wc);
  RECT r;GetWindowRect(g_main,&r);
  RECT wr={0,0,434,278};
  AdjustWindowRect(&wr,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN,FALSE);
  g_rec=CreateWindowExA(WS_EX_TOPMOST|WS_EX_LAYERED,"AutoClickerRecord","Record & Play",
   WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN,r.left+20,r.top+80,
   wr.right-wr.left,wr.bottom-wr.top,NULL,NULL,g_inst,NULL);
  if(g_rec){setWindowIcons(g_rec);SetLayeredWindowAttributes(g_rec,0,255,LWA_ALPHA);}
 }
 if(IsIconic(g_rec)){SetLayeredWindowAttributes(g_rec,0,255,LWA_ALPHA);ShowWindow(g_rec,SW_RESTORE);}
 else if(!IsWindowVisible(g_rec))showWithFade(g_rec,&fadeAlphaRec);
 else ShowWindow(g_rec,SW_SHOW);
 SetForegroundWindow(g_rec);recStatus();
}


/* ---------- About popup (click header cursor icon) ---------- */
static LRESULT CALLBACK aboutProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 switch(msg){
 case WM_ERASEBKGND:return eraseBg(hwnd,wp);
 case WM_CREATE:
  mk(hwnd,"STATIC","Auto Clicker",SS_LEFT,112,24,180,26,-1,fTitle);
  mk(hwnd,"STATIC","Version 1.6.8",SS_CENTER,14,54,292,16,-1,fSub);
  mk(hwnd,"STATIC","Developer: Salman Al Arafat",SS_CENTER,14,82,292,18,-1,fNormal);
  mk(hwnd,"STATIC","Free and Open Source",SS_CENTER,14,104,292,18,-1,fNormal);
  btn(hwnd,"",48,130,64,40,ID_ABOUT_FB);
  btn(hwnd,"",128,130,64,40,ID_ABOUT_IG);
  btn(hwnd,"",208,130,64,40,ID_ABOUT_GH);
  btn(hwnd,"AutoClicker on GitHub",46,176,228,40,ID_ABOUT_REPO);
  mk(hwnd,"STATIC","Copyright (c) 2026 Salman Al Arafat",SS_CENTER,14,220,292,16,-1,fSub);
  return 0;
 case WM_PAINT:paintCards(hwnd,cardsAbout,1);return 0;
 case WM_TIMER:if(wp==FADE_TIMER)fadeTick(hwnd,&fadeAlphaAbout);return 0;
 case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:case WM_CTLCOLORLISTBOX:
  ctlHwnd=(HWND)lp;return ctlColor((HDC)wp,CTLCOLOR_STATIC);
 case WM_DRAWITEM:return drawButton(lp);
 case WM_COMMAND:
  if(LOWORD(wp)==ID_ABOUT_FB)
   ShellExecuteA(hwnd,"open","https://facebook.com/salman.al.arafat",NULL,NULL,SW_SHOWNORMAL);
  else if(LOWORD(wp)==ID_ABOUT_IG)
   ShellExecuteA(hwnd,"open","https://instagram.com/salman_al_arafat",NULL,NULL,SW_SHOWNORMAL);
  else if(LOWORD(wp)==ID_ABOUT_GH)
   ShellExecuteA(hwnd,"open","https://github.com/Salman-Al-Arafat",NULL,NULL,SW_SHOWNORMAL);
  else if(LOWORD(wp)==ID_ABOUT_REPO)
   ShellExecuteA(hwnd,"open","https://github.com/Salman-Al-Arafat/AutoClicker-PC",NULL,NULL,SW_SHOWNORMAL);
  return 0;
 case WM_CLOSE:ShowWindow(hwnd,SW_HIDE);return 0;
 case WM_DESTROY:g_about=NULL;return 0;
 }
 return DefWindowProcA(hwnd,msg,wp,lp);
}
static void openAbout(void){
 if(!g_about){
  WNDCLASSA wc;ZeroMemory(&wc,sizeof wc);wc.lpfnWndProc=aboutProc;wc.hInstance=g_inst;
  wc.lpszClassName="AutoClickerAbout";wc.hCursor=LoadCursor(NULL,IDC_ARROW);
  wc.hIcon=(HICON)LoadImageA(g_inst,MAKEINTRESOURCEA(1),IMAGE_ICON,
   GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CYICON),LR_DEFAULTCOLOR);
  wc.hbrBackground=brBg;
  RegisterClassA(&wc);
  RECT r;GetWindowRect(g_main,&r);
  RECT wr={0,0,320,260};
  AdjustWindowRect(&wr,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_CLIPCHILDREN,FALSE);
  int w=wr.right-wr.left,h=wr.bottom-wr.top;
  g_about=CreateWindowExA(WS_EX_TOPMOST|WS_EX_LAYERED,"AutoClickerAbout","About",
   WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_CLIPCHILDREN,
   r.left+((r.right-r.left)-w)/2,r.top+180,w,h,NULL,NULL,g_inst,NULL);
  if(g_about){setWindowIcons(g_about);SetLayeredWindowAttributes(g_about,0,255,LWA_ALPHA);}
 }
 if(g_about){
  if(!IsWindowVisible(g_about))showWithFade(g_about,&fadeAlphaAbout);
  else ShowWindow(g_about,SW_SHOW);
  SetForegroundWindow(g_about);
 }
}

/* ---------- Hotkey dialog ---------- */
static void hkRefresh(void){
 if(!g_hk)return;char n[64],b[128];
 keyName(hotMain,n,sizeof n);wsprintfA(b,"Auto Clicker:   %s",n);SetWindowTextA(ctl(g_hk,ID_HK_MAIN),b);
 keyName(hotCustom,n,sizeof n);wsprintfA(b,"Custom Button:   %s",n);SetWindowTextA(ctl(g_hk,ID_HK_CUSTOM),b);
 keyName(hotRecord,n,sizeof n);wsprintfA(b,"Record / Stop:   %s",n);SetWindowTextA(ctl(g_hk,ID_HK_RECORD),b);
 keyName(hotPlay,n,sizeof n);wsprintfA(b,"Record && Play:   %s",n);SetWindowTextA(ctl(g_hk,ID_HK_PLAY),b);
 invalCtl(g_hk,ID_HK_MAIN);invalCtl(g_hk,ID_HK_CUSTOM);invalCtl(g_hk,ID_HK_RECORD);invalCtl(g_hk,ID_HK_PLAY);
}
static LRESULT CALLBACK hkProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 switch(msg){
 case WM_ERASEBKGND:return eraseBg(hwnd,wp);
 case WM_CREATE:
  mk(hwnd,"STATIC","Hotkey Setting",SS_LEFT,14,10,260,26,-1,fTitle);
  muted(hwnd,"Click a row, then press the new key.",16,38,320,16);
  btn(hwnd,"",28,74,304,38,ID_HK_MAIN);
  btn(hwnd,"",28,116,304,38,ID_HK_CUSTOM);
  btn(hwnd,"",28,158,304,38,ID_HK_RECORD);
  btn(hwnd,"",28,200,304,38,ID_HK_PLAY);
  mk(hwnd,"STATIC","",SS_LEFT,28,244,304,16,ID_HK_STATUS,fSub);
  btn(hwnd,"Done",246,276,100,38,ID_HK_CLOSE);
  hkRefresh();return 0;
 case WM_PAINT:paintCards(hwnd,cardsHk,1);return 0;
 case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:case WM_CTLCOLORLISTBOX:
  ctlHwnd=(HWND)lp;return ctlColor((HDC)wp,msg==WM_CTLCOLOREDIT?CTLCOLOR_EDIT:msg==WM_CTLCOLORLISTBOX?CTLCOLOR_LISTBOX:CTLCOLOR_STATIC);
 case WM_DRAWITEM:return drawButton(lp);
 case WM_COMMAND:
  switch(LOWORD(wp)){
   case ID_HK_MAIN:beginCapture(3);break;
   case ID_HK_CUSTOM:beginCapture(4);break;
   case ID_HK_RECORD:beginCapture(5);break;
   case ID_HK_PLAY:beginCapture(6);break;
   case ID_HK_CLOSE:ShowWindow(hwnd,SW_HIDE);break;
  }return 0;
 case WM_CLOSE:if(captureMode)endCapture();ShowWindow(hwnd,SW_HIDE);return 0;
 case WM_DESTROY:g_hk=NULL;return 0;
 }
 return DefWindowProcA(hwnd,msg,wp,lp);
}
static void openHotkeys(void){
 if(!g_hk){
  WNDCLASSA wc;ZeroMemory(&wc,sizeof wc);wc.lpfnWndProc=hkProc;wc.hInstance=g_inst;
  wc.lpszClassName="AutoClickerHotkeys";wc.hCursor=LoadCursor(NULL,IDC_ARROW);
  wc.hIcon=(HICON)LoadImageA(g_inst,MAKEINTRESOURCEA(1),IMAGE_ICON,
   GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CYICON),LR_DEFAULTCOLOR);
  wc.hbrBackground=brBg;
  RegisterClassA(&wc);
  RECT r;GetWindowRect(g_main,&r);
  RECT wr={0,0,360,326};
  AdjustWindowRect(&wr,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN,FALSE);
  g_hk=CreateWindowExA(0,"AutoClickerHotkeys","Hotkey Setting",
   WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN,r.left+40,r.top+120,
   wr.right-wr.left,wr.bottom-wr.top,NULL,NULL,g_inst,NULL);
  if(g_hk)setWindowIcons(g_hk);
 }
 hkRefresh();ShowWindow(g_hk,IsIconic(g_hk)?SW_RESTORE:SW_SHOW);
 InvalidateRect(g_hk,NULL,TRUE);UpdateWindow(g_hk);SetForegroundWindow(g_hk);
}

/* ---------- Main window ---------- */
static LRESULT CALLBACK mainProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 switch(msg){
 case WM_ERASEBKGND:return eraseBg(hwnd,wp); /* fill same light bg paintCards uses: no black, no flicker */
 case WM_CREATE:{
  g_main=hwnd;fieldCount=0;
  mk(hwnd,"STATIC","Auto Clicker",SS_LEFT,64,17,220,26,-1,fTitle);
  /* Interval */
  section(hwnd,"Click Interval",28,66);
  muted(hwnd,"Hours",28,88,88,14);muted(hwnd,"Minutes",126,88,88,14);
  muted(hwnd,"Seconds",224,88,88,14);muted(hwnd,"Milliseconds",322,88,90,14);
  edit(hwnd,28,102,88,ID_H);edit(hwnd,126,102,88,ID_M);
  edit(hwnd,224,102,88,ID_S);edit(hwnd,322,102,90,ID_MS);
  btn(hwnd,"Random offset  + / -",28,136,200,30,ID_TOG_RANDMS);
  edit(hwnd,238,136,80,ID_RAND_MS);
  muted(hwnd,"ms",324,143,30,16);
  /* Options */
  section(hwnd,"Click Options",28,188);
  label(hwnd,"Mouse button",28,215,100,18);
  btn(hwnd,"Left",136,208,88,32,ID_SEG_LEFT);
  btn(hwnd,"Right",230,208,88,32,ID_SEG_RIGHT);
  btn(hwnd,"Middle",324,208,88,32,ID_SEG_MID);
  label(hwnd,"Click type",28,252,100,18);
  btn(hwnd,"Single",136,245,88,32,ID_SEG_SINGLE);
  btn(hwnd,"Double",230,245,88,32,ID_SEG_DOUBLE);
  btn(hwnd,"Hold",324,245,88,32,ID_SEG_CHOLD);
  label(hwnd,"Repeat",28,289,100,18);
  btn(hwnd,"Until stopped",136,282,130,32,ID_SEG_UNTIL);
  btn(hwnd,"Times",272,282,66,32,ID_SEG_TIMES);
  edit(hwnd,344,282,68,ID_REPEAT_TIMES);
  /* Cursor */
  section(hwnd,"Cursor Position",28,332);
  btn(hwnd,"Current location",28,354,150,32,ID_SEG_CUR);
  btn(hwnd,"Pick location",184,354,130,32,ID_SEG_PICK);
  btn(hwnd,"Pick",320,354,92,32,ID_PICK_BTN);
  label(hwnd,"X",28,393,14,18);edit(hwnd,44,388,70,ID_X);
  label(hwnd,"Y",122,393,14,18);edit(hwnd,138,388,70,ID_Y);
  btn(hwnd,"Random offset",216,388,140,32,ID_TOG_RANDPX);
  edit(hwnd,362,388,50,ID_RAND_PX);
  /* Custom - capture only, mode follows Click type above */
  section(hwnd,"Custom Button",28,438);
  mk(hwnd,"STATIC","Selected:  Space",SS_LEFT,28,472,186,20,ID_CUSTOM_LABEL,fNormal);
  muted(hwnd,"Uses Click type above",28,496,186,16);
  btn(hwnd,"Capture Key / Mouse",226,460,186,32,ID_CUSTOM_CAPTURE);
  btn(hwnd,"Start Custom",226,496,186,32,ID_CUSTOM_START);
  /* Actions */
  btn(hwnd,"Start",14,540,203,38,ID_START);
  btn(hwnd,"Stop",223,540,203,38,ID_STOP);
  btn(hwnd,"Hotkey Setting",14,584,203,38,ID_HOTKEY);
  btn(hwnd,"Record && Play",223,584,203,38,ID_RECORD);
  mk(hwnd,"STATIC","Ready.",SS_LEFT,14,628,412,16,ID_STATUS,fSub);
  loadSettings();customLabel();registerHotkeys();updateButtons();
  return 0;}
 case WM_PAINT:paintCards(hwnd,cardsMain,4);return 0;
 case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:case WM_CTLCOLORLISTBOX:case WM_CTLCOLORBTN:
  ctlHwnd=(HWND)lp;return ctlColor((HDC)wp,msg==WM_CTLCOLOREDIT?CTLCOLOR_EDIT:msg==WM_CTLCOLORLISTBOX?CTLCOLOR_LISTBOX:CTLCOLOR_STATIC);
 case WM_DRAWITEM:return drawButton(lp);
 case WM_TIMER:if(wp==ANIM_TIMER)animTick(hwnd);return 0;
 case WM_LBUTTONDOWN:{
  POINT pt={GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};
  RECT chip={14,10,54,50};
  if(PtInRect(&chip,pt)){openAbout();return 0;}
  return 0;}
 case WM_SETCURSOR:{
  if((HWND)wp==hwnd){POINT pt;GetCursorPos(&pt);ScreenToClient(hwnd,&pt);
   RECT chip={14,10,54,50};
   if(PtInRect(&chip,pt)){SetCursor(LoadCursor(NULL,IDC_HAND));return TRUE;}}
  return DefWindowProcA(hwnd,msg,wp,lp);}
 case WM_HOTKEY:{
  int vk=HIWORD(lp);
  if(vk==hotRecord&&recording){stopRecording();return 0;}
  if(vk==hotPlay&&playRunning){playStop=1;setStatus("Stopping playback...");return 0;}
  if(vk==hotMain&&mainRunning){stopMain();return 0;}
  if(vk==hotCustom&&customRunning&&vk!=hotMain&&vk!=hotPlay){stopCustom();return 0;}
  if(vk==hotRecord&&vk!=hotMain&&vk!=hotPlay){openRecord();startRecording();return 0;}
  if(vk==hotPlay&&recCount>0&&!recording){startPlayback();return 0;}
  if(vk==hotMain){startMain();return 0;}
  if(vk==hotCustom){startCustom();return 0;}
  if(vk==hotRecord){openRecord();startRecording();return 0;}
  return 0;}
 case WM_APP_STATUS:{
  char b[128];
  if(lp){wsprintfA(b,"Stopped. Total clicks: %lu",(unsigned long)wp);updateButtons();}
  else wsprintfA(b,"Running...  Clicks: %lu",(unsigned long)wp);
  if(recording)setStatus("Recording... main auto clicker off.");
  else if(!playRunning)setStatus(b);
  return 0;}
 case WM_APP_REC_STATUS:
  updateButtons();if(!playRunning&&!mainRunning)setStatus("Ready.");return 0;
 case WM_APP_CUSTOM_STATUS:{
  char b[160];
  if(lp){wsprintfA(b,"Custom stopped.");updateButtons();}
  else if(stType==2)wsprintfA(b,"Custom holding... press Stop / hotkey to release.");
  else wsprintfA(b,"Custom running...  Presses: %lu",(unsigned long)wp);
  setStatus(b);updateButtons();return 0;}
 case WM_COMMAND:
  if(isSeg(LOWORD(wp)))startSegAnim(hwnd,LOWORD(wp));
  if(LOWORD(wp)==ID_TOG_RANDMS)startTogAnim(hwnd,ID_TOG_RANDMS,stRandMs);
  if(LOWORD(wp)==ID_TOG_RANDPX)startTogAnim(hwnd,ID_TOG_RANDPX,stRandPx);
  switch(LOWORD(wp)){
   case ID_START:if(hotPlay==hotMain&&recCount>0&&!recording)startPlayback();else startMain();break;
   case ID_STOP:if(playRunning){playStop=1;setStatus("Stopping playback...");}else stopMain();break;
   case ID_PICK_BTN:beginCapture(1);break;
   case ID_CUSTOM_CAPTURE:beginCapture(2);break;
   case ID_CUSTOM_START:if(customRunning)stopCustom();else startCustom();break;
   case ID_HOTKEY:openHotkeys();break;
   case ID_RECORD:openRecord();break;
   case ID_SEG_LEFT:stButton=0;break;case ID_SEG_RIGHT:stButton=1;break;case ID_SEG_MID:stButton=2;break;
   case ID_SEG_SINGLE:stType=0;break;case ID_SEG_DOUBLE:stType=1;break;case ID_SEG_CHOLD:stType=2;break;
   case ID_SEG_UNTIL:stUntil=1;break;case ID_SEG_TIMES:stUntil=0;break;
   case ID_SEG_CUR:stPick=0;break;case ID_SEG_PICK:stPick=1;break;
   case ID_SEG_CCLICK:break;case ID_SEG_CDOUBLE:break;
   case ID_TOG_RANDMS:stRandMs=!stRandMs;break;
   case ID_TOG_RANDPX:stRandPx=!stRandPx;break;
  }
  if(isSeg(LOWORD(wp))){int idx;int grp=segGroupOf(LOWORD(wp),&idx);
   if(grp>=0)for(int j=0;j<3;j++)if(segGroups[grp][j])invalCtl(hwnd,segGroups[grp][j]);}
  else if(LOWORD(wp)==ID_TOG_RANDMS||LOWORD(wp)==ID_TOG_RANDPX)invalCtl(hwnd,LOWORD(wp));
  return 0;
 case WM_CLOSE:
  stopMain();stopCustom();playStop=1;stopRecording();
  if(captureMode)endCapture();
  Sleep(60);DestroyWindow(hwnd);return 0;
 case WM_DESTROY:PostQuitMessage(0);return 0;
 }
 return DefWindowProcA(hwnd,msg,wp,lp);
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR cmd,int show){
 (void)prev;(void)cmd;g_inst=inst;srand((unsigned)GetTickCount());
 /* single instance: second launch focuses the existing window */
 {HANDLE mutex=CreateMutexA(NULL,FALSE,"Local\\SalmanAlArafat.AutoClicker.SingleInstance.v1");
  if(mutex&&GetLastError()==ERROR_ALREADY_EXISTS){
   for(int i=0;i<20;i++){HWND ex=FindWindowA("AutoClickerMain","Auto Clicker");
    if(ex){if(IsIconic(ex))ShowWindow(ex,SW_RESTORE);
     SetForegroundWindow(ex);BringWindowToTop(ex);break;}
    Sleep(50);}
   return 0;
  }}
 /* same app identity in taskbar for every window */
 {typedef HRESULT(WINAPI*PFNID)(PCWSTR);HMODULE sh=LoadLibraryA("shell32.dll");
  PFNID fn=sh?(PFNID)GetProcAddress(sh,"SetCurrentProcessExplicitAppUserModelID"):NULL;
  if(fn)fn(L"SalmanAlArafat.AutoClicker");}
 {typedef BOOL(WINAPI*PFN)(HANDLE);HMODULE u=GetModuleHandleA("user32.dll");
  PFN fn=u?(PFN)GetProcAddress(u,"SetProcessDpiAwarenessContext"):NULL;
  if(!fn||!fn((HANDLE)(INT_PTR)-4))SetProcessDPIAware();}
 InitializeCriticalSection(&recLock);
 {GdiplusStartupInput gi;ZeroMemory(&gi,sizeof gi);gi.GdiplusVersion=1;GdiplusStartup(&g_gdip,&gi,NULL);}
 INITCOMMONCONTROLSEX icc={sizeof icc,ICC_STANDARD_CLASSES};InitCommonControlsEx(&icc);
 /* embedded Inter font (unique modern font, no install needed) */
 {int ids[3]={101,102,103};
  for(int i=0;i<3;i++){HRSRC rs=FindResourceA(inst,MAKEINTRESOURCEA(ids[i]),RT_RCDATA);
   if(rs){HGLOBAL hg=LoadResource(inst,rs);DWORD sz=SizeofResource(inst,rs);
    void*mem=LockResource(hg);DWORD n=0;
    if(mem&&sz)AddFontMemResourceEx(mem,sz,NULL,&n);}}}
 fTitle=CreateFontA(-22,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Inter");
 fSection=CreateFontA(-15,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Inter");
 fNormal=CreateFontA(-13,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Inter");
 fSub=CreateFontA(-11,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Inter");
 fSmall=fSub;
 fBtn=CreateFontA(-13,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Inter");
 fEdit=CreateFontA(-14,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Inter");
 applyThemeColors();
 WNDCLASSA wc;ZeroMemory(&wc,sizeof wc);wc.lpfnWndProc=mainProc;wc.hInstance=inst;
 wc.lpszClassName="AutoClickerMain";wc.hCursor=LoadCursor(NULL,IDC_ARROW);
 /* exact-size icons: LoadIcon picks one default size and Windows scales
    it for title bar/taskbar, which is what made the icon blurry */
 wc.hIcon=(HICON)LoadImageA(inst,MAKEINTRESOURCEA(1),IMAGE_ICON,
  GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CYICON),LR_DEFAULTCOLOR);
 wc.hbrBackground=brBg;
 RegisterClassA(&wc);
 RECT r={0,0,440,652};AdjustWindowRect(&r,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN,FALSE);
 int sw=GetSystemMetrics(SM_CXSCREEN),sh=GetSystemMetrics(SM_CYSCREEN);
 int w=r.right-r.left,h=r.bottom-r.top;
 HWND hwnd=CreateWindowExA(0,"AutoClickerMain","Auto Clicker",
  WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN,
  (sw-w)/2,(sh-h)/2>0?(sh-h)/2:0,w,h,NULL,NULL,inst,NULL);
 if(!hwnd)return 1;
 SendMessageA(hwnd,WM_SETICON,ICON_SMALL,(LPARAM)LoadImageA(inst,MAKEINTRESOURCEA(1),
  IMAGE_ICON,GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),LR_DEFAULTCOLOR));
 SendMessageA(hwnd,WM_SETICON,ICON_BIG,(LPARAM)LoadImageA(inst,MAKEINTRESOURCEA(1),
  IMAGE_ICON,GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CYICON),LR_DEFAULTCOLOR));
 ShowWindow(hwnd,show);UpdateWindow(hwnd);
 MSG m;while(GetMessageA(&m,NULL,0,0)>0){TranslateMessage(&m);DispatchMessageA(&m);}
 return 0;
}

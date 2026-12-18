// Classroom voice toolbar, Windows x64, Unicode. One route per executable.
// WETYPE=0: Win+H. WETYPE=1: Right Alt+Space (match WeType's voice toggle).
// No audio, text capture, file I/O, networking, hooks or persistent settings.
// Only a click-and-release over the microphone can send its fixed shortcut.
// Uses the Windows x64 ABI. Build with build.sh; no third-party libraries.
#if !defined(WETYPE) || (WETYPE != 0 && WETYPE != 1)
#error Define WETYPE as 0 for Windows or 1 for WeType
#endif
typedef unsigned int U32;
typedef unsigned short U16;
typedef unsigned long long U64;
typedef long long I64;
typedef void *Handle;
typedef const U16 *Text;
typedef struct { int x, y; } Point;
typedef struct { int left, top, right, bottom; } Rect;
typedef struct { U32 size; Rect monitor, work; U32 flags; } Monitor;
typedef struct {
    Handle hwnd; U32 msg; U64 wParam; I64 lParam;
    U32 time; Point pt; U32 privateValue;
} Message;
typedef struct {
    Handle dc; int erase; Rect paint;
    int restore, incUpdate; unsigned char reserved[32];
} Paint;
typedef I64 (*Procedure)(Handle, U32, U64, I64);
typedef struct {
    U32 style; Procedure proc; int clsExtra, wndExtra;
    Handle instance, icon, cursor, background; Text menu, name;
} WindowClass;
typedef struct {
    U32 type;
    union {
        struct { U16 code, scan; U32 flags, time; U64 extra; } key;
        struct { int x, y; U32 data, flags, time; U64 extra; } mouse;
    } event;
} Input;
_Static_assert(sizeof(void*) == 8 && sizeof(L'A') == 2, "Windows x64 Unicode only");
_Static_assert(sizeof(WindowClass)==72 && sizeof(Monitor)==40 && sizeof(Paint)==72 && sizeof(Message)==48, "Window structure mismatch");
_Static_assert(sizeof(Input)==40 && __builtin_offsetof(Input,event)==8, "SendInput requires Win64 INPUT layout");

// Only the API declarations used here. For Windows, int and U32 are 32-bit,
// while handles, WPARAM and LPARAM must be pointer sized.
extern Handle GetModuleHandleW(Text);
extern Handle CreateMutexW(void*,int,Text);
extern U32 GetLastError(void);
extern int CloseHandle(Handle);
extern U64 GetTickCount64(void);
extern _Noreturn void ExitProcess(U32);
extern int SetProcessDPIAware(void);
extern int MessageBoxW(Handle,Text,Text,U32);
extern Handle LoadCursorW(Handle,Text);
extern Handle SetCursor(Handle);
extern U16 RegisterClassW(const WindowClass*);
extern Handle CreateWindowExW(U32,Text,Text,U32,int,int,int,int,Handle,Handle,Handle,void*);
extern int DestroyWindow(Handle);
extern I64 DefWindowProcW(Handle,U32,U64,I64);
extern void PostQuitMessage(int);
extern int GetMessageW(Message*,Handle,U32,U32);
extern int TranslateMessage(const Message*);
extern I64 DispatchMessageW(const Message*);
extern int ShowWindow(Handle,int);
extern int UpdateWindow(Handle);
extern int InvalidateRect(Handle,const Rect*,int);
extern int SetWindowPos(Handle,Handle,int,int,int,int,U32);
extern int SetWindowRgn(Handle,Handle,int);
extern int GetCursorPos(Point*);
extern int GetWindowRect(Handle,Rect*);
extern int GetClientRect(Handle,Rect*);
extern Handle MonitorFromPoint(Point,U32);
extern Handle MonitorFromWindow(Handle,U32);
extern int GetMonitorInfoW(Handle,Monitor*);
extern Handle WindowFromPoint(Point);
extern Handle GetAncestor(Handle,U32);
extern Handle GetForegroundWindow(void);
extern Handle GetDesktopWindow(void);
extern Handle SetCapture(Handle);
extern int ReleaseCapture(void);
extern short GetAsyncKeyState(int);
extern U32 SendInput(U32,const Input*,int);
extern U64 SetTimer(Handle,U64,U32,void*);
extern int KillTimer(Handle,U64);
extern Handle BeginPaint(Handle,Paint*);
extern int EndPaint(Handle,const Paint*);
extern int FillRect(Handle,const Rect*,Handle);
extern int DrawTextW(Handle,Text,int,Rect*,U32);
extern Handle CreateRoundRectRgn(int,int,int,int,int,int);
extern Handle CreateCompatibleDC(Handle);
extern Handle CreateCompatibleBitmap(Handle,int,int);
extern int DeleteDC(Handle);
extern int BitBlt(Handle,int,int,int,int,Handle,int,int,U32);
extern Handle GetStockObject(int);
extern Handle SelectObject(Handle,Handle);
extern int DeleteObject(Handle);
extern Handle CreateSolidBrush(U32);
extern Handle CreatePen(int,int,U32);
extern Handle CreateFontW(int,int,int,int,int,U32,U32,U32,U32,U32,U32,U32,U32,Text);
extern U32 SetTextColor(Handle,U32);
extern int SetBkMode(Handle,int);
extern int RoundRect(Handle,int,int,int,int,int,int);
extern int Ellipse(Handle,int,int,int,int);
extern int MoveToEx(Handle,int,int,Point*);
extern int LineTo(Handle,int,int);
extern int Arc(Handle,int,int,int,int,int,int,int,int);

enum { W=288, H=68, OFF, GRIP, MIC, CLOSE };
enum { TOP_TIMER=1, NOTE_TIMER=2 };
#define RGB(r,g,b) ((U32)(r) | ((U32)(g)<<8) | ((U32)(b)<<16))
#define TOPMOST ((Handle)(I64)-1)
#define NOACTIVATE 0x0010u
#define KEEP_SIZE 0x0001u
#define KEEP_XY 0x0002u
#define KEEP_Z 0x0004u
#define WM_MOUSEACTIVATE 0x0021
#define WM_POINTERACTIVATE 0x024b
#define WM_SETCURSOR 0x0020
#define WM_PAINT 0x000f
#define WM_ERASEBKGND 0x0014
#define WM_LBUTTONDOWN 0x0201
#define WM_LBUTTONUP 0x0202
#define WM_MOUSEMOVE 0x0200
#define WM_CAPTURECHANGED 0x0215
#define WM_CANCELMODE 0x001f
#define WM_CLOSE 0x0010
#define WM_DESTROY 0x0002
#define WM_TIMER 0x0113
#define WM_DISPLAYCHANGE 0x007e
#define SW_SHOWNOACTIVATE 4
#define WS_POPUP 0x80000000u
#define WS_EX_NOACTIVATE 0x08000000u
#define WS_EX_TOOLWINDOW 0x00000080u
#define WS_EX_TOPMOST 0x00000008u

#if WETYPE
#define BUTTON_NAME L"微信输入法"
#define KEY_NAME L"右 Alt + 空格"
#define TONE RGB(0,119,83)
#define FIRST_SCAN 0x38u
#define NEXT_SCAN 0x39u
#define NEXT_VK 0x20
#else
#define BUTTON_NAME L"Windows 听写"
#define KEY_NAME L"Win + H"
#define TONE RGB(6,98,195)
#define FIRST_SCAN 0x5bu
#define NEXT_SCAN 0x23u
#define NEXT_VK 0x48
#endif

static int scale=1000, width, height, pressed;
static Point anchor;
static Handle target, moveCursor, clickCursor;
static Text notice;
static U64 lastClick;
static int pixel(int n) { return (n*scale+500)/1000; }
static int fit(int value,int low,int high) { return value<low ? low : (value>high ? high : value); }
static int area(Handle monitor,Rect *work) {
    Monitor m={0};
    m.size=sizeof(m);
    if (!monitor || !GetMonitorInfoW(monitor,&m)) return 0;
    *work=m.work;
    return (work->right > work->left && work->bottom > work->top);
}
static void pin(Handle w) {
    SetWindowPos(w,TOPMOST,0,0,0,0,NOACTIVATE | KEEP_SIZE | KEEP_XY);
}
static void moveInside(Handle w,Rect r,int x,int y) {
    int nx=fit(x,r.left,r.right-width), ny=fit(y,r.top,r.bottom-height);
    SetWindowPos(w,0,nx,ny,0,0,NOACTIVATE | KEEP_SIZE | KEEP_Z);
}
static void checkPosition(Handle w) {
    Rect pos,work;
    if (pressed!=OFF || !GetWindowRect(w,&pos)) return;
    if (area(MonitorFromWindow(w,2),&work) &&
        (pos.left<work.left || pos.top<work.top || pos.right>work.right || pos.bottom>work.bottom)) {
        moveInside(w,work,pos.left,pos.top);
        return;
    }
    // Restore the topmost layer on a browser entering fullscreen. A browser
    // may put a child window at the probe point, so compare its root owner.
    Point center={pos.left+width/2,pos.top+height/2};
    Handle covering=WindowFromPoint(center);
    if (covering && covering!=w && GetAncestor(covering,2)==GetForegroundWindow()) pin(w);
}
static void line(Handle dc,int x1,int y1,int x2,int y2) {
    MoveToEx(dc,pixel(x1),pixel(y1),0);
    LineTo(dc,pixel(x2),pixel(y2));
}
static void label(Handle dc,Text text,int size,int y1,int y2) {
    Handle font=CreateFontW(-pixel(size),0,0,0,700,0,0,0,1,0,0,5,0,L"Microsoft YaHei UI");
    Handle old=font ? SelectObject(dc,font) : 0;
    Rect r={pixel(83),pixel(y1),pixel(223),pixel(y2)};
    SetTextColor(dc,RGB(255,255,255)); SetBkMode(dc,1);
    DrawTextW(dc,text,-1,&r,0x0825); // single line, centered, no accelerator
    if (old) SelectObject(dc,old);
    if (font) DeleteObject(font);
}
static void draw(Handle dc) {
    Rect r={0,0,width,height};
    FillRect(dc,&r,GetStockObject(0));
    Handle rim=CreatePen(0,pixel(2),RGB(157,193,220));
    Handle dots=CreateSolidBrush(RGB(104,131,154));
    Handle ink=CreatePen(0,pixel(3),pressed==CLOSE ? RGB(184,49,49) : RGB(23,57,93));
    Handle fill=CreateSolidBrush(pressed==MIC ? RGB(22,53,88) : TONE);
    Handle white=CreatePen(0,pixel(3),RGB(255,255,255));
    Handle oldPen=SelectObject(dc,rim);
    Handle oldBrush=SelectObject(dc,GetStockObject(0));
    RoundRect(dc,1,1,width-1,height-1,pixel(62),pixel(62));
    SelectObject(dc,GetStockObject(8)); // NULL_PEN
    SelectObject(dc,dots);
    for(int y=21;y<=41;y+=10) for(int x=14;x<=24;x+=10)
        Ellipse(dc,pixel(x),pixel(y),pixel(x+5),pixel(y+5));
    SelectObject(dc,fill);
    RoundRect(dc,pixel(41),pixel(5),pixel(233),pixel(63),pixel(54),pixel(54));
    SelectObject(dc,white);
    SelectObject(dc,GetStockObject(5)); // NULL_BRUSH
    RoundRect(dc,pixel(62),pixel(17),pixel(75),pixel(39),pixel(12),pixel(12));
    Arc(dc,pixel(56),pixel(21),pixel(81),pixel(46),pixel(56),pixel(33),pixel(81),pixel(33));
    line(dc,68,45,68,51); line(dc,61,51,76,51);
    label(dc,BUTTON_NAME,18,8,37);
    label(dc,notice ? notice : KEY_NAME,14,34,59);
    SelectObject(dc,ink);
    line(dc,249,26,265,42); line(dc,265,26,249,42);
    SelectObject(dc,oldPen); SelectObject(dc,oldBrush);
    DeleteObject(rim); DeleteObject(dots); DeleteObject(ink); DeleteObject(fill); DeleteObject(white);
}
static void repaint(Handle w) {
    Paint p;
    Handle dc=BeginPaint(w,&p);
    if (dc) {
        Handle buffer=CreateCompatibleDC(dc), bitmap=CreateCompatibleBitmap(dc,width,height);
        if (buffer && bitmap) {
            Handle prior=SelectObject(buffer,bitmap);
            draw(buffer);
            BitBlt(dc,0,0,width,height,buffer,0,0,0x00CC0020u);
            SelectObject(buffer,prior);
        } else draw(dc);
        if (bitmap) DeleteObject(bitmap);
        if (buffer) DeleteDC(buffer);
    }
    EndPaint(w,&p);
}

static int part(Point p) {
    if (p.x<0 || p.y<0 || p.x>=width || p.y>=height) return OFF;
    if (p.x<pixel(41)) return GRIP;
    if (p.x<pixel(233)) return MIC;
    return CLOSE;
}
static void note(Handle w,Text text) {
    notice=text; SetTimer(w,NOTE_TIMER,1600,0); InvalidateRect(w,0,0);
}
// The first key in each route is an extended key: left Win or right Alt.
// Use scan codes and release in reverse order. No modifiers are held while
// speech recognition is in progress.
static Input key(U16 scan,int extended,int up) {
    Input event={0}; event.type=1;
    event.event.key.scan=scan;
    event.event.key.flags=8u | (extended ? 1u : 0u) | (up ? 2u : 0u);
    return event;
}
static void speech(Handle w,Handle destination) {
    U64 now=GetTickCount64();
    if (lastClick && now-lastClick<500) return;
    lastClick=now;
    if (!destination || destination==w || destination==GetDesktopWindow() ||
        GetForegroundWindow()!=destination) { note(w,L"请先点文字框"); return; }
    if (GetAsyncKeyState(0x10)<0 || GetAsyncKeyState(0x11)<0 ||
        GetAsyncKeyState(0x12)<0 || GetAsyncKeyState(0x5B)<0 ||
        GetAsyncKeyState(0x5C)<0 || GetAsyncKeyState(NEXT_VK)<0) {
        note(w,L"请先松开按键"); return;
    }
    Input sequence[4]={ key(FIRST_SCAN,1,0), key(NEXT_SCAN,0,0),
                        key(NEXT_SCAN,0,1), key(FIRST_SCAN,1,1) };
    if (GetForegroundWindow()!=destination) { note(w,L"请先点文字框"); return; }
    U32 sent=SendInput(4,sequence,sizeof(Input));
    if (sent==1 || sent==3) SendInput(1,sequence+3,sizeof(Input));
    if (sent==2) SendInput(2,sequence+2,sizeof(Input));
    note(w,sent==4 ? L"请看听写面板" : L"请手动按快捷键");
}
static void cancel(Handle w) {
    pressed=OFF; target=0; InvalidateRect(w,0,0);
}
static I64 windowProc(Handle w,U32 msg,U64 wp,I64 lp) {
    Point p={(short)(lp & 0xffff),(short)((lp>>16) & 0xffff)};
    switch (msg) {
    case WM_MOUSEACTIVATE:
    case WM_POINTERACTIVATE:
        return 3; // MA_NOACTIVATE / PA_NOACTIVATE, let the tap through
    case WM_PAINT: repaint(w); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_SETCURSOR: {
        Point pt; Rect r;
        int grip=GetCursorPos(&pt) && GetWindowRect(w,&r) && pt.x-r.left<pixel(41);
        SetCursor(grip ? moveCursor : clickCursor); return 1;
    }
    case WM_LBUTTONDOWN:
        if (pressed!=OFF) return 0;
        pressed=part(p);
        if (pressed==OFF) return 0;
        target=pressed==MIC ? GetForegroundWindow() : 0;
        anchor=p; SetCapture(w); InvalidateRect(w,0,0);
        return 0;
    case WM_MOUSEMOVE:
        if (pressed==GRIP && (wp&1)) {
            Point pt; Rect work;
            if (GetCursorPos(&pt) && area(MonitorFromPoint(pt,2),&work))
                moveInside(w,work,pt.x-anchor.x,pt.y-anchor.y);
        }
        return 0;
    case WM_LBUTTONUP: {
        int from=pressed; Handle destination=target;
        cancel(w); ReleaseCapture();
        if (from==part(p)) {
            if (from==CLOSE) DestroyWindow(w);
            else if (from==MIC) speech(w,destination);
        }
        return 0;
    }
    case WM_CAPTURECHANGED: cancel(w); return 0;
    case WM_CANCELMODE: cancel(w); ReleaseCapture(); return 0;
    case WM_DISPLAYCHANGE: checkPosition(w); return 0;
    case WM_TIMER:
        if (wp==TOP_TIMER) checkPosition(w);
        else if (wp==NOTE_TIMER) { KillTimer(w,NOTE_TIMER); notice=0; InvalidateRect(w,0,0); }
        return 0;
    case WM_CLOSE: DestroyWindow(w); return 0;
    case WM_DESTROY:
        KillTimer(w,TOP_TIMER); KillTimer(w,NOTE_TIMER); PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(w,msg,wp,lp);
}
static int run(void) {
    Point pt={0,0}; Rect work;
    GetCursorPos(&pt);
    if (!area(MonitorFromPoint(pt,2),&work)) return 1;
    scale=fit((work.bottom-work.top)*1000/1010,1000,2400);
    if (pixel(W)>work.right-work.left-10) scale=(work.right-work.left-10)*1000/W;
    if (scale<500) return 1;
    width=pixel(W); height=pixel(H); pressed=OFF;
    WindowClass c={0};
    c.proc=windowProc;
    c.instance=GetModuleHandleW(0);
    clickCursor=LoadCursorW(0,(Text)(U64)32649);
    moveCursor=LoadCursorW(0,(Text)(U64)32646);
    c.cursor=clickCursor; c.name=L"ClassroomDictationSingleMicrophone";
    if (!RegisterClassW(&c)) return 1;
    Handle w=CreateWindowExW(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW|WS_EX_TOPMOST,c.name,
        BUTTON_NAME,WS_POPUP,work.left+(work.right-work.left-width)/2,work.top+pixel(10),
        width,height,0,0,c.instance,0);
    if (!w) return 1;
    Handle shape=CreateRoundRectRgn(0,0,width+1,height+1,pixel(64),pixel(64));
    if (shape && !SetWindowRgn(w,shape,0)) DeleteObject(shape);
    ShowWindow(w,SW_SHOWNOACTIVATE); pin(w); UpdateWindow(w);
    SetTimer(w,TOP_TIMER,850,0);
    Message m;
    int result;
    while ((result=GetMessageW(&m,0,0,0))>0) {
        TranslateMessage(&m); DispatchMessageW(&m);
    }
    return result<0 ? 1 : 0;
}
void start(void) {
    SetProcessDPIAware();
    Handle guard=CreateMutexW(0,0,L"Local\\ScienceClassroomVoiceBar_v1");
    U32 err=GetLastError();
    int status=0;
    if (!guard || err==183) {
        MessageBoxW(0,err==183 ? L"已有悬浮麦克风在运行。要换输入方式，请先点原悬浮条右侧的 × 关闭。" :
                    L"无法启动悬浮麦克风，请改用输入法快捷键。",L"课堂语音输入助手",0x40040u);
    } else {
        status=run();
        if (status) MessageBoxW(0,L"悬浮麦克风无法显示，请改用输入法快捷键。",L"课堂语音输入助手",0x40040u);
    }
    if (guard) CloseHandle(guard);
    ExitProcess((U32)status);
}

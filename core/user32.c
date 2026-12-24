/* user32 shims: one top-level window, a message queue fed by the host frontend, input state. */
#define _GNU_SOURCE
#include "win.h"
#include <pthread.h>
#include <stdarg.h>
#include <ctype.h>
#include <unistd.h>
#include <time.h>

#define WM_CREATE 0x01
#define WM_DESTROY 0x02
#define WM_ACTIVATE 0x06
#define WM_SETFOCUS 0x07
#define WM_CLOSE 0x10
#define WM_QUIT 0x12
#define WM_SHOWWINDOW 0x18
#define WM_ACTIVATEAPP 0x1c
#define WM_NCCREATE 0x81
#define WM_NCHITTEST 0x84

extern uint8_t *g_image;

struct wclass { char name[64]; WNDPROC proc; DWORD style; int extra; };
struct window { int used; struct wclass *cls; WNDPROC proc; char title[128]; DWORD style, exstyle; RECT rc; LONG userdata, id; int shown; };
static struct wclass g_classes[16];
static struct window g_windows[8];
HWND g_main_hwnd;
#define HWND_OF(i) ((HWND)(uintptr_t)(0x10010 + (i) * 4))
static struct window *win_get(HWND h) {
    uintptr_t v = (uintptr_t)h; if (v < 0x10010 || v >= 0x10010 + 8 * 4) return NULL;
    struct window *w = &g_windows[(v - 0x10010) / 4]; return w->used ? w : NULL;
}

/* ---------------- message queue ---------------- */
static MSG g_q[1024]; static int g_qh, g_qt;
static pthread_mutex_t g_qlock = PTHREAD_MUTEX_INITIALIZER;
static POINT g_cursor;
void post_message(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    pthread_mutex_lock(&g_qlock);
    int next = (g_qt + 1) % 1024;
    if (next != g_qh) { MSG m = { hwnd, msg, wp, lp, now_ms(), g_cursor }; g_q[g_qt] = m; g_qt = next; }
    pthread_mutex_unlock(&g_qlock);
}
static int queue_pop(MSG *out, int remove) {
    pthread_mutex_lock(&g_qlock);
    int ok = g_qh != g_qt;
    if (ok) { *out = g_q[g_qh]; if (remove) g_qh = (g_qh + 1) % 1024; }
    pthread_mutex_unlock(&g_qlock);
    return ok;
}
void user32_set_cursor(int x, int y) { g_cursor.x = x; g_cursor.y = y; }
BOOL user32_get_cursor(POINT *p) { *p = g_cursor; return TRUE; }

static LRESULT send(HWND h, UINT m, WPARAM w, LPARAM l) {
    struct window *win = win_get(h);
    if (!win || !win->proc) return 0;
    return GCALL(CONV_STD, win->proc, h, m, w, l);
}

WAPI("user32.dll", BOOL, PeekMessageA, (MSG *msg, HWND h, UINT mn, UINT mx, UINT flags)) {
    host_pump_input();
    if (queue_pop(msg, flags & 1)) return TRUE;
    if (g_det) det_idle(); else sched_yield();
    return FALSE;
}
WAPI("user32.dll", BOOL, GetMessageA, (MSG *msg, HWND h, UINT mn, UINT mx)) {
    for (;;) {
        host_pump_input();
        if (queue_pop(msg, 1)) return msg->message != WM_QUIT;
        if (g_det) det_idle(); else usleep(2000);
    }
}
BYTE g_keystate[256];
WAPI("user32.dll", BOOL, TranslateMessage, (const MSG *m)) {
    if (m->message == 0x100 /*WM_KEYDOWN*/) {
        int vk = m->wParam, ch = 0, shift = g_keystate[0x10] & 0x80;
        if (vk >= 'A' && vk <= 'Z') ch = shift ? vk : vk + 32;
        else if (vk >= '0' && vk <= '9') ch = shift ? ")!@#$%^&*("[vk - '0'] : vk;
        else if (vk == 0x20 || vk == 0x0d || vk == 0x08 || vk == 0x1b || vk == 0x09) ch = vk;
        else if (vk == 0xbd) ch = shift ? '_' : '-';
        else if (vk == 0xbe) ch = '.';
        else if (vk == 0xbc) ch = ',';
        if (ch) post_message(m->hwnd, 0x102 /*WM_CHAR*/, ch, m->lParam);
    }
    return TRUE;
}
WAPI("user32.dll", LRESULT, DispatchMessageA, (const MSG *m)) { return send(m->hwnd ? m->hwnd : g_main_hwnd, m->message, m->wParam, m->lParam); }
WAPI("user32.dll", LRESULT, SendMessageA, (HWND h, UINT m, WPARAM w, LPARAM l)) { return send(h, m, w, l); }
WAPI("user32.dll", BOOL, PostMessageA, (HWND h, UINT m, WPARAM w, LPARAM l)) { post_message(h, m, w, l); return TRUE; }
WAPI("user32.dll", void, PostQuitMessage, (int code)) { post_message(NULL, WM_QUIT, code, 0); }
WAPI("user32.dll", LRESULT, DefWindowProcA, (HWND h, UINT m, WPARAM w, LPARAM l)) {
    switch (m) {
    case WM_NCCREATE: return TRUE;
    case WM_CLOSE: send(h, WM_DESTROY, 0, 0); return 0;
    case WM_NCHITTEST: return 1;
    }
    return 0;
}
WAPI("user32.dll", LRESULT, CallWindowProcA, (WNDPROC p, HWND h, UINT m, WPARAM w, LPARAM l)) { return p ? GCALL(CONV_STD, p, h, m, w, l) : 0; }

/* ---------------- windows ---------------- */
WAPI("user32.dll", DWORD, RegisterClassExA, (const DWORD *wc)) {   /* an ATOM, zero-extended as on Windows */
    /* WNDCLASSEXA: cbSize, style, lpfnWndProc, cbClsExtra, cbWndExtra, hInstance, hIcon, hCursor, hbrBackground, lpszMenuName, lpszClassName, hIconSm */
    for (int i = 0; i < 16; i++) if (!g_classes[i].name[0]) {
        strncpy(g_classes[i].name, (const char *)wc[10], 63);
        g_classes[i].proc = (WNDPROC)wc[2]; g_classes[i].style = wc[1]; g_classes[i].extra = wc[4];
        ylog("RegisterClassExA(%s)", g_classes[i].name);
        return 0xC000 + i;
    }
    return 0;
}
WAPI("user32.dll", HWND, CreateWindowExA, (DWORD ex, const char *cls, const char *title, DWORD style, int x, int y, int w, int h,
                                         HWND parent, HMENU menu, HINSTANCE inst, void *param)) {
    struct wclass *c = NULL;
    for (int i = 0; i < 16; i++)
        if (((uintptr_t)cls < 0x10000 && (uintptr_t)cls == 0xC000u + i) || ((uintptr_t)cls >= 0x10000 && !strcasecmp(g_classes[i].name, cls))) c = &g_classes[i];
    if (!c) { ylog("CreateWindowExA: unknown class"); return NULL; }
    int i = 0; while (i < 8 && g_windows[i].used) i++;
    struct window *win = &g_windows[i];
    memset(win, 0, sizeof *win);
    win->used = 1; win->cls = c; win->proc = c->proc; win->style = style; win->exstyle = ex;
    if (title) strncpy(win->title, title, 127);
    win->rc.left = 0; win->rc.top = 0; win->rc.right = SCREEN_W; win->rc.bottom = SCREEN_H;
    HWND hwnd = HWND_OF(i);
    if (!g_main_hwnd) g_main_hwnd = hwnd;
    ylog("CreateWindowExA(class=%s, title=%s, %dx%d style=%08x) -> %p", c->name, title ? title : "", w, h, style, hwnd);
    /* CREATESTRUCT goes in the game heap: the game may keep its address */
    uint32_t *cs = malloc(48), v[12] = { (uint32_t)param, (uint32_t)inst, (uint32_t)menu, (uint32_t)parent, h, w, y, x, style, (uint32_t)title, (uint32_t)cls, ex };
    memcpy(cs, v, sizeof v);
    if (!send(hwnd, WM_NCCREATE, 0, (LPARAM)cs)) { ylog("WM_NCCREATE refused"); }
    LRESULT r = send(hwnd, WM_CREATE, 0, (LPARAM)cs);
    free(cs);
    if (r == -1) { win->used = 0; return NULL; }
    if (style & 0x10000000 /*WS_VISIBLE*/) { win->shown = 1; send(hwnd, WM_ACTIVATEAPP, 1, 0); send(hwnd, WM_ACTIVATE, 1, 0); send(hwnd, WM_SETFOCUS, 0, 0); }
    return hwnd;
}
WAPI("user32.dll", BOOL, ShowWindow, (HWND h, int cmd)) {
    struct window *w = win_get(h); if (!w) return FALSE;
    int was = w->shown;
    if (cmd && !w->shown) {
        w->shown = 1;
        send(h, WM_SHOWWINDOW, 1, 0); send(h, WM_ACTIVATEAPP, 1, 0); send(h, WM_ACTIVATE, 1, 0); send(h, WM_SETFOCUS, 0, 0);
    }
    return was;
}
WAPI("user32.dll", BOOL, DestroyWindow, (HWND h)) { struct window *w = win_get(h); if (!w) return FALSE; send(h, WM_DESTROY, 0, 0); w->used = 0; return TRUE; }
WAPI("user32.dll", BOOL, SetWindowPos, (HWND h, HWND after, int x, int y, int cx, int cy, UINT flags)) { return TRUE; }
WAPI("user32.dll", BOOL, GetClientRect, (HWND h, RECT *r)) { r->left = r->top = 0; r->right = SCREEN_W; r->bottom = SCREEN_H; return TRUE; }
/* YGO_WILD: three small windows on top of the game's own */
#define OTHER(h) ((uint32_t)(uintptr_t)(h) - 0x7001)
RECT g_others[3];
WAPI("user32.dll", BOOL, GetWindowRect, (HWND h, RECT *r)) { if (OTHER(h) < 3) { *r = g_others[OTHER(h)]; return TRUE; } r->left = r->top = 0; r->right = SCREEN_W; r->bottom = SCREEN_H; return TRUE; }
WAPI("user32.dll", BOOL, AdjustWindowRect, (RECT *r, DWORD style, BOOL menu)) { return TRUE; }
WAPI("user32.dll", BOOL, ClientToScreen, (HWND h, POINT *p)) { return TRUE; }
WAPI("user32.dll", BOOL, ScreenToClient, (HWND h, POINT *p)) { return TRUE; }
WAPI("user32.dll", BOOL, GetCursorPos, (POINT *p)) { *p = g_cursor; return TRUE; }
WAPI("user32.dll", BOOL, SetCursorPos, (int x, int y)) { g_cursor.x = x; g_cursor.y = y; return TRUE; }
int g_cursor_count;
WAPI("user32.dll", int, ShowCursor, (BOOL show)) { g_cursor_count += show ? 1 : -1; return g_cursor_count; }
WAPI("user32.dll", HICON, LoadIconA, (HINSTANCE i, const char *n)) { return (HICON)0x20001; }
WAPI("user32.dll", HCURSOR, LoadCursorA, (HINSTANCE i, const char *n)) { return (HCURSOR)0x20002; }
WAPI("user32.dll", LONG, GetWindowLongA, (HWND h, int idx)) {
    struct window *w = win_get(h); if (!w) return 0;
    switch (idx) { case -4: return (LONG)w->proc; case -16: return w->style; case -20: return w->exstyle; case -21: return w->userdata; case -12: return w->id; case -6: return (LONG)g_image; }
    return 0;
}
WAPI("user32.dll", LONG, SetWindowLongA, (HWND h, int idx, LONG v)) {
    struct window *w = win_get(h); if (!w) return 0;
    LONG old = w_GetWindowLongA(h, idx);
    switch (idx) { case -4: w->proc = (WNDPROC)v; break; case -16: w->style = v; break; case -20: w->exstyle = v; break; case -21: w->userdata = v; break; case -12: w->id = v; break; }
    return old;
}
WAPI("user32.dll", int, GetSystemMetrics, (int i)) {
    switch (i) { case 0: case 16: return SCREEN_W; case 1: case 17: return SCREEN_H; case 4: return 0; }
    return 0;
}
WAPI("user32.dll", BOOL, SetForegroundWindow, (HWND h)) { return TRUE; }
WAPI("user32.dll", HWND, SetFocus, (HWND h)) { return g_main_hwnd; }
WAPI("user32.dll", HWND, GetActiveWindow, (void)) { return g_main_hwnd; }
WAPI("user32.dll", HWND, GetTopWindow, (HWND h)) { return h ? NULL : g_others[0].right ? (HWND)0x7001 : g_main_hwnd; }
WAPI("user32.dll", HWND, GetWindow, (HWND h, UINT cmd)) { return OTHER(h) > 2 ? NULL : cmd == 4 || OTHER(h) == 2 ? g_main_hwnd : (HWND)((uint8_t *)h + 1); }
WAPI("user32.dll", DWORD, GetWindowThreadProcessId, (HWND h, DWORD *pid)) { if (pid) *pid = cur_teb()->pid; return cur_teb()->tid; }
WAPI("user32.dll", BOOL, EnumWindows, (void *proc, LPARAM lp)) {
    for (int i = 0; i < 8; i++) if (g_windows[i].used)
        if (!GCALL(CONV_STD, proc, HWND_OF(i), lp)) break;
    return TRUE;
}
WAPI("user32.dll", HMENU, GetMenu, (HWND h)) { return NULL; }
WAPI("user32.dll", BOOL, SetMenu, (HWND h, HMENU m)) { return TRUE; }
WAPI("user32.dll", DWORD, CheckMenuItem, (HMENU m, UINT id, UINT f)) { return (DWORD)-1; }
WAPI("user32.dll", UINT, GetMenuState, (HMENU m, UINT id, UINT f)) { return (UINT)-1; }
WAPI("user32.dll", BOOL, DrawMenuBar, (HWND h)) { return TRUE; }
WAPI("user32.dll", BOOL, WINNLSEnableIME, (HWND h, BOOL e)) { return TRUE; }
WAPI("user32.dll", int, MessageBoxA, (HWND h, const char *text, const char *cap, UINT type)) {
    ylog("MessageBox [%s]: %s", cap ? cap : "", text ? text : "");
    UINT kind = type & 0xf;
    return kind == 4 || kind == 3 ? 6 /*IDYES*/ : 1 /*IDOK*/;
}
WAPI("user32.dll", BOOL, IntersectRect, (RECT *d, const RECT *a, const RECT *b)) {
    d->left = a->left > b->left ? a->left : b->left; d->top = a->top > b->top ? a->top : b->top;
    d->right = a->right < b->right ? a->right : b->right; d->bottom = a->bottom < b->bottom ? a->bottom : b->bottom;
    if (d->left >= d->right || d->top >= d->bottom) { memset(d, 0, sizeof *d); return FALSE; }
    return TRUE;
}
WAPI("user32.dll", BOOL, OffsetRect, (RECT *r, int dx, int dy)) { r->left += dx; r->right += dx; r->top += dy; r->bottom += dy; return TRUE; }
WAPI("user32.dll", BOOL, SetRect, (RECT *r, int l, int t, int ri, int b)) { r->left = l; r->top = t; r->right = ri; r->bottom = b; return TRUE; }

/* ---------------- keyboard ---------------- */
WAPI("user32.dll", BOOL, GetKeyboardState, (BYTE *ks)) { memcpy(ks, g_keystate, 256); return TRUE; }
WAPI("user32.dll", HANDLE, GetKeyboardLayout, (DWORD tid)) { return (HANDLE)0x04090409; }
WAPI("user32.dll", UINT, MapVirtualKeyA, (UINT code, UINT type)) {
    static const BYTE vk_to_scan[256] = { [0x1b]=1, ['1']=2, ['2']=3, ['3']=4, ['4']=5, ['5']=6, ['6']=7, ['7']=8, ['8']=9, ['9']=10, ['0']=11,
        [0x08]=14, [0x09]=15, ['Q']=16, ['W']=17, ['E']=18, ['R']=19, ['T']=20, ['Y']=21, ['U']=22, ['I']=23, ['O']=24, ['P']=25, [0x0d]=28,
        [0x11]=29, ['A']=30, ['S']=31, ['D']=32, ['F']=33, ['G']=34, ['H']=35, ['J']=36, ['K']=37, ['L']=38, [0x10]=42, ['Z']=44, ['X']=45,
        ['C']=46, ['V']=47, ['B']=48, ['N']=49, ['M']=50, [0x20]=57, [0x26]=72, [0x25]=75, [0x27]=77, [0x28]=80 };
    if (type == 0) return vk_to_scan[code & 0xff];
    if (type == 1) { for (int i = 0; i < 256; i++) if (vk_to_scan[i] == code) return i; return 0; }
    if (type == 2) { if (code >= 'A' && code <= 'Z') return code; if (code >= '0' && code <= '9') return code; if (code == 0x20 || code == 0x0d) return code; return 0; }
    return 0;
}
WAPI("user32.dll", int, ToAscii, (UINT vk, UINT scan, const BYTE *ks, WORD *out, UINT flags)) {
    int shift = ks && (ks[0x10] & 0x80);
    int ch = 0;
    if (vk >= 'A' && vk <= 'Z') ch = shift ? vk : vk + 32;
    else if (vk >= '0' && vk <= '9') ch = vk;
    else if (vk == 0x20 || vk == 0x0d || vk == 0x08 || vk == 0x1b) ch = vk;
    else if (vk == 0xbd) ch = shift ? '_' : '-';
    else if (vk == 0xbe) ch = '.';
    if (!ch) return 0;
    *out = ch; return 1;
}

/* ---------------- printf family ---------------- */
WAPI("user32.dll", int, wvsprintfA, (char *buf, const char *fmt, va_list ap)) { return vsnprintf(buf, 1024, fmt, ap); }
int raw_wsprintfA(const uint32_t *a) { return vsnprintf((char *)(uintptr_t)a[0], 1024, (const char *)(uintptr_t)a[1], (va_list)(uintptr_t)(a + 2)); }
WAPI_CDECL("user32.dll", int, wsprintfA, (char *buf, const char *fmt, ...)) {
    va_list ap; va_start(ap, fmt); int n = vsnprintf(buf, 1024, fmt, ap); va_end(ap); return n;
}

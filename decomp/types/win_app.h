/* The window program base class, the table of programs by thread, and critical sections */
#pragma once
#include "std.h"

/* a critical section (vtable Lockable_Vtable) */
typedef struct Lockable {
    uint32_t vtbl;              /* 0x00 */
    uint8_t section[0x18];      /* 0x04  CRITICAL_SECTION */
} Lockable;
_Static_assert(sizeof(Lockable) == 0x1c, "Lockable");

/* vtable WinApp_Vtable, window messages. The Thread base is at 4 (vtable WinApp_ThreadVtable) */
typedef struct WinApp {
    uint32_t vtbl;              /* 0x00 */
    uint32_t thread_vtbl;       /* 0x04 */
    uint8_t unknown_08;         /* 0x08 */
    uint8_t running;            /* 0x09 */
    uint8_t unknown_0a[0x0a];   /* 0x0a */
    uint8_t window[8];          /* 0x14  the Window object */
    uint32_t hwnd;              /* 0x1c */
    uint8_t unknown_20[0x60];   /* 0x20 */
    uint8_t busy;               /* 0x80 */
    uint8_t unknown_81[3];      /* 0x81 */
    uint8_t in_main_loop;       /* 0x84 */
    uint8_t wait_while_busy;    /* 0x85 */
    uint8_t closing;            /* 0x86 */
    uint8_t blocking;           /* 0x87  sleep until a message comes */
    int32_t result;             /* 0x88 */
} WinApp;
_Static_assert(sizeof(WinApp) == 0x8c, "WinApp");
_Static_assert(offsetof(WinApp, hwnd) == 0x1c, "WinApp.hwnd");
_Static_assert(offsetof(WinApp, in_main_loop) == 0x84, "WinApp.in_main_loop");

/* what ThreadTable knows about one program */
typedef struct ThreadEntry {
    WinApp *app;                /* 0x00 */
    void *display;              /* 0x04  Display, the DirectDraw screen */
    void *canvas_display;       /* 0x08  the screen of canvases */
    void *object;               /* 0x0c  ThreadObject */
    uint32_t thread_id;         /* 0x10 */
} ThreadEntry;
_Static_assert(sizeof(ThreadEntry) == 0x14, "ThreadEntry");

typedef struct ThreadSlot {
    uint8_t owns;               /* 0x00 */
    ThreadEntry *entry;         /* 0x04 */
} ThreadSlot;
_Static_assert(sizeof(ThreadSlot) == 8, "ThreadSlot");

enum {
    WINAPP_WND_PROC = 0x00,
    WINAPP_START = 0x04,
    WINAPP_CLOSE = 0x08,
    WINAPP_MAIN_LOOP = 0x0c,
    WINAPP_GET_SETTINGS = 0x14,
};

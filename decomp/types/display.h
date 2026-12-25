/* The game's window and screen: DirectDraw, its surfaces and the frame that gets presented (vtable Display_Vtable) */
#pragma once
#include "surface.h"
#include "rect_list.h"

/* a vtable and one COM interface: DirectDraw itself, or the window clipper */
typedef struct ComHolder {
    uint32_t vtbl;              /* 0x00 */
    uint32_t com;               /* 0x04 */
} ComHolder;

/* std::list */
typedef struct DisplayHooks {
    uint8_t alloc;              /* 0x00 */
    uint32_t head;              /* 0x04 */
    uint32_t count;             /* 0x08 */
} DisplayHooks;

typedef struct Display {
    uint32_t vtbl;              /* 0x00 */
    ComHolder ddraw;            /* 0x04 */
    uint8_t fullscreen;         /* 0x0c */
    int32_t width;              /* 0x10 */
    int32_t height;             /* 0x14 */
    int32_t depth;              /* 0x18 */
    uint8_t changing_mode;      /* 0x1c */
    uint8_t mode_was_changed;   /* 0x1d  sleep a moment before going on */
    uint8_t no_erase;           /* 0x1e */
    Surface primary;            /* 0x20  its format is the screen's */
    Surface staging;            /* 0xa0  the frame converted for a palette screen */
    Surface back;               /* 0x120 what's drawn on */
    ComHolder clipper;          /* 0x1a0 */
    int32_t fade_level;         /* 0x1a8 0x100 is no fade */
    int32_t scroll_x;           /* 0x1ac */
    int32_t scroll_y;           /* 0x1b0 */
    uint32_t window;            /* 0x1b4 HWND */
    int32_t menu_height;        /* 0x1b8 */
    DisplayHooks before_dc;     /* 0x1bc */
    DisplayHooks after_dc;      /* 0x1c8 */
    DisplayHooks dc_painters;   /* 0x1d4 */
    uint8_t lost;               /* 0x1e0 set on activation, the surfaces need checking */
    RectList dirty;             /* 0x1e4 */
    uint8_t menu_shown;         /* 0x230 */
} Display;
_Static_assert(sizeof(Display) == 0x234, "Display");
_Static_assert(offsetof(Display, back) == 0x120, "Display.back");
_Static_assert(offsetof(Display, dirty) == 0x1e4, "Display.dirty");

enum {
    DISPLAY_HANDLE_MESSAGE = 0x00,
    DISPLAY_UPDATE = 0x04,
    DISPLAY_PRESENT_RECTS = 0x08,
    DISPLAY_DELETE = 0x0c,
};

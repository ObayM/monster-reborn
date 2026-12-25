/* Things the display calls every frame. Each kind sits on one of the display's three lists */
#pragma once
#include "std.h"

/* base vtable Hook_Vtable; under the GDI text UnderHook_Vtable, over it OverHook_Vtable, with a device context GdiHook_Vtable */
typedef struct Hook {
    uint32_t vtbl;              /* 0x00 */
    uint32_t unknown_04;        /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint8_t enabled;            /* 0x0c */
} Hook;
_Static_assert(sizeof(Hook) == 0x10, "Hook");

enum {
    HOOK_DRAW_DC = 0x00,
    HOOK_DRAW_ON_DISPLAY_SURFACE = 0x04,
    HOOK_DRAW_ON_DISPLAY = 0x08,
    HOOK_DELETE = 0x0c,
    HOOK_DRAW = 0x10,
};

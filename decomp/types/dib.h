/* A top-down DIB section with its own memory DC (vtable Dib_Vtable) */
#pragma once
#include "std.h"

typedef struct Dib {
    uint32_t vtbl;              /* 0x00 */
    void *bits;                 /* 0x04 */
    int32_t width;              /* 0x08 */
    int32_t height;             /* 0x0c */
    uint32_t bit_count;         /* 0x10 */
    uint32_t bitmap;            /* 0x14  HBITMAP */
    uint32_t dc;                /* 0x18 */
} Dib;
_Static_assert(sizeof(Dib) == 0x1c, "Dib");
_Static_assert(offsetof(Dib, dc) == 0x18, "Dib.dc");

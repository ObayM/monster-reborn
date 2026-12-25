/* The scroll bars of the trunk list (vtable TrunkBar_Vtable) and of the card text (vtable DetailBar_Vtable) */
#pragma once
#include "std.h"
#include "popup.h"
#include "image_list.h"

typedef struct ThinScrollBar {
    Control control;            /* 0x00 */
    int32_t pressed_part;       /* 0x24 */
    int32_t pointed_part;       /* 0x28  -1 up arrow, 1 down arrow */
    int32_t unknown_2c;         /* 0x2c */
    int32_t unknown_30;         /* 0x30 */
    int32_t unknown_34;         /* 0x34 */
    int32_t unknown_38;         /* 0x38 */
    uint8_t enabled;            /* 0x3c */
    int32_t width;              /* 0x40 */
    int32_t arrow_height;       /* 0x44 */
    int32_t thumb_height;       /* 0x48 */
    int32_t track_height;       /* 0x4c */
    uint8_t unknown_50;         /* 0x50 */
    int32_t value;              /* 0x54 */
    int32_t min;                /* 0x58 */
    int32_t max;                /* 0x5c */
    int32_t page;               /* 0x60 */
    Layout pictures;            /* 0x64 */
} ThinScrollBar;
_Static_assert(sizeof(ThinScrollBar) == 0xf0, "ThinScrollBar");
_Static_assert(offsetof(ThinScrollBar, value) == 0x54, "ThinScrollBar.value");

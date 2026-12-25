/* The counter of the side deck screen: how many more cards went one way than the other (vtable SideBalance_Vtable) */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "image_list.h"
#include "surface.h"
#include "label.h"

typedef struct SideBalance {
    ScreenObject base;          /* 0x000 */
    Layout pictures;            /* 0x010  deck_c/kaban_swap.txt */
    int32_t balance;            /* 0x09c  -15 to 15 */
    int32_t previous;           /* 0x0a0 */
    int32_t time;               /* 0x0a4  since the sign changed */
    Surface panels[3];          /* 0x0a8 */
    int32_t front;              /* 0x228  which of panels, 0 or 1 */
    int32_t back;               /* 0x22c */
    Label numbers[2];           /* 0x230  the balance and the one before */
    int32_t mark0_x;            /* 0x3e0 */
    int32_t mark0_y;            /* 0x3e4 */
    int32_t mark1_x;            /* 0x3e8 */
    int32_t mark1_y;            /* 0x3ec */
    uint8_t unknown_3f0[8];     /* 0x3f0 */
} SideBalance;
_Static_assert(sizeof(SideBalance) == 0x3f8, "SideBalance");
_Static_assert(offsetof(SideBalance, panels) == 0xa8, "SideBalance.panels");
_Static_assert(offsetof(SideBalance, numbers) == 0x230, "SideBalance.numbers");

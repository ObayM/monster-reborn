/* The list of the trunk's cards beside the deck, with its sort buttons (vtable TrunkPanel_Vtable) */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "image_list.h"
#include "surface.h"
#include "button.h"
#include "label.h"
#include "thin_scroll_bar.h"

typedef struct TrunkPanel {
    ScreenObject base;          /* 0x00 */
    ThinScrollBar scroll;       /* 0x10 */
    int32_t sliding;            /* 0x100  1 opening, 2 closing */
    int32_t open;               /* 0x104  0 to 0x100 */
    uint8_t toggled;            /* 0x108 */
    uint32_t time;              /* 0x10c */
    int32_t was_open;           /* 0x110 */
    int32_t sort;               /* 0x114  -1 for none */
    int32_t sort_variant;       /* 0x118 */
    Layout pictures;            /* 0x11c  deck_c/kaban_list.txt */
    Surface surface;            /* 0x1a8 */
    uint32_t table;             /* 0x228  DeckTable */
    Button buttons[8];          /* 0x22c */
    uint8_t names[10][0xdc];    /* 0x86c  text sprites with the card names */
    Label columns[5][10];       /* 0x1104  what is written on each of the 10 visible lines */
    Label sort_kind;            /* 0x3b34 */
    Label sort_order;           /* 0x3c0c */
    int32_t blend;              /* 0x3ce4 */
    Label copies[10];           /* 0x3ce8 */
    Label limits[10];           /* 0x4558 */
} TrunkPanel;
_Static_assert(sizeof(TrunkPanel) == 0x4dc8, "TrunkPanel");
_Static_assert(offsetof(TrunkPanel, table) == 0x228, "TrunkPanel.table");
_Static_assert(offsetof(TrunkPanel, sort_kind) == 0x3b34, "TrunkPanel.sort_kind");
_Static_assert(offsetof(TrunkPanel, copies) == 0x3ce8, "TrunkPanel.copies");

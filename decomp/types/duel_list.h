/* The popup that shows up to five cards of a list to pick from, and its scroll bar */
#pragma once
#include "popup.h"

typedef struct ScrollBar {      /* vtable ScrollBar_Vtable, DuelScrollBar_Vtable in the card list */
    Control control;            /* 0x00 */
    int32_t pointed_part;       /* 0x24  -1 and 1 the arrows */
    int32_t reported_part;      /* 0x28 */
    int32_t drag_mode;          /* 0x2c  3 while the knob is dragged */
    int32_t drag_position;      /* 0x30 */
    uint32_t unknown_34;        /* 0x34 */
    uint32_t unknown_38;        /* 0x38 */
    uint8_t shown;              /* 0x3c */
    int32_t height;             /* 0x40 */
    int32_t arrow_width;        /* 0x44 */
    int32_t knob_width;         /* 0x48 */
    int32_t track_width;        /* 0x4c */
    uint32_t unknown_50;        /* 0x50 */
    int32_t value;              /* 0x54 */
    int32_t minimum;            /* 0x58 */
    int32_t maximum;            /* 0x5c */
    uint32_t unknown_60;        /* 0x60 */
    Layout pictures;            /* 0x64 */
    uint32_t style;             /* 0xf0  1 has a turning knob */
} ScrollBar;
_Static_assert(sizeof(ScrollBar) == 0xf4, "ScrollBar");
_Static_assert(offsetof(ScrollBar, value) == 0x54, "ScrollBar.value");

/* which list it is. 0x2a to 0x2e are lists of card names to declare, by card frame */
enum {
    LIST_FUSION = 1,
    LIST_SELECT = 2,
    LIST_GRAVE = 3,
    LIST_BANISHED = 4,
    LIST_DECLARE_FIRST = 0x2a,
    LIST_DECLARE_LAST = 0x2e,
};

typedef struct DuelList {       /* vtable DuelList_Vtable */
    Popup popup;                /* 0x00 */
    uint32_t player;            /* 0x34 */
    int32_t kind;               /* 0x38  LIST_ */
    uint32_t frames;            /* 0x3c */
    Layout pictures;            /* 0x40 */
    Layout mark_pictures;       /* 0xcc */
    SharedRef slots[5];         /* 0x158  the five cards shown */
    Vector cards;               /* 0x1a8  card numbers, only for the lists to declare from */
    int32_t selected_slot;      /* 0x1b8 */
    int32_t unknown_1bc;        /* 0x1bc */
    ScrollBar scroll;           /* 0x1c0 */
} DuelList;
_Static_assert(sizeof(DuelList) == 0x2b4, "DuelList");
_Static_assert(offsetof(DuelList, scroll) == 0x1c0, "DuelList.scroll");

enum {
    DUEL_LIST_CHOOSE = 0x30,
};

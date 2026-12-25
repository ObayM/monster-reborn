/* The screen for changing the side deck between the duels of a match (SideDeck_Current) */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "deck_card_info.h"
#include "deck_table.h"
#include "deck_windows.h"

typedef struct SideDeck {
    uint32_t vtbl;              /* 0x0000 */
    uint8_t unknown_04[8];      /* 0x0004 */
    uint32_t game;              /* 0x000c  Game */
    Layout background;          /* 0x0010  deck_c/kabegami.txt */
    uint8_t unknown_9c[4];      /* 0x009c */
    DeckCardInfo card_info;     /* 0x00a0 */
    uint8_t unknown_48c[0x80];  /* 0x048c */
    int32_t last_mouse_x;       /* 0x050c */
    int32_t last_mouse_y;       /* 0x0510 */
    int32_t still_frames;       /* 0x0514 */
    DeckTable table;            /* 0x0518 */
    uint8_t unknown_1110[0x14]; /* 0x1110 */
    WindowStack windows;        /* 0x1124 */
    uint8_t unknown_1144[4];    /* 0x1144 */
    Button back;                /* 0x1148 */
} SideDeck;
_Static_assert(offsetof(SideDeck, card_info) == 0xa0, "SideDeck.card_info");
_Static_assert(offsetof(SideDeck, table) == 0x518, "SideDeck.table");
_Static_assert(offsetof(SideDeck, back) == 0x1148, "SideDeck.back");

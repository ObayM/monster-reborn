/* The card details panel of the deck editor and side deck screen (vtable DeckCardInfo_Vtable) */
#pragma once
#include "std.h"
#include "card_info.h"
#include "image_list.h"
#include "surface.h"
#include "thin_scroll_bar.h"

typedef struct DeckCardInfo {
    CardInfo info;              /* 0x000 */
    int32_t mode;               /* 0x1e0  0 editing the deck, 1 changing the side deck */
    int32_t turn_time;          /* 0x1e4  to 0x100, the picture changes at 0x80 */
    int32_t turn_state;         /* 0x1e8  0 none, 1 and 3 turning (one counts up, one down), 2 turned */
    int32_t previous_card;      /* 0x1ec */
    Layout pictures;            /* 0x1f0  deck_c/kaban_detail.txt or kaban_swap.txt */
    Surface picture;            /* 0x27c */
    ThinScrollBar scroll;       /* 0x2fc */
} DeckCardInfo;
_Static_assert(sizeof(DeckCardInfo) == 0x3ec, "DeckCardInfo");
_Static_assert(offsetof(DeckCardInfo, pictures) == 0x1f0, "DeckCardInfo.pictures");
_Static_assert(offsetof(DeckCardInfo, scroll) == 0x2fc, "DeckCardInfo.scroll");

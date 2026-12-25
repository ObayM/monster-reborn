/* The panel that describes a card, and the detail panel of the duel built on it */
#pragma once
#include "popup.h"
#include "image_list.h"
#include "card_view.h"

/* a pointer to a text layout object (vtable TextLayoutRef_Vtable, base TextLayoutRef_BaseVtable) */
typedef struct TextLayoutRef {
    uint32_t vtbl;              /* 0x00 */
    SharedRef layout;           /* 0x04 */
} TextLayoutRef;
_Static_assert(sizeof(TextLayoutRef) == 0x14, "TextLayoutRef");

/* the scroll bar of the detail panel (vtable DetailScrollBar_Vtable, base ScrollBar ScrollBar_Vtable). Same start as ScrollBar
 * of duel_list.h, but its pictures are one surface */
typedef struct DetailScrollBar {
    Control control;            /* 0x00  control.screen is the mouse */
    int32_t pointed_part;       /* 0x24 */
    int32_t reported_part;      /* 0x28 */
    int32_t drag_mode;          /* 0x2c */
    int32_t drag_position;      /* 0x30 */
    int32_t drag_grab;          /* 0x34 */
    uint32_t unknown_38;        /* 0x38 */
    uint8_t shown;              /* 0x3c */
    int32_t breadth;            /* 0x40 */
    int32_t arrow_length;       /* 0x44 */
    int32_t knob_length;        /* 0x48 */
    int32_t track_length;       /* 0x4c */
    uint8_t horizontal;         /* 0x50 */
    int32_t value;              /* 0x54 */
    int32_t minimum;            /* 0x58 */
    int32_t maximum;            /* 0x5c */
    int32_t step;               /* 0x60 */
    Surface *picture;           /* 0x64 */
} DetailScrollBar;
_Static_assert(sizeof(DetailScrollBar) == 0x68, "DetailScrollBar");
_Static_assert(offsetof(DetailScrollBar, value) == 0x54, "DetailScrollBar.value");

typedef struct CardInfo {       /* vtable CardInfo_Vtable */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c */
    int32_t card;               /* 0x10  the one asked for */
    int32_t shown_card;         /* 0x14  the one the text was built for */
    uint32_t art_user_vtbl;     /* 0x18  keeps CardArt's lists loaded */
    Layout pictures;            /* 0x1c */
    String html;                /* 0xa8 */
    SharedRef style;            /* 0xb8  of the text layout */
    TextLayoutRef text_layout;  /* 0xc8 */
    uint8_t text_sprite[0xdc];  /* 0xdc  a TextSprite */
    int32_t unknown_1b8;        /* 0x1b8 */
    int32_t left;               /* 0x1bc */
    int32_t top;                /* 0x1c0 */
    int32_t right;              /* 0x1c4 */
    int32_t bottom;             /* 0x1c8 */
    uint32_t name_color;        /* 0x1cc */
    uint32_t type_color;        /* 0x1d0 */
    uint32_t text_color;        /* 0x1d4 */
    uint32_t stats_color;       /* 0x1d8 */
    DetailScrollBar *scroll;    /* 0x1dc */
} CardInfo;
_Static_assert(sizeof(CardInfo) == 0x1e0, "CardInfo");
_Static_assert(offsetof(CardInfo, text_sprite) == 0xdc, "CardInfo.text_sprite");
_Static_assert(offsetof(CardInfo, left) == 0x1bc, "CardInfo.left");

enum {
    CARDINFO_DELETE = 0x00,
    CARDINFO_IS_ACTIVE = 0x04,
    CARDINFO_SCROLL = 0x08,
    CARDINFO_DRAW = 0x0c,
    CARDINFO_UPDATE_SCROLL_BAR = 0x10,
    CARDINFO_REFRESH = 0x14,
    CARDINFO_DRAW_TEXT = 0x18,
    CARDINFO_DRAW_FRAME_ROW = 0x20,
    CARDINFO_SET_CARD = 0x24,
};

typedef struct DuelDetail {     /* vtable DuelDetail_Vtable */
    CardInfo info;              /* 0x000 */
    Layout pictures;            /* 0x1e0  duel/detail/detail.txt */
    DetailScrollBar scroll;     /* 0x26c */
} DuelDetail;
_Static_assert(sizeof(DuelDetail) == 0x2d4, "DuelDetail");
_Static_assert(offsetof(DuelDetail, scroll) == 0x26c, "DuelDetail.scroll");

/* The cards as they are drawn during a duel: where each one lies, its pictures and how it is moving */
#pragma once
#include "card_pile.h"
#include "image_list.h"
#include "surface.h"

/* where a card view lies. place is enum place of duel.h */
typedef union CardSpot {
    uint16_t word;
    struct {
        uint16_t player : 1;
        uint16_t place : 5;
        uint16_t index : 8;
        uint16_t defense : 1;       /* lies sideways */
        uint16_t face_up : 1;
    };
} CardSpot;
_Static_assert(sizeof(CardSpot) == 2, "CardSpot");

/* one card picture turned to an angle, loaded when first asked for (vtable CardPicture_Vtable) */
typedef struct CardPicture {
    Surface surface;            /* 0x00 */
    int32_t angle;              /* 0x80 */
    uint32_t scale;             /* 0x84  0x10000 is full size, 0 too */
    uint8_t dirty;              /* 0x88  to be drawn again */
    ImageList *list;            /* 0x8c  CardArt_FullList or CardArt_MiniList */
    uint32_t card;              /* 0x90 */
} CardPicture;
_Static_assert(sizeof(CardPicture) == 0x94, "CardPicture");

/* the pictures of one card (vtable CardArt_Vtable) */
typedef struct CardArt {
    uint32_t vtbl;              /* 0x00 */
    int32_t card;               /* 0x04  -1: none */
    SharedRef field_turned[3];  /* 0x08  CardPicture at 90, 180 and 270 degrees */
    SharedRef hand;             /* 0x38  CardPicture */
    SharedRef hand_turned;      /* 0x48  CardPicture, upside down */
} CardArt;
_Static_assert(sizeof(CardArt) == 0x58, "CardArt");

typedef struct CardView {       /* vtable CardView_Vtable */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c  0x100 */
    uint32_t card;              /* 0x10 */
    int32_t move_progress;      /* 0x14  0x100 when it has arrived */
    int32_t effect;             /* 0x18 */
    int32_t effect_timer;       /* 0x1c */
    uint8_t visible;            /* 0x20 */
    uint8_t upright;            /* 0x21  never turned towards a player */
    uint8_t target_fixed;       /* 0x22  to_x and to_y are not worked out again from spot */
    CardSpot spot;              /* 0x24 */
    CardSpot old_spot;          /* 0x26 */
    int32_t from_x;             /* 0x28 */
    int32_t from_y;             /* 0x2c */
    int32_t x;                  /* 0x30  the middle of the card */
    int32_t y;                  /* 0x34 */
    int32_t to_x;               /* 0x38 */
    int32_t to_y;               /* 0x3c */
    int32_t angle;              /* 0x40  0x200 is a full turn */
    int32_t scale;              /* 0x44  16.16 */
    int32_t face;               /* 0x48  0 back, 0x100 front */
    int32_t attack;             /* 0x4c */
    int32_t defense;            /* 0x50 */
    CardArt art;                /* 0x54 */
    uint32_t number_vtbl;       /* 0xac  writes numbers with NumberFont_Pictures */
    uint32_t number_digits;     /* 0xb0 */
    int32_t number_width;       /* 0xb4 */
} CardView;
_Static_assert(sizeof(CardView) == 0xb8, "CardView");
_Static_assert(offsetof(CardView, spot) == 0x24, "CardView.spot");
_Static_assert(offsetof(CardView, art) == 0x54, "CardView.art");

enum {
    CARDVIEW_DELETE = 0x00,
    CARDVIEW_IS_MOVING = 0x04,
    CARDVIEW_UPDATE = 0x08,
    CARDVIEW_DRAW = 0x0c,
    CARDVIEW_SET_CARD = 0x10,
    CARDVIEW_CONTAINS = 0x14,
};

/* one player's card views */
typedef struct SideViews {
    Vector hand;                /* 0x00  of SharedRef to CardView */
    SharedRef table[21];        /* 0x10  to CardView. 0 to 10 by place and index, 16 up: a second row */
    Pile deck;                  /* 0x160 */
    Pile fusion;                /* 0x220 */
    Pile grave;                 /* 0x2e0 */
    Pile banished;              /* 0x3a0 */
} SideViews;
_Static_assert(sizeof(SideViews) == 0x460, "SideViews");
_Static_assert(offsetof(SideViews, deck) == 0x160, "SideViews.deck");

/* Duel_CardViews points at this */
typedef struct CardViews {
    SideViews side[2];
} CardViews;
_Static_assert(sizeof(CardViews) == 0x8c0, "CardViews");

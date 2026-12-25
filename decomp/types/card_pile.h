/* A pile of cards lying on the table (deck, graveyard, fusion deck, banished) and the banishing animation */
#pragma once
#include "std.h"
#include "image_list.h"

/* what Pile.mode can be */
enum {
    PILE_STILL = 0,
    PILE_SHUFFLE = 6,
    PILE_NEW_TOP = 7,           /* a card arrives, then becomes the top one */
    PILE_FLIP = 8,
    PILE_FLASH = 9,
};

/* a card as drawn on the table, with a height (vtable Pile_Vtable, the banished pile BanishedPile_Vtable) */
typedef struct Pile {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_08[4];      /* 0x08 */
    uint32_t layer;             /* 0x0c */
    uint32_t card;              /* 0x10 */
    int32_t move_progress;      /* 0x14  0x100 when it has arrived */
    int32_t mode;               /* 0x18  PILE_ */
    int32_t timer;              /* 0x1c */
    uint8_t unknown_20[4];      /* 0x20 */
    uint16_t spot;              /* 0x24  bit 0 player, bits 1 to 5 place, 6 to 13 index of the top card, 15 face up */
    uint8_t unknown_26[2];      /* 0x26 */
    int32_t x;                  /* 0x28 */
    int32_t y;                  /* 0x2c */
    uint8_t unknown_30[0x7c];   /* 0x30 */
    uint32_t number_vtbl;       /* 0xac  writes a number with NumberFont_Pictures */
    uint32_t number_digits;     /* 0xb0 */
    int32_t number_width;       /* 0xb4 */
    int32_t count;              /* 0xb8  cards in the pile */
    uint32_t new_top;           /* 0xbc */
} Pile;
_Static_assert(sizeof(Pile) == 0xc0, "Pile");
_Static_assert(offsetof(Pile, spot) == 0x24, "Pile.spot");
_Static_assert(offsetof(Pile, count) == 0xb8, "Pile.count");

enum {
    PILE_DELETE = 0x00,
    PILE_UPDATE = 0x08,
    PILE_DRAW = 0x0c,
    PILE_SET_CARD = 0x10,
    PILE_HIT_TEST = 0x14,
    PILE_ADD_CARD = 0x18,
    PILE_REMOVE_CARD = 0x1c,
};

typedef struct BanishEffect {   /* vtable BanishEffect_Vtable */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_08[8];      /* 0x08 */
    int32_t time;               /* 0x10  to 0x100 */
    uint32_t picture;           /* 0x14 */
    uint16_t spot;              /* 0x18  like Pile.spot */
    uint32_t card_pictures;     /* 0x1c */
    Layout pictures;            /* 0x20 */
} BanishEffect;
_Static_assert(sizeof(BanishEffect) == 0xac, "BanishEffect");

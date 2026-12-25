/* A card lying in a row of the deck editor (vtable CardTile_Vtable) */
#pragma once
#include "std.h"
#include "screen_object.h"

/* which card picture to show (vtable CardArt_Vtable), the pictures are shared by all of them */
typedef struct CardSprite {
    uint32_t vtbl;              /* 0x00 */
    uint32_t card;              /* 0x04 */
} CardSprite;
_Static_assert(sizeof(CardSprite) == 8, "CardSprite");

/* what CardTile.motion can be */
enum {
    TILE_GLIDE = 0,
    TILE_BOUNCE = 1,            /* overshoots, then settles */
    TILE_SPIRAL = 2,
};

typedef struct CardTile {
    ScreenObject base;          /* 0x00 */
    CardSprite sprite;          /* 0x10 */
    int32_t row;                /* 0x18  0 main, 1 side, 2 fusion, 3 trunk */
    uint8_t remove;             /* 0x1c  taken out of its row on the next update */
    uint8_t unknown_1d;         /* 0x1d */
    uint8_t unknown_1e;         /* 0x1e */
    int32_t motion;             /* 0x20  TILE_ */
    int32_t peak_x;             /* 0x24  where a bounce turns back */
    int32_t peak_y;             /* 0x28  the distance left in a spiral */
    uint32_t unknown_2c;        /* 0x2c */
    double direction;           /* 0x30  of a spiral */
    int32_t spin;               /* 0x38 */
    int32_t end_scale;          /* 0x3c */
    int32_t start_scale;        /* 0x40 */
    int32_t picked;             /* 0x44  marked as part of a group */
    uint32_t next_card;         /* 0x48  shown from halfway through a turn over */
    int32_t copies;             /* 0x4c  in the trunk */
    uint32_t card;              /* 0x50 */
    int32_t x;                  /* 0x54 */
    int32_t y;                  /* 0x58 */
    int32_t from_x;             /* 0x5c */
    int32_t from_y;             /* 0x60 */
    int32_t to_x;               /* 0x64 */
    int32_t to_y;               /* 0x68 */
    uint16_t face;              /* 0x6c  bit 15 face up */
    uint16_t face_wanted;       /* 0x6e */
    int32_t spiral_at_turn;     /* 0x70  turn value that starts TILE_ 4, -1 for never */
    int32_t turn;               /* 0x74  0x100 face up, 0 face down */
    int32_t scale;              /* 0x78  0x10000 is full size */
    int32_t angle;              /* 0x7c */
    int32_t time;               /* 0x80  of the move, 0x100 when it has arrived */
    uint8_t moving;             /* 0x84 */
    int32_t grab_x;             /* 0x88  from the mouse while dragged */
    int32_t grab_y;             /* 0x8c */
} CardTile;
_Static_assert(sizeof(CardTile) == 0x90, "CardTile");
_Static_assert(offsetof(CardTile, card) == 0x50, "CardTile.card");
_Static_assert(offsetof(CardTile, time) == 0x80, "CardTile.time");

enum {
    TILE_DELETE = 0x00,
    TILE_IS_MOVING = 0x04,
    TILE_UPDATE = 0x08,
    TILE_DRAW = 0x0c,
};

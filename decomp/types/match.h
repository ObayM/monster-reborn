/* The screens after a duel: the board of a match and the prize cards */
#pragma once
#include "std.h"
#include "image_list.h"
#include "surface.h"

/* shown between the duels of a match (vtable MatchBanner_Vtable) */
typedef struct MatchBanner {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_08[8];      /* 0x08 */
    int32_t stage;              /* 0x10  0 to 5 */
    int32_t frame;              /* 0x14 */
    uint8_t running;            /* 0x18 */
    Layout pictures;            /* 0x1c */
} MatchBanner;
_Static_assert(sizeof(MatchBanner) == 0xa8, "MatchBanner");

/* a spark that grows and shrinks on a prize card (vtable Spark_Vtable) */
typedef struct Spark {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_08[8];      /* 0x08 */
    int32_t x;                  /* 0x10 */
    int32_t y;                  /* 0x14 */
    int32_t time;               /* 0x18  to 0x100 */
    uint32_t picture;           /* 0x1c */
} Spark;
_Static_assert(sizeof(Spark) == 0x20, "Spark");

/* the cards won (vtable Prize_Vtable) */
typedef struct Prize {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_08[8];      /* 0x08 */
    int32_t time;               /* 0x10 */
    int32_t leave_time;         /* 0x14  counts down before the next cards */
    uint8_t running;            /* 0x18 */
    int32_t count;              /* 0x1c  3 after a match, else 1 */
    uint32_t cards[3];          /* 0x20 */
    uint32_t is_new[3];         /* 0x2c */
    int32_t dry_count;          /* 0x38  saved as Prize_DryCount */
    uint8_t again;              /* 0x3c  there are more cards to get */
    uint8_t names[3][0xdc];     /* 0x40  text sprites */
    Spark sparks[8];            /* 0x2d4 */
    uint32_t card_pictures;     /* 0x3d4 */
    Surface title;              /* 0x3d8 */
    Surface new_mark;           /* 0x458 */
    Layout pictures;            /* 0x4d8 */
} Prize;
_Static_assert(sizeof(Prize) == 0x564, "Prize");
_Static_assert(offsetof(Prize, sparks) == 0x2d4, "Prize.sparks");
_Static_assert(offsetof(Prize, pictures) == 0x4d8, "Prize.pictures");

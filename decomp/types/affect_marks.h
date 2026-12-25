/* The marks that show which cards affect the one pointed at (vtable AffectMarks_Vtable) */
#pragma once
#include "image_list.h"
#include "surface.h"

typedef struct AffectMarks {
    uint32_t vtbl;              /* 0x00 */
    uint8_t busy;               /* 0x04 */
    uint32_t effect_kind;       /* 0x08 */
    uint32_t unknown_0c;        /* 0x0c  starts as 0x101 */
    uint32_t phase;             /* 0x10  0..255, scrolls the strips */
    uint32_t unknown_14;        /* 0x14 */
    Layout layout;              /* 0x18  duel/effect/affect.txt */
    Surface strip;              /* 0xa4 */
    uint32_t card_view;         /* 0x124 the card pointed at last time */
    uint32_t mode;              /* 0x128 */
} AffectMarks;
_Static_assert(offsetof(AffectMarks, layout) == 0x18, "AffectMarks.layout");
_Static_assert(offsetof(AffectMarks, strip) == 0xa4, "AffectMarks.strip");
_Static_assert(sizeof(AffectMarks) == 0x12c, "AffectMarks");

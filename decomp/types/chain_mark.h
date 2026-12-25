/* The chain numbers shown over the cards of a chain */
#pragma once
#include "card_view.h"

typedef struct ChainMark {      /* vtable ChainMark_Vtable */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c  number + 0x120 */
    int32_t time;               /* 0x10  stops at 0x80 until resumed, gone at 0xc0 */
    int32_t number;             /* 0x14 */
    uint8_t resume;             /* 0x18 */
    CardSpot spot;              /* 0x1a */
} ChainMark;
_Static_assert(sizeof(ChainMark) == 0x1c, "ChainMark");
_Static_assert(offsetof(ChainMark, spot) == 0x1a, "ChainMark.spot");

enum {
    CHAINMARK_DELETE = 0x00,
    CHAINMARK_IS_ANIMATING = 0x04,
    CHAINMARK_STEP = 0x08,
    CHAINMARK_DRAW = 0x0c,
};

/* ChainMarks_Instance points at this */
typedef struct ChainMarks {
    uint32_t unknown_00;        /* 0x00 */
    Vector marks;               /* 0x04  of SharedRef to ChainMark */
} ChainMarks;
_Static_assert(sizeof(ChainMarks) == 0x14, "ChainMarks");

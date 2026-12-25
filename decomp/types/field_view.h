/* The background of the duel: the field of the current terrain and the zones blocked on it */
#pragma once
#include "std.h"
#include "image_list.h"

/* the flash while the terrain changes (vtable TerrainFade_Vtable) */
typedef struct TerrainFade {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_08[8];      /* 0x08 */
    int32_t time;               /* 0x10  to 0x280 */
    int32_t terrain;            /* 0x14 */
    uint32_t pictures;          /* 0x18  the field's picture list */
} TerrainFade;
_Static_assert(sizeof(TerrainFade) == 0x1c, "TerrainFade");

typedef struct FieldView {      /* vtable FieldView_Vtable, the one in FieldView_Instance */
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_08[8];      /* 0x08 */
    int32_t time;               /* 0x10  starts over at 0x180 */
    int32_t counter;            /* 0x14 */
    int32_t terrain;            /* 0x18  the one drawn */
    int32_t next_terrain;       /* 0x1c */
    uint8_t marked_player;      /* 0x20  negative (0xff) for none */
    uint8_t marked_zone;        /* 0x21 */
    uint32_t blocked;           /* 0x24  3 bits per zone, ten zones */
    Layout pictures;            /* 0x28 */
    Layout ground_pictures;     /* 0xb4  duel/effect/chinka.txt */
    TerrainFade fade;           /* 0x140 */
    SharedRef current;          /* 0x15c */
} FieldView;
_Static_assert(sizeof(FieldView) == 0x16c, "FieldView");
_Static_assert(offsetof(FieldView, blocked) == 0x24, "FieldView.blocked");
_Static_assert(offsetof(FieldView, fade) == 0x140, "FieldView.fade");

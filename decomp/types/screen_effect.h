/* The animations played over the duel field: setting, summoning and activating cards, fusion, dice, coins */
#pragma once
#include "anim.h"
#include "card_view.h"
#include "image_list.h"
#include "surface.h"

/* what they all start with. Each one is on the duel field's list and has the EFFECT_ slots of anim.h */
typedef struct ScreenEffect {
    uint32_t vtbl;              /* 0x00 */
    uint8_t busy;               /* 0x04 */
    uint32_t effect_kind;       /* 0x08 */
    uint32_t layer;             /* 0x0c */
    int32_t time;               /* 0x10 */
} ScreenEffect;
_Static_assert(sizeof(ScreenEffect) == 0x14, "ScreenEffect");

typedef struct SetEffect {      /* vtable SetEffect_Vtable, duel/effect/set.txt */
    ScreenEffect effect;        /* 0x00 */
    int32_t x;                  /* 0x14 */
    int32_t y;                  /* 0x18 */
    uint16_t spot;              /* 0x1c  CardSpot */
    uint8_t is_monster;         /* 0x1e */
    Layout pictures;            /* 0x20 */
    CardArt art;                /* 0xac */
    int32_t ring[8][2];         /* 0x104  random points around the card */
} SetEffect;
_Static_assert(offsetof(SetEffect, art) == 0xac, "SetEffect.art");
_Static_assert(offsetof(SetEffect, ring) == 0x104, "SetEffect.ring");
_Static_assert(sizeof(SetEffect) == 0x144, "SetEffect");

typedef struct SpSummonEffect { /* vtable SpSummonEffect_Vtable, duel/effect/sp_summon.txt */
    ScreenEffect effect;        /* 0x00 */
    int32_t x;                  /* 0x14 */
    int32_t y;                  /* 0x18 */
    uint16_t spot;              /* 0x1c  CardSpot */
    uint32_t card;              /* 0x20  0 when it isn't shown */
    CardArt art;                /* 0x24 */
    Layout pictures;            /* 0x7c */
    Surface canvas;             /* 0x108 */
} SpSummonEffect;
_Static_assert(offsetof(SpSummonEffect, pictures) == 0x7c, "SpSummonEffect.pictures");
_Static_assert(offsetof(SpSummonEffect, canvas) == 0x108, "SpSummonEffect.canvas");
_Static_assert(sizeof(SpSummonEffect) == 0x188, "SpSummonEffect");

typedef struct ActivateEffect { /* vtable ActivateEffect_Vtable, duel/effect/activate.txt */
    ScreenEffect effect;        /* 0x00 */
    int32_t x;                  /* 0x14 */
    int32_t y;                  /* 0x18 */
    uint8_t is_monster;         /* 0x1c */
    Layout pictures;            /* 0x20 */
    Surface canvas;             /* 0xac */
} ActivateEffect;
_Static_assert(offsetof(ActivateEffect, canvas) == 0xac, "ActivateEffect.canvas");
_Static_assert(sizeof(ActivateEffect) == 0x12c, "ActivateEffect");

typedef struct ShowCardEffect { /* vtable ShowCardEffect_Vtable */
    ActivateEffect activate;    /* 0x00 */
    uint32_t card;              /* 0x12c */
    CardArt art;                /* 0x130 */
} ShowCardEffect;
_Static_assert(offsetof(ShowCardEffect, card) == 0x12c, "ShowCardEffect.card");

typedef struct FusionEffect {   /* vtable FusionEffect_Vtable */
    ScreenEffect effect;        /* 0x00 */
    int32_t frame;              /* 0x14 */
    int32_t title_angle;        /* 0x18 */
    int32_t orbit_angle;        /* 0x1c */
    int32_t material_count;     /* 0x20  2 or 3 */
    uint32_t result_card;       /* 0x24 */
    uint32_t materials[3];      /* 0x28 */
    uint8_t unknown_34[4];      /* 0x34 */
    Layout pictures;            /* 0x38 */
} FusionEffect;
_Static_assert(offsetof(FusionEffect, materials) == 0x28, "FusionEffect.materials");
_Static_assert(offsetof(FusionEffect, pictures) == 0x38, "FusionEffect.pictures");

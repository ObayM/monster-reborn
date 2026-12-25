/* The sword that shows who attacks whom, the hit and the life points lost (vtable AttackDisplay_Vtable) */
#pragma once
#include "image_list.h"

enum {
    ATTACK_HIDDEN = 0,
    ATTACK_PICK_ATTACKER = 1,
    ATTACK_HAS_ATTACKER = 2,
    ATTACK_PICK_TARGET = 3,
    ATTACK_FLYING = 4,
    ATTACK_ARRIVED = 5,
    ATTACK_PAUSE = 6,
    ATTACK_RESULT = 7,
};

typedef struct AttackDisplay {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t layer;             /* 0x0c  0x108 */
    int32_t state;              /* 0x10  ATTACK_ */
    int32_t timer;              /* 0x14 */
    int32_t player;             /* 0x18  who attacks */
    int32_t place;              /* 0x1c  -1: none */
    int32_t target_player;      /* 0x20 */
    int32_t target_place;       /* 0x24  -1: the player */
    int32_t damage[2];          /* 0x28 */
    uint32_t flags[2];          /* 0x30 */
    Layout pictures;            /* 0x38  duel/effect/attack.txt */
    uint32_t number_vtbl;       /* 0xc4  writes numbers with NumberFont_Pictures */
    uint32_t number_digits;     /* 0xc8 */
    int32_t number_width;       /* 0xcc */
} AttackDisplay;
_Static_assert(sizeof(AttackDisplay) == 0xd0, "AttackDisplay");
_Static_assert(offsetof(AttackDisplay, pictures) == 0x38, "AttackDisplay.pictures");

enum {
    ATTACKDISPLAY_DELETE = 0x00,
    ATTACKDISPLAY_IS_BUSY = 0x04,
    ATTACKDISPLAY_UPDATE = 0x08,
    ATTACKDISPLAY_DRAW = 0x0c,
};

/* What a command waits for: effects on the duel field's list, sound cues and the running card animation */
#pragma once
#include "std.h"

/* slots every effect on the list has */
enum {
    EFFECT_DELETE = 0x00,
    EFFECT_IS_BUSY = 0x04,
    EFFECT_UPDATE = 0x08,
    EFFECT_DRAW = 0x0c,
};

/* an effect that only plays sounds, one after the other (vtable SoundCue_Vtable) */
typedef struct SoundCue {
    uint32_t vtbl;              /* 0x00 */
    uint8_t busy;               /* 0x04 */
    uint32_t effect_kind;       /* 0x08 */
    uint32_t unknown_0c;        /* 0x0c */
    uint32_t sound;             /* 0x10 */
    uint32_t next_sound;        /* 0x14 */
} SoundCue;
_Static_assert(sizeof(SoundCue) == 0x18, "SoundCue");

/* CardAnim_State bits 1 to 7 */
enum card_anim {
    CARD_ANIM_SLOT_1 = 1,
    CARD_ANIM_SLOT_2 = 2,
    CARD_ANIM_MOVE = 3,
    CARD_ANIM_MOVE_TO_PLACE = 4,
    CARD_ANIM_SUMMON = 5,
    CARD_ANIM_SWAP = 6,
};

#include "../types/anim.h"
#include "../types/bust_up.h"

/* reacts to a summon on the side of the player not on the screen: a spoken line for a strong
 * monster, otherwise only a sound cue */
GAME_FN(0x403800, CDECLCALL, void, BustUp_OnSummon, (uint32_t player, uint32_t kind)) {
    if (player == (~Duel_Seats & 1)) {
        uint32_t card = CALL(Card_FromKind, kind);
        if ((uint16_t)CALL(Card_Attack, card) < 2000) return;
        card = CALL(Card_FromKind, kind);
        if ((uint16_t)CALL(Card_Level, card) <= 4) return;

        BustUpReaction *reaction = (BustUpReaction *)CALL(Mem_Alloc, 0xbc);
        if (reaction) {
            uint32_t res = CALL(BustUpReaction_Construct, (uint8_t *)reaction, STR(0x5eb590, "bust_up/reaction04.txt"), 0x10000058, 1);
            CALL(DuelField_AddOverlay, res);
        } else {
            CALL(DuelField_AddOverlay, 0);
        }
        return;
    }

    uint32_t card = CALL(Card_FromKind, kind);
    if ((uint16_t)CALL(Card_Attack, card) < 2400) return;

    SoundCue *cue = (SoundCue *)CALL(Mem_Alloc, 0x18);
    if (cue) {
        CALL(ScreenObject_Construct, (uint8_t *)cue, 1);
        cue->sound = 0x10000036;
        cue->next_sound = 0;
        cue->vtbl = ADDR(SoundCue_Vtable);
        CALL(Sound_Play, 0x10000036, 0);
        CALL(DuelField_AddOverlay, (uint32_t)cue);
    } else {
        CALL(DuelField_AddOverlay, 0);
    }
}

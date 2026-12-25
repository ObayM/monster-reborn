#include "../types/duel.h"

/* Banishes one card from the graveyard or a target and advances Ask_RunStep; returns 0x7f on success. */
GAME_FN(0x588830, CDECLCALL, uint16_t, Run_BanishFromGrave, (Effect *effect)) {
    uint32_t gate = CALL(Player_HasMark, effect->player, KIND_SPIRIT_ELIMINATION);
    if (effect->negated) {
        return 0;
    }

    if (CALL(Player_CanBanishGrave, effect->player) == 0) {
        return 0;
    }

    uint16_t *ask_step = &GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint16_t cursor;
    switch (Ask_RunStep) {
    case 0x7f:
        cursor = *ask_step;
        break;
    case 0x80:
        cursor = *ask_step & 0xff;
        *ask_step = cursor;
        break;
    default:
        return 0;
    }

    if ((cursor & 0xff00) >= ((uint32_t)effect->target_count << 8)) {
        return 0;
    }

    if (gate != 0) {
        uint32_t target = (uint32_t)(uintptr_t)effect;
        if (CALL(Effect_TargetIsThere, effect, (uint32_t)(cursor >> 8), &target) != 0) {
            CALL(Place_BanishBy, effect, target & 0xff, (target >> 8) & 0xff, 0);
        }
    } else {
        uint32_t index = (uint32_t)effect->target_count - (uint32_t)(cursor >> 8) - 1u;
        uint32_t found = CALL(Card_FindLocation, effect->targets[index]);
        if (((found >> 8) & 0xff) == PLACE_GRAVE) {
            Card *card = (Card *)(uintptr_t)CALL(Card_At, found & 0xff, PLACE_GRAVE, found >> 16);
            uint32_t owner = card->owner;
            CALL(Grave_Banish, owner, card, effect->player != owner);
        }
    }

    uint16_t g = *ask_step;
    *ask_step = (uint16_t)(((g & 0xff00) + 0x100) ^ (g & 0xff));
    return 0x7f;
}

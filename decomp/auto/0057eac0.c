#include "../types/duel.h"

/* nothing forbids it, its price can be paid and its own condition holds */
GAME_FN(0x57eac0, CDECLCALL, uint32_t, Effect_CanUse, (Effect *effect, Effect *cause)) {
    uint32_t user = effect->by_other ^ effect->player;
    int from_hand = effect->place == PLACE_HAND;
    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;

    if (kind != KIND_RED_EYES_B_DRAGON && kind != KIND_ZOA &&
        CALL(Card_IsProhibited, effect->id, effect->serial) != 0) {
        if (user == SEATS.viewer)
            CALL(Hint_Set, 0x10);
        return 0;
    }

    if (((CALL(Card_Type, effect->id) & 0xffff) == TYPE_TRAP && CALL(Field_CountActiveBoth, KIND_JINZO) != 0) ||
        (CALL(Card_HasFlipEffect, effect->id, -1) != 0 && CALL(Field_CountActiveBoth, KIND_HARPIE_LADY_2) != 0)) {
        if (user == SEATS.viewer)
            CALL(Hint_Set, 0x14);
        return 0;
    }

    if (cause) {
        int32_t speed = (int32_t)CALL(Card_SpellSpeed, effect->id);
        int32_t cause_speed = (int32_t)CALL(Card_SpellSpeed, cause->id);
        if (speed < cause_speed)
            return 0;
    }

    int32_t cost = (int32_t)CALL(Card_LifeCost, user, effect->id);
    if (from_hand)
        cost += (int32_t)CALL(Field_CountActiveBoth, KIND_CHAIN_ENERGY) * 500;

    if ((int32_t)PLAYER_OF(user)->life <= cost) {
        if (user == SEATS.viewer)
            CALL(Hint_Set, 0x17);
        return 0;
    }

    return CALL(Effect_CanActivate, effect, cause, from_hand);
}

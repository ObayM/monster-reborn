#include "../types/duel.h"

/* whether a face-up card's effect could be used now: it is allowed to, and the time is right
 * for what happened or for one of the triggers on hold */
GAME_FN(0x57e490, CDECLCALL, uint32_t, Effect_CanUseFaceUp, (uint16_t *p, uint32_t arg2)) {
    Effect *effect = (Effect *)p;

    if (((Duel_Seats ^ FIELD(uint8_t, effect, 2)) & 1) == 0)
        CALL(Hint_Set, 4);
    uint32_t id = effect->id;
    if (id == 0)
        return 0;

    effect->from = (effect->from & 0xdfff) | 0x1000;    /* its lasting effect */
    uint32_t player = effect->from & 1;
    uint32_t place = (effect->from >> 1) & 0x1f;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + place * sizeof(Place) + player * sizeof(Player)) & 2) == 0)    /* face up */
        return 0;
    uint32_t allowed = CALL(Card_HasFieldEffect, id);
    if (allowed == 0)
        return 0;
    if (FIELD(uint8_t, effect, 3) & 0x40) {
        allowed = CALL(Card_IsInSet, id);
        if (allowed == 0)
            return 0;
    }
    allowed = CALL(Card_IsMonster, (allowed & 0xffff0000u) | effect->id);    /* now: whether it is a monster */
    if (allowed != 0) {
        if ((FIELD(uint8_t, effect, 2) & 0x3e) >= 10)
            return 0;
    } else {
        if ((FIELD(uint8_t, effect, 2) & 0x3e) < 10)
            return 0;
        if (CALL(Player_HasMark, 0, KIND_COLD_WAVE) != 0) {
            uint16_t from = effect->from;
            uint16_t user = ((from >> 14) & 1) ^ (from & 1);
            if (user == (uint16_t)(Duel_Seats & 1))
                CALL(Hint_Set, 0x14);
        }
    }

    if ((Trigger_State & 0x7f00) == 0) {
        if (CALL(Effect_IsRightTime, effect, arg2) == 0)
            return 0;
        return CALL(Effect_CanUse, effect, arg2) != 0;
    }
    uint32_t i = 0;
    do {
        uint8_t kind = GAME_VAR(uint8_t, ADDR(Trigger_Kinds) + i) & 0x3f;
        uint32_t about = GAME_VAR(uint32_t, ADDR(Trigger_Places) + i * 4);
        effect->index = kind;
        FIELD(uint16_t, effect, 0x10) = about;
        FIELD(uint16_t, effect, 0x12) = GAME_VAR(uint32_t, ADDR(Trigger_Places) + i * 4) >> 16;
        if (CALL(Effect_IsRightTime, effect, arg2) != 0 && CALL(Effect_CanUse, effect, arg2) != 0)
            return 1;
        i++;
    } while ((int32_t)i < (int32_t)((Trigger_State >> 8) & 0x7f));
    return 0;
}

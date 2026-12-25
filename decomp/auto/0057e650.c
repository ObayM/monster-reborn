#include "../types/duel.h"

/* from the hand or a face-down place */
GAME_FN(0x57e650, CDECLCALL, uint32_t, Effect_CanUseSet, (Effect *effect, Effect *cause)) {
    uint32_t trigger;
    int32_t i;
    if (effect->id == 0) return 0;
    if ((((uint8_t)effect->from ^ Duel_Seats) & 1) == 0) {
        CALL(Hint_Set, 4);
    }
    effect->from = effect->from & 0xcfff;
    if (effect->from & 0x4000) return 0;
    if ((effect->from & 0x3e) == 0x16) {
        if (CALL(Card_IsMonster, (uint32_t)effect->id) != 0) {
            if (CALL(Card_HasHandEffect, (uint32_t)effect->id) == 0) return 0;
        } else {
            if (CALL(Field_HasRoomForSpell, (uint32_t)(effect->from & 1), (uint32_t)effect->id) == 0) return 0;
            if ((((uint8_t)effect->from ^ Duel_Phase) & 1) != 0) return 0;
            if ((uint16_t)CALL(Card_Type, (uint32_t)effect->id) != TYPE_SPELL) return 0;
            if (CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) != 0) return 0;
        }
    } else {
        uint32_t from, index, player, flags;
        if (CALL(Card_IsMonster, (uint32_t)effect->id) != 0) return 0;
        from = effect->from;
        if ((from & 0x3e) < 10) return 0;
        index = (from >> 1) & 0x1f;
        player = from & 1;
        flags = GAME_VAR(uint16_t, ADDR(Place_Flags) + index * 0x90 + player * 0xd44);
        if (flags & 2) return 0;
        if (!(flags & 0x400)) return 0;
    }
    if (CALL(Card_IsMonster, (uint32_t)effect->id) == 0) {
        if (CALL(Player_HasMark, 0, KIND_COLD_WAVE) != 0) {
            uint32_t from = effect->from;
            uint16_t owner = (uint16_t)(((from >> 14) & 1) ^ (from & 1));
            uint16_t viewer = (uint16_t)(Duel_Seats & 1);
            if (owner == viewer) CALL(Hint_Set, 0x14);
        }
    }
    if ((Trigger_State & 0x7f00) == 0) {
        if (CALL(Effect_IsRightTime, (uint32_t)effect, (uint32_t)cause) == 0) return 0;
        if (CALL(Effect_CanUse, (uint32_t)effect, (uint32_t)cause) == 0) return 0;
        return 1;
    }
    /* the card answers a trigger that is waiting: try each of them */
    i = 0;
    trigger = ADDR(Trigger_Places);
    for (;;) {
        uint32_t kind = GAME_VAR(uint8_t, ADDR(Trigger_Kinds) + i) & 0x3f;
        uint16_t *value = (uint16_t *)&effect->value;
        effect->from = (uint16_t)((kind << 6) | (effect->from & 0xf03f));
        value[0] = GAME_VAR(uint16_t, trigger);
        value[1] = (uint16_t)(GAME_VAR(uint32_t, trigger) >> 16);
        if (CALL(Effect_IsRightTime, (uint32_t)effect, (uint32_t)cause) != 0) {
            if (CALL(Effect_CanUse, (uint32_t)effect, (uint32_t)cause) != 0) return 1;
        }
        i++;
        trigger += 4;
        if (!(i < (int32_t)((Trigger_State >> 8) & 0x7f))) break;
    }
    return 0;
}

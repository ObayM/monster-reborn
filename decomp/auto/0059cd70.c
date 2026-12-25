#include "../types/duel.h"

/* Call of the Dark sends the monsters marked by Monster Reborn to the graveyard */
GAME_FN(0x59cd70, CDECLCALL, uint32_t, Field_RunCallOfTheDark, (void)) {
    if (CALL(Field_CountActiveBoth, KIND_CALL_OF_THE_DARK) == 0)
        return 0;

    uint32_t mask = 0;
    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t place_number = 0; place_number < 5; place_number++) {
            if (CALL(Place_HasMark, player, place_number, KIND_MONSTER_REBORN) != 0)
                mask |= 1u << (player * 16 + place_number);
        }
    }
    if (mask == 0)
        return 0;

    uint32_t arg = (uint32_t)(uint16_t)((uint32_t)GAME_VAR(uint16_t, ADDR(Duel_Phase)) << 15 | 0x1e);
    CALL(Event_Post, arg, KIND_CALL_OF_THE_DARK, 1, 0);

    for (uint32_t k = 0; k < 2; k++) {
        uint32_t side = (GAME_VAR(uint8_t, ADDR(Duel_Phase)) & 1) ^ k;
        uint32_t other = 1 - side;
        uint32_t flag = ((int32_t)CALL(Field_CountActive, other, KIND_CALL_OF_THE_DARK) > 0) ? 1 : 0;
        uint32_t idx = side << 4;
        for (uint32_t place_number = 0; place_number < 5; place_number++) {
            if (mask & (1u << idx)) {
                uint32_t card_id = CALL(Card_FromKind, KIND_CALL_OF_THE_DARK) & 0xffff;
                CALL(Place_SendToGrave, side, place_number, flag, card_id);
            }
            idx++;
        }
    }
    return 1;
}

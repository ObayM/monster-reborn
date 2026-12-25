#include "../types/duel.h"

/* Weather Report: destroys the other player's face-up Swords of Revealing Light, and if one was
 * there, puts a mark on it saying how many phases it still has to wait */
GAME_FN(0x585f50, CDECLCALL, uint32_t, Run_WeatherReport, (Effect *effect)) {
    uint32_t mask = 0;
    for (uint32_t place = PLACE_SPELL; place <= 9; place++) {
        uint32_t side = FIELD(uint8_t, effect, 2) & 1;
        Place *target = PLACE_OF(1 - side, place);
        uint8_t flags = *(uint8_t *)&target->flags;

        if (!(flags & 0x02))
            continue;
        uint32_t card = *(uint16_t *)&target->card & 0xfff;
        if ((CALL(Card_Kind, card) & 0xffff) != KIND_SWORDS_OF_REVEALING_LIGHT)
            continue;
        uint32_t shift = place + 0x10 - ((FIELD(uint8_t, effect, 2) & 1) << 4);
        mask |= 1 << (shift & 31);
    }

    uint32_t result = CALL(Field_DestroyBy, effect, mask);

    if (mask != 0) {
        uint16_t from = effect->from;
        uint8_t phase = Duel_Phase;
        uint32_t turns = (phase & 1) ^ (from & 1);

        if ((((uint8_t)from ^ phase) & 1) == 0 && (phase & 0x0e) == 0x08)
            turns = 2;
        turns &= 0x0f;

        result = CALL(Player_AddMark, from & 1, effect->id, (turns << 4) | LINK_MARK);
    }

    return result & 0xffff0000u;
}

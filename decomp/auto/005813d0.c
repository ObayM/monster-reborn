#include "../types/duel.h"

/* five cards besides itself to discard, and any card on the table to destroy */
GAME_FN(0x5813d0, CDECLCALL, uint32_t, CanUse_FinalDestiny, (Effect *effect, uint32_t cause, int32_t has_target)) {
    uint32_t target = (has_target == 0) ? 0 : effect->id;
    uint32_t side = FIELD(uint8_t, effect, 2) & 1;      /* the low byte of effect->from, whose lowest bit is the player */

    if (CALL(Hand_HasEnough, side, 5, target, 0, 0) == 0)
        return 0;

    for (int player = 0; player < 2; player++) {
        uint32_t *card = &Place_Card + (player & 1) * 0x351;    /* 0x351 dwords = 0xd44 bytes, one player's table */
        for (int place = 0; place <= 4; place++) {
            if ((*card & 0xfff) != 0 && CALL(Monster_IgnoresSpells, player, place) == 0)
                return 1;
            card += 0x24;                               /* 0x24 dwords = 0x90 bytes, one place */
        }
        for (int place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            if ((*card & 0xfff) != 0)
                return 1;
            card += 0x24;
        }
    }
    return 0;
}

#include "../types/duel.h"

/* does any card the player could use fit what just happened? */
GAME_FN(0x597a00, CDECLCALL, uint32_t, Chain_ShouldAsk, (uint32_t player)) {
    uint8_t effect_buf[0x14];

    for (int32_t side = 0; side < 2; side++) {
        uint8_t *place_ptr = (uint8_t *)(ADDR(Place_Card) + (uint32_t)(side & 1) * 0xd44);
        for (int32_t i = 0; i < 10; i++) {
            uint32_t id = *(uint16_t *)place_ptr & 0xfff;
            if ((uint16_t)id != 0) {
                if (CALL(Effect_CanUseAt, effect_buf, player, side, i) != 0) {
                    uint32_t index = (FIELD(uint32_t, effect_buf, 2) >> 6) & 0x3f;
                    if (CALL(Chain_FitsMoment, player, id, index) != 0)
                        return 1;
                }
            }
            place_ptr += 0x90;
        }
    }

    if ((Duel_Phase & 1) == player) {
        Player *who = PLAYER_OF(player);
        if (who->hand_count != 0) {
            int32_t k = 0;
            uint8_t *hand_ptr = (uint8_t *)who->hand;
            do {
                uint32_t id = *(uint16_t *)hand_ptr & 0xfff;
                if ((uint16_t)id != 0) {
                    if (CALL(Effect_CanUseInHand, effect_buf, player, k) != 0) {
                        uint32_t index = (FIELD(uint32_t, effect_buf, 2) >> 6) & 0x3f;
                        if (CALL(Chain_FitsMoment, player, id, index) != 0)
                            return 1;
                    }
                }
                k++;
                hand_ptr += 4;
            } while (k < (int32_t)who->hand_count);
        }
    }
    return 0;
}

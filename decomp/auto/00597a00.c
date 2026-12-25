#include "../decomp.h"

GAME_FN(0x597a00, CDECLCALL, uint32_t, Chain_ShouldAsk, (uint32_t player)) {
    uint8_t buf[0x14];
    int32_t side, i;
    uint32_t idx;

    for (side = 0; side < 2; side++) {
        uint8_t *p = (uint8_t *)(ADDR(Place_Card) + (uint32_t)(side & 1) * 0xd44);
        for (i = 0; i < 10; i++) {
            uint32_t v = *(uint16_t *)p & 0xfff;
            if ((uint16_t)v != 0) {
                if (CALL(Effect_CanUseAt, buf, player, side, i) != 0) {
                    uint32_t w = (FIELD(uint32_t, buf, 2) >> 6) & 0x3f;
                    if (CALL(Chain_FitsMoment, player, v, w) != 0)
                        return 1;
                }
            }
            p += 0x90;
        }
    }

    if ((Duel_Phase & 1) == player) {
        uint32_t base = (player & 1) * 0xd44;
        int32_t k = 0;
        if ((uint16_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + base) != 0) {
            uint8_t *p = (uint8_t *)(ADDR(Player_Hand) + base);
            do {
                uint32_t v = *(uint16_t *)p & 0xfff;
                if ((uint16_t)v != 0) {
                    if (CALL(Effect_CanUseInHand, buf, player, k) != 0) {
                        uint32_t w = (FIELD(uint32_t, buf, 2) >> 6) & 0x3f;
                        if (CALL(Chain_FitsMoment, player, v, w) != 0)
                            return 1;
                    }
                }
                k++;
                p += 4;
            } while (k < (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + base));
        }
    }
    return 0;
}

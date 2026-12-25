#include "../decomp.h"

/* picks up to N card-type bits for a player, filling leftover bits from random slots */
GAME_FN(0x5a99c0, CDECLCALL, uint32_t, sub_5a99c0, (uint32_t player, uint32_t param_2)) {
    uint32_t mode_bit = (((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3) >> (player & 31) & 1;
    if (mode_bit == 0) {
        uint16_t cfg = GAME_VAR(uint16_t, 0xA57810);
        if ((cfg & 0xfe00) != 0) {
            GAME_VAR(uint16_t, 0xA57822) = GAME_VAR(uint16_t, 0xA558B4);
            return 1;
        }
        CALL(sub_5bf800, 0xf2);
        CALL(SetGlobalPair_5bf9a0, 5, param_2);
        cfg = GAME_VAR(uint16_t, 0xA57810);
        GAME_VAR(uint16_t, 0xA57810) = (uint16_t)(((cfg & 0xfe00) + 0x200) ^ (cfg & 0x1ff));
        return 0;
    }

    uint32_t want = (param_2 >> 8) & 0xff;
    uint32_t need = param_2 & 0xff;
    int32_t slot = -1;
    GAME_VAR(uint16_t, 0xA558B4) = 0;
    uint32_t alt = 1 - player;
    int32_t iters = 2;
    do {
        slot = (int32_t)CALL(Slot_PickBest, player, alt, slot, 1, 0);
        if (slot >= 0) {
            uint32_t bank = (uint32_t)((-1 - player) & 1);
            uint16_t raw = FIELD(uint16_t, (void *)Place_Card, (uint32_t)slot * 0x90 + bank * 0xd44);
            uint32_t u = CALL(Card_Attribute, (uint32_t)(raw & 0xfff)) & 0xffff;
            if (u > 0 && u < 7) {
                uint32_t bit = 1u << ((u - 1) & 31);
                if ((want & bit) != 0 && need != 0) {
                    GAME_VAR(uint16_t, 0xA558B4) |= (uint16_t)bit;
                    want ^= bit;
                    need--;
                }
            }
        }
    } while (--iters != 0);

    if ((int32_t)need > 0) {
        int32_t cnt = (int32_t)need;
        do {
            int32_t r = (int32_t)CALL(Rand_Range, 6);
            int32_t j = 0;
            for (;;) {
                uint32_t bit = 1u << (((j + r) % 6) & 31);
                if ((want & bit) != 0) {
                    GAME_VAR(uint16_t, 0xA558B4) |= (uint16_t)bit;
                    want ^= bit;
                    break;
                }
                j++;
                if (j >= 6) break;
            }
            cnt--;
        } while (cnt != 0);
    }

    GAME_VAR(uint16_t, 0xA57822) = GAME_VAR(uint16_t, 0xA558B4);
    return 1;
}

#include "../decomp.h"

/* Whether the Eye of Timaeus is worth it: is one of the other player's battle-ready monsters weak enough (1000 to 2000)? */
GAME_FN(0x5b5c60, CDECLCALL, uint32_t, Cpu_WantsEyeOfTimaeus, (uint8_t *plan)) {
    uint8_t *card_table = &GAME_VAR(uint8_t, ADDR(Place_Card));
    uint32_t stats[3] = { 0, 0, 0 };

    uint32_t player = plan[2] & 1;
    if (CALL(Player_CanBattle, player) == 0) {
        return 0;
    }

    uint16_t spot = *(uint16_t *)(plan + 2);
    if (CALL(Monster_CanAttack, spot & 1, (spot >> 1) & 0x1f, 1u) == 0) {
        return 0;
    }

    player = plan[2] & 1;
    uint32_t base = (1 - player) * 0xd44;
    uint32_t offset = 0;
    for (uint32_t place = 0; place < 5; place++) {
        if (*(uint32_t *)(card_table + base + offset) & 0xfff) {
            CALL(Monster_CalcStats, 1 - player, place, stats);
            player = plan[2] & 1;
            base = (1 - player) * 0xd44;
            if (card_table[base + offset + 6] & 1) {
                if ((int32_t)stats[2] >= 1000 && (int32_t)stats[2] < 2000) {
                    return 1;
                }
            } else {
                if ((int32_t)stats[1] >= 1000 && (int32_t)stats[1] < 2000) {
                    return 1;
                }
            }
        }
        offset += 0x90;
    }
    return 0;
}

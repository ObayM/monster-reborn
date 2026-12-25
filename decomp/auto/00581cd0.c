#include "../decomp.h"

/* checks a unit/state record against two game-state tables and returns 1 if it passes the filter */
GAME_FN(0x581cd0, CDECLCALL, uint32_t, sub_581cd0, (uint8_t *param)) {
    uint16_t v = *(uint16_t *)(param + 2);

    if ((v & 0x3000) != 0x1000) {
        return 1;
    }

    uint8_t al = GAME_VAR(uint8_t, Duel_Phase);
    if ((al & 0xe) != 2) {
        return 0;
    }
    if (((v ^ al) & 1) == 0) {
        return 0;
    }

    uint32_t c = v & 1;
    if (*(uint16_t *)((uint8_t *)Player_LifePoints + c * 0xd44) <= 0x1f4u) {
        return 0;
    }

    uint32_t d = (0xffffffffu - c) & 1;
    if (*(uint8_t *)((uint8_t *)Player_HandCount + d * 0xd44) == 0) {
        return 0;
    }

    return 1;
}

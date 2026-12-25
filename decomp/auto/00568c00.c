#include "../decomp.h"

/* shifts a parameter-selected 32-bit stack up by one and stores a new value at the bottom */
GAME_FN(0x568c00, CDECLCALL, uint32_t, Stack_Push, (uint32_t param_1, uint32_t param_2)) {
    uint32_t sel = param_1 & 1;
    uint16_t *countp = &GAME_VAR(uint16_t, Player_HandCount) + sel * 0x6a2;
    uint32_t *base = &GAME_VAR(uint32_t, Player_Deck) + sel * 0x351;
    uint32_t count = (uint32_t)*countp >> 8;

    if (count != 0) {
        uint32_t i = count;
        do {
            CALL(CopyWord_5675c0, (uint32_t)(base + i), (uint32_t)(base + i - 1));
            i--;
        } while (i != 0);
    }

    uint32_t w = *countp;
    uint32_t val = ((w & 0xff00) + 0x100) ^ (w & 0xff);
    *countp = (uint16_t)val;

    return CALL(CopyWord_5675c0, (uint32_t)base, param_2);
}

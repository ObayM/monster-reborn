#include "../decomp.h"

GAME_FN(0x5b4c90, CDECLCALL, uint32_t, Cpu_WantsToonWorld, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t a;
    int32_t i;
    uint32_t count;
    uint32_t idx;

    if (CALL(Cpu_HasNoCopyOut, param_1, param_2) == 0) {
        return 0;
    }

    a = FIELD(uint8_t, param_1, 2) & 1u;
    i = 0;
    count = FIELD(uint8_t, (uint8_t *)ADDR(Player_HandCount), a * 0xd44u);
    if (count == 0) {
        return 0;
    }

    do {
        idx = FIELD(uint16_t, (uint8_t *)ADDR(Player_Hand),
                    ((uint32_t)i + a * 0x351u) * 4u) & 0xfffu;
        if (CALL(Card_IsToon, idx) != 0) {
            return 1;
        }
        a = FIELD(uint8_t, param_1, 2) & 1u;
        i = i + 1;
        count = FIELD(uint8_t, (uint8_t *)ADDR(Player_HandCount), a * 0xd44u);
    } while (i < (int32_t)count);

    return 0;
}

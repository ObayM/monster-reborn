#include "../decomp.h"

/* Returns the upper 16 bits of a value, optionally resolving it first through Player_GainLife */
GAME_FN(0x58d930, CDECLCALL, uint16_t, sub_58d930, (uint8_t *param_1)) {
    uint32_t value = *(uint32_t *)(param_1 + 0x10);

    if ((param_1[4] & 4) == 0) {
        uint32_t flag = param_1[2] & 1;
        value = CALL(Player_GainLife, flag, value & 0xffff);
    }

    return value & 0xffff0000u;
}

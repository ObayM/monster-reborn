#include "../decomp.h"

/* Checks a table entry and compares a packed state identifier against the selected entry. */
GAME_FN(0x57b600, CDECLCALL, uint32_t, sub_57b600, (uint32_t param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xff;
    uint32_t high = (param_2 >> 8) & 0xff;

    if ((int32_t)high < 5 || (int32_t)high > 10) {
        return 0;
    }

    uint32_t bit = low & 1;
    uint32_t off = high * 0x90u + bit * 0xd44u;

    if ((FIELD(uint32_t, &GAME_VAR(uint8_t, Place_Card), off) & 0xfffu) == 0) {
        return 0;
    }

    uint32_t state = FIELD(uint16_t, (uint8_t *)param_1, 2);
    if (low == (state & 1) && high == ((state >> 1) & 0x1f)) {
        return 0;
    }

    uint32_t value = FIELD(uint8_t, &GAME_VAR(uint8_t, Place_Flags), off);
    return ((~value) >> 1) & 1u;
}

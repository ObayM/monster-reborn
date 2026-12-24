#include "../decomp.h"

/* checks whether a byte value and high-byte index satisfy table and state conditions */
GAME_FN(0x57b910, CDECLCALL, uint32_t, sub_57b910, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xff;
    uint32_t high = (param_2 >> 8) & 0xff;

    if (high >= 5)
        return 0;

    uint32_t offset = high * 0x90 + (low & 1) * 0xd44;
    uint8_t *base = (uint8_t *)&GAME_VAR(uint8_t, 0xa55d74);

    if ((*(uint32_t *)(base + offset) & 0xfff) == 0)
        return 0;

    if (low == (param_1[2] & 1))
        return 0;

    if ((*(uint8_t *)(base + offset + 6) & 2) == 0)
        return 0;

    return (uint16_t)CALL_CDECL(0x56f6d0, low, high) == 7;
}

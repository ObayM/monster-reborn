#include "../decomp.h"

/* Tests a table entry for the given type and returns the inverted second bit of its flag byte. */
GAME_FN(0x57b5a0, CDECLCALL, uint32_t, sub_57b5a0, (uint32_t param_1, uint32_t param_2))
{
    uint32_t hi = (param_2 >> 8) & 0xff;
    uint32_t offset;
    uint8_t raw;

    (void)param_1;

    if ((int32_t)hi >= 5) {
        return 0;
    }

    offset = hi * 0x90 + (param_2 & 1) * 0xd44;

    if ((*(uint32_t *)((uint8_t *)&GAME_VAR(uint8_t, Place_Card) + offset) & 0xfff) == 0) {
        return 0;
    }

    raw = *(uint8_t *)((uint8_t *)&GAME_VAR(uint8_t, Place_Card) + offset + 6);
    return (((uint32_t)(uint8_t)(~raw)) >> 1) & 1;
}

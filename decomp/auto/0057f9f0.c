#include "../decomp.h"

/* Checks a 16-bit field against global mode/mask bits and returns a state bit from a lookup table */
GAME_FN(0x57f9f0, CDECLCALL, uint32_t, CheckStateBit_57f9f0,
        (void *param_1, uint32_t param_2, uint32_t param_3))
{
    uint8_t global_byte;
    uint16_t value;
    uint16_t entry;
    uint32_t offset;

    (void)param_2;

    if (param_3 != 0)
        return 0;

    global_byte = GAME_VAR(uint8_t, Duel_Phase);
    value = *(uint16_t *)((uint8_t *)param_1 + 2);

    if ((((uint8_t)value ^ global_byte) & 0x01) != 0)
        return 0;
    if ((global_byte & 0x0e) != 0x02)
        return 0;

    offset = ((uint32_t)value & 0x01u) * 0x0d44u
           + (((uint32_t)value >> 1) & 0x1fu) * 0x0090u;

    entry = *(uint16_t *)((uint8_t *)&GAME_VAR(uint8_t, Place_Flags) + offset);
    if ((entry & 0x02) == 0)
        return 0;

    return ((uint32_t)entry >> 9) & 0x01u;
}

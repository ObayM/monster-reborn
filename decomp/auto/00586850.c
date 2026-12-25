#include "../decomp.h"

/* Checks a flag and a global, then configures a parameter with a shifted value */
GAME_FN(0x586850, CDECLCALL, uint16_t, sub_586850, (uint8_t *param)) {
    uint32_t shift;
    uint32_t value;

    if ((param[4] & 4) != 0)
        return 0;

    if (GAME_VAR(uint8_t, Ask_RunStep) != 0x80)
        return 0;

    shift = (0x10u - ((uint32_t)(param[2] & 1) << 4)) & 31u;
    value = 0x7e0u << shift;

    CALL(Field_DestroyBy, param, value);
    return 0x7f;
}

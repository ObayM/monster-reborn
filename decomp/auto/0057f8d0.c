#include "../decomp.h"

/* returns true when the mode's counter is above 0x1388, its flag is set, and both mode checks succeed */
GAME_FN(0x57f8d0, CDECLCALL, int32_t, sub_57f8d0, (uint8_t *param)) {
    uint32_t mode = param[2] & 1;
    uint32_t offset = mode * 0xd44;

    if (GAME_VAR(uint16_t, 0xa55d64 + offset) <= 0x1388u)
        return 0;
    if (GAME_VAR(uint8_t, 0xa55d6b + offset) == 0)
        return 0;
    if (CALL(sub_570b40, mode) == 0)
        return 0;

    mode = param[2] & 1;
    return CALL(CountActiveSlots_56a000, mode) != 0;
}

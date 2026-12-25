#include "../decomp.h"

GAME_FN(0x57f640, CDECLCALL, int32_t, sub_57f640, (uint32_t param)) {
    uint32_t flag = *(uint8_t *)(param + 2) & 1;

    if (CALL(sub_570b40, flag) == 0)
        return 0;

    flag = *(uint8_t *)(param + 2) & 1;
    if (CALL(CountActiveSlots_56a000, flag) == 0)
        return 0;

    uint32_t a = CALL(sub_569b00, 0x4e1);
    uint32_t b = CALL(sub_569b00, 0x3d);
    return (a + b) != 0;
}

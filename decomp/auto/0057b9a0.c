#include "../decomp.h"

/* validates a selection/unit entry against runtime slot and selection tables */
GAME_FN(0x57b9a0, CDECLCALL, uint32_t, sub_57b9a0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xff;
    uint32_t mid = (param_2 >> 8) & 0xff;
    uint32_t sel = low & 1;
    uint32_t offset = mid * 0x90 + sel * 0xd44;
    uint32_t code = FIELD(uint16_t, (void *)0xa55d74, offset) & 0xfff;

    if (code == 0)
        return 0;

    if (CALL_CDECL(0x56a140, (uint32_t)(*(uint8_t *)(param_1 + 2) & 1), low, mid) == 0)
        return 0;

    if (CALL_CDECL(0x56a000, (uint32_t)(*(uint8_t *)(param_1 + 2) & 1)) == 0) {
        if ((uint32_t)(*(uint8_t *)(param_1 + 2) & 1) != low)
            return 0;
        if (CALL_CDECL(0x569e10, low, mid) == 0)
            return 0;
    }

    if ((uint32_t)(*(uint8_t *)(param_1 + 2) & 1) != low) {
        if ((FIELD(uint8_t, (void *)0xa55d7a, offset) & 2) == 0)
            return 0;
    }

    if ((uint16_t)CALL_CDECL(0x4026c0, code) == 0)
        return 0;

    {
        uint32_t value = CALL_CDECL(0x4026c0, code) & 0xffff;
        uint32_t result = CALL_CDECL(0x599e30,
                                     (uint32_t)(*(uint8_t *)(param_1 + 2) & 1),
                                     0x526,
                                     value + 1);
        if ((int32_t)result > 0)
            return 1;
    }

    return 0;
}

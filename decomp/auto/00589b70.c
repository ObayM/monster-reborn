#include "../decomp.h"

GAME_FN(0x589b70, CDECLCALL, uint16_t, Run_DarknessApproaches, (uint32_t param_1)) {
    uint32_t obj = param_1;
    uint32_t slot;
    uint32_t v, low, high, idx;

    if ((*(uint8_t *)(obj + 4) & 4) != 0)
        return 0;

    if (CALL(Field_CountActiveBoth, 0x47f) != 0)
        return 0;

    slot = obj;
    if (CALL(Effect_TargetIsThere, obj, 0, &slot) == 0)
        return 0;

    v = slot;
    low = v & 0xff;
    high = (v >> 8) & 0xff;
    idx = high * 0x90 + (low & 1) * 0xd44;

    if ((*((uint8_t *)ADDR(Place_Flags) + idx) & 2) != 0) {
        CALL(Place_TurnOverBy, obj, low, high, 0);
    }

    return 0;
}

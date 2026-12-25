#include "../decomp.h"

/* where Tailor of the Fickle may move the equip */
GAME_FN(0x595690, CDECLCALL, uint32_t, Target_NewEquipHolder, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t low = param_3 & 0xff;
    uint32_t high = (param_3 >> 8) & 0xff;

    uint32_t r1 = CALL(Effect_GetTarget, param_1, 0);
    uint32_t b0 = r1 & 0xff;

    uint32_t r2 = CALL(Effect_GetTarget, param_1, 0);
    uint32_t b1 = (r2 >> 8) & 0xff;

    uint32_t r3 = CALL(Place_AttachedTo, b0, b1);
    uint32_t ebp_val = r3 & 0xffff;

    uint32_t r4 = CALL(Place_CanBeTargeted, low, high);
    if (r4 == 0) {
        return 0;
    }

    if ((*(uint8_t *)(ADDR(Place_State) + b1 * 0x90 + (b0 & 1) * 0xd44) & 2) != 0 && ebp_val == 0xffff) {
        uint32_t r5 = CALL(Effect_GetTarget, param_2, 0);
        uint32_t mask = (high << 8) | low;
        if (r5 == mask) {
            return 0;
        }
        if (CALL(Place_EquipFits, b0, b1, low, high) != 0) {
            return 1;
        }
        return 0;
    } else {
        uint32_t mask = (high << 8) | low;
        if (ebp_val == mask) {
            return 0;
        }
        if (CALL(Place_EquipFits, b0, b1, low, high) != 0) {
            return 1;
        }
        return 0;
    }
}

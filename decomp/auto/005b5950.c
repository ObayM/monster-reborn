#include "../decomp.h"

/* compares the two per-side table entries, then runs a lookup chain and checks the result against 1500 */
GAME_FN(0x5b5950, CDECLCALL, uint32_t, sub_5b5950, (uint8_t *param_1)) {
    uint16_t *tbl = (uint16_t *)Player_LifePoints;
    uint32_t bit = param_1[2] & 1;
    uint32_t other = bit ^ 1;
    uint16_t self_val = tbl[bit * 0x6a2];
    uint16_t other_val = tbl[other * 0x6a2];

    if (self_val >= other_val) {
        return 0;
    }

    uint32_t handle = CALL(SelectCard_5b0150, param_1, bit, 0xffffffffu, 0u);
    uint32_t bit2 = param_1[2] & 1;
    uint32_t res = CALL(sub_56d660, bit2, handle, 0x290u);

    if (res != 0) {
        uint32_t bit3 = param_1[2] & 1;
        handle = CALL(SelectCard_5b0150, param_1, bit3, handle, 0u);
    }

    if ((int32_t)handle < 0) {
        return 0;
    }

    uint32_t bit4 = param_1[2] & 1;
    uint32_t value = CALL(Monster_Attack, bit4, handle);

    if ((int32_t)value >= 0x5dc) {
        return 1;
    }
    return 0;
}

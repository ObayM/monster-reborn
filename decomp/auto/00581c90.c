#include "../decomp.h"

/* dispatches to 0x5816e0 only when the mode-selected table value exceeds 0x320 */
GAME_FN(0x581c90, CDECLCALL, uint32_t, sub_581c90, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t idx = *(uint8_t *)(param_1 + 2) & 1;
    uint32_t ecx = idx * 3u;
    ecx = ecx * 9u;
    ecx = ecx << 1;
    ecx = ecx - idx;
    ecx = ecx << 4;
    ecx = ecx + idx;
    if (*(uint16_t *)(Player_LifePoints + ecx * 4u) <= 0x320u) {
        return 0;
    }
    return CALL(sub_5816e0, param_1, param_2, param_3);
}

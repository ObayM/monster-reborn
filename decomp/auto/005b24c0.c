#include "../decomp.h"

/* checks whether some stat threshold is beaten by any of 5 entries of the other table */
GAME_FN(0x5b24c0, CDECLCALL, uint32_t, sub_5b24c0, (uint32_t param_1)) {
    uint32_t best = 0;
    uint32_t i;

    for (i = 0; i < 5; i++) {
        uint32_t r = CALL(Monster_Attack, *(uint8_t *)(param_1 + 2) & 1, i);
        if ((int32_t)best <= (int32_t)r) {
            best = CALL(Monster_Attack, *(uint8_t *)(param_1 + 2) & 1, i);
        }
        r = CALL(Monster_Defense, *(uint8_t *)(param_1 + 2) & 1, i);
        if ((int32_t)best <= (int32_t)r) {
            best = CALL(Monster_Defense, *(uint8_t *)(param_1 + 2) & 1, i);
        }
    }

    for (i = 0; i < 5; i++) {
        uint32_t sel = -(uint32_t)(*(uint8_t *)(param_1 + 2) & 1);
        uint32_t idx = (sel - 1) & 1;
        uint8_t *p = (uint8_t *)(Place_Flags + idx * 0xd44 + i * 0x90);
        if (*p & 2) {
            uint32_t r = CALL(Monster_Attack, sel + 1, i);
            if ((int32_t)r > (int32_t)best) {
                return 1;
            }
        }
    }
    return 0;
}

#include "../decomp.h"

/* walks an index table calling per-node callbacks and stores the reached index in state+8 */
GAME_FN(0x5c6839, CDECLCALL, void, Exception_UnwindToState, (uint8_t *state, uint32_t unused, uint8_t *table, uint32_t target)) {
    uint32_t idx = FIELD(uint32_t, state, 8);

    while (idx != target) {
        if ((int32_t)idx <= -1 || (int32_t)idx >= FIELD(int32_t, table, 4)) {
            CALL(Crt_Inconsistency);
        }

        uint8_t *base = (uint8_t *)FIELD(uint32_t, table, 8);
        uint32_t callback = *(uint32_t *)(base + idx * 8u + 4u);
        if (callback != 0) {
            CALL_STD(0x5c6d00, callback, (uint32_t)state, 0x103);
        }

        base = (uint8_t *)FIELD(uint32_t, table, 8);
        idx = *(uint32_t *)(base + idx * 8u);
    }

    FIELD(uint32_t, state, 8) = idx;
}

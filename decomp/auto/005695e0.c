#include "../decomp.h"

/* removes the entry at index param_3 from the count/indexed word-pair arrays of a table slot */
GAME_FN(0x5695e0, CDECLCALL, void, TableSlot_Remove_5695e0, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    uint8_t *base = (uint8_t *)(uintptr_t)(0xa55d74u + (param_1 & 1) * 0xd44u + param_2 * 0x90u);
    uint16_t count = FIELD(uint16_t, base, 0xa);
    if (param_3 < (int32_t)(uint32_t)count) {
        uint16_t newcount = (uint16_t)(count - 1);
        FIELD(uint16_t, base, 0xa) = newcount;
        if (param_3 < (int32_t)(uint32_t)newcount) {
            uint32_t p = (uint32_t)(uintptr_t)base + 0xcu + (uint32_t)param_3 * 2u;
            int32_t i = param_3;
            do {
                uint16_t w = *(uint16_t *)(uintptr_t)(p + 2u);
                *(uint16_t *)(uintptr_t)p = w;
                w = *(uint16_t *)(uintptr_t)(p + 0x42u);
                *(uint16_t *)(uintptr_t)(p + 0x40u) = w;
                i = i + 1;
                uint16_t cur = FIELD(uint16_t, base, 0xa);
                p = p + 2u;
                if (i >= (int32_t)(uint32_t)cur) break;
            } while (1);
        }
    }
}

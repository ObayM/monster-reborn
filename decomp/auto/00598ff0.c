#include "../decomp.h"

/* Sums lookup values from one of two tables, skipping the first entry whose low 12 bits match the target */
GAME_FN(0x598ff0, CDECLCALL, uint32_t, Table_SumLookup_598ff0, (uint32_t selector, uint32_t match)) {
    uint32_t index = (selector & 1u) * 0xd44u;
    uint8_t *count_ptr = (uint8_t *)(0x00a55d68u + index);
    uint8_t *entry_ptr = (uint8_t *)(0x00a56434u + index);
    uint16_t target = (uint16_t)match;

    if (*count_ptr == 0) {
        return 0;
    }

    uint32_t accumulator = 0;
    uint32_t seen = 0;
    int32_t i = 0;

    for (;;) {
        uint32_t value = (uint32_t)(*(uint16_t *)entry_ptr) & 0xfffu;

        if (seen == 0 && value == target) {
            seen = 1;
        } else {
            accumulator += CALL_CDECL(0x4026c0, value) & 0xffffu;
            if (value == target) {
                seen = 1;
            }
        }

        uint8_t count = *count_ptr;
        ++i;
        entry_ptr += 4;
        if (!(i < (int32_t)count)) {
            return accumulator;
        }
    }
}

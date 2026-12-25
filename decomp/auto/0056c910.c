#include "../decomp.h"

/* Finds an entry by low 12 bits in a per-group table and rotates it to the end of the active range. */
GAME_FN(0x56c910, CDECLCALL, void, sub_56c910, (uint32_t param_1, uint32_t param_2)) {
    uint32_t stride = (param_1 & 1) * 0x351;
    volatile uint8_t *count_ptr = &GAME_VAR(uint8_t, Player_GraveCount) + stride * 4;
    uint32_t *table = &GAME_VAR(uint32_t, Player_Grave) + stride;

    uint32_t count_initial = *count_ptr;
    int32_t idx = (int32_t)count_initial - 1;
    if (idx < 0) return;

    uint32_t target = param_2 & 0xffff;
    uint32_t *p = table + idx;
    while ((*p & 0xfff) != target) {
        idx--;
        p--;
        if (idx < 0) return;
    }

    uint32_t *found_ptr = table + idx;
    uint32_t *end_ptr = table + count_initial;
    CALL(SwapDwords_5675d0, found_ptr, end_ptr);

    uint32_t count_after_swap = *count_ptr;
    int32_t j = idx;
    uint32_t count_after_copy;
    if (j < (int32_t)count_after_swap) {
        uint32_t *cur = found_ptr;
        do {
            CALL(CopyWord_5675c0, cur, cur + 1);
            count_after_copy = *count_ptr;
            j++;
            cur++;
        } while (j < (int32_t)count_after_copy);
    }
}

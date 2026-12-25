#include "../decomp.h"

typedef struct TryBlock {
    int32_t low_state;          /* 0x00 */
    int32_t high_state;         /* 0x04 */
    int32_t catch_high_state;   /* 0x08 */
    int32_t handler_count;      /* 0x0c */
    uint32_t handlers;          /* 0x10 */
} TryBlock;

typedef struct FunctionInfo {
    uint32_t magic;             /* 0x00 */
    int32_t state_count;        /* 0x04 */
    uint32_t unwind_map;        /* 0x08 */
    uint32_t try_count;         /* 0x0c */
    TryBlock *tries;            /* 0x10 */
} FunctionInfo;

/* Finds the range of try blocks to search for a catch at this depth and state. */
GAME_FN(0x5c34a5, CDECLCALL, uint32_t, Exception_GetTryRange,
        (FunctionInfo *info, int32_t depth, int32_t state, uint32_t *start, uint32_t *end)) {
    uint32_t count = info->try_count;
    TryBlock *tries = info->tries;
    uint32_t index = count;
    uint32_t last = count;
    uint32_t range_end = count;

    if (depth >= 0) {
        do {
            if (index == 0xffffffff) {
                CALL(Crt_Inconsistency);
            }
            index--;
            TryBlock *block = (TryBlock *)((uint32_t)tries + index * 0x14u);
            int found = 0;
            if (block->high_state < state) {
                if (state <= block->catch_high_state) {
                    found = 1;
                }
            }
            if (!found && index == 0xffffffff) {
                found = 1;
            }
            if (found) {
                range_end = last;
                depth--;
                last = index;
            }
        } while (depth >= 0);
    }

    index++;
    *start = index;
    *end = range_end;
    if (range_end > count || index > range_end) {
        CALL(Crt_Inconsistency);
    }
    return (uint32_t)tries + index * 0x14u;
}

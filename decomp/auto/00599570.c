#include "../decomp.h"

/* Recursively searches the first idx+1 elements for a subset sum within [target, target+cap) */
GAME_FN(0x599570, CDECLCALL, uint32_t, SubsetSum_Check_599570,
        (int32_t *arr, int32_t idx, int32_t target, int32_t cap)) {
    if (idx >= 0) {
        int32_t *p = arr + idx;
        do {
            int32_t v = *p;
            if (v < target) {
                if (idx != 0) {
                    int32_t nextCap = cap;
                    if (v <= cap)
                        nextCap = v;
                    if (CALL_CDECL(0x599570, arr, idx - 1,
                                   (int32_t)((uint32_t)target - (uint32_t)v),
                                   nextCap) != 0)
                        return 1;
                }
            } else if (v < (int32_t)((uint32_t)target + (uint32_t)cap)) {
                return 1;
            }
            --idx;
            --p;
        } while (idx >= 0);
    }
    return 0;
}

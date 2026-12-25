#include "../decomp.h"

GAME_FN(0x599570, CDECLCALL, uint32_t, Ritual_LevelsAddUp,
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
                    if (CALL(Ritual_LevelsAddUp, arr, idx - 1,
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

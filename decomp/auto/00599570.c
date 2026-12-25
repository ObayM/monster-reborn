#include "../decomp.h"

/* whether some of the levels in levels[0..last] add up to target, no single one above cap */
GAME_FN(0x599570, CDECLCALL, uint32_t, Ritual_LevelsAddUp,
        (int32_t *levels, int32_t last, int32_t target, int32_t cap))
{
    if (last >= 0) {
        int32_t *entry = levels + last;
        do {
            int32_t level = *entry;
            if (level < target) {
                if (last != 0) {
                    int32_t next_cap = cap;
                    if (level <= cap)
                        next_cap = level;
                    if (CALL(Ritual_LevelsAddUp, levels, last - 1, target - level, next_cap) != 0)
                        return 1;
                }
            } else if (level < target + cap) {
                return 1;
            }
            --last;
            --entry;
        } while (last >= 0);
    }
    return 0;
}

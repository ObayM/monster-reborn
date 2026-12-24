#include "../decomp.h"

/* returns 1 if the three dwords at p are all zero, else 0 */
GAME_FN(0x5cd0cb, CDECLCALL, uint32_t, Triple_IsAllZero_5cd0cb, (const uint32_t *p)) {
    int i = 0;
    do {
        if (p[i] != 0)
            return 0;
        i = i + 1;
    } while (i < 3);
    return 1;
}

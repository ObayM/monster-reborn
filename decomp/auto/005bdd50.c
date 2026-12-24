#include "../decomp.h"

/* counts entries equal to value in the two per-index lists */
GAME_FN(0x5bdd50, CDECLCALL, int32_t, CountEntryMatches_5bdd50, (uint32_t index, uint32_t value)) {
    uint32_t off = index * 0xe2u;
    uint32_t count;
    int32_t result = 0;
    uint16_t v = (uint16_t)value;

    count = *(uint16_t *)(0xa54f3cu + off);
    if (count != 0) {
        uint16_t *p = (uint16_t *)(0xa54e60u + off);
        do {
            if (*p == v)
                result++;
            p++;
            count--;
        } while (count != 0);
    }

    count = *(uint16_t *)(0xa54f40u + off);
    if (count != 0) {
        uint16_t *p = (uint16_t *)(0xa54f1eu + off);
        do {
            if (*p == v)
                result++;
            p++;
            count--;
        } while (count != 0);
    }

    return result;
}

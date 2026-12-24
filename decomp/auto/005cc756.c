#include "../decomp.h"

/* scans a table of 12-byte entries for the first whose key field matches */
GAME_FN(0x5cc756, CDECLCALL, uint32_t *, FindEntry_5cc756, (uint32_t key, uint32_t *base)) {
    uint32_t count = GAME_VAR(uint32_t, 0x5f1f4c);
    uint32_t *p = base;
    uint32_t end = (uint32_t)base + count * 12u;

    if (*p != key) {
        do {
            p = (uint32_t *)((uint32_t)p + 12u);
            if ((uint32_t)p >= end)
                break;
        } while (*p != key);
    }

    if ((uint32_t)p >= end || *p != key)
        return NULL;
    return p;
}

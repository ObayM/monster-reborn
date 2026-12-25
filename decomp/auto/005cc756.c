#include "../decomp.h"

/* scans a table of 12-byte entries for the first whose key field matches */
GAME_FN(0x5cc756, CDECLCALL, uint32_t *, Except_FindEntry, (uint32_t key, uint32_t *base)) {
    uint32_t count = Except_TableCount;
    uint32_t *entry = base;
    uint32_t *end = (uint32_t *)((uint32_t)base + count * 12);

    if (*entry != key) {
        do {
            entry = (uint32_t *)((uint32_t)entry + 12);
            if ((uint32_t)entry >= (uint32_t)end)
                break;
        } while (*entry != key);
    }

    if ((uint32_t)entry >= (uint32_t)end || *entry != key)
        return NULL;
    return entry;
}

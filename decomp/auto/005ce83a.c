#include "../decomp.h"

/* finds an entry (stride 0x0c) whose field at +4 equals key, scanning count entries at base */
GAME_FN(0x5ce83a, CDECLCALL, uint32_t, Array_FindByField_5ce83a, (uint32_t key, uint32_t base)) {
    uint32_t count = GAME_VAR(uint32_t, 0x5f1f4c);
    uint32_t end = base + count * 12u;
    uint32_t cur = base;

    if (*(uint32_t *)(uintptr_t)(base + 4) != key) {
        do {
            cur += 12u;
            if (cur >= end)
                break;
        } while (*(uint32_t *)(uintptr_t)(cur + 4) != key);
    }

    if (cur >= end || *(uint32_t *)(uintptr_t)(cur + 4) != key)
        return 0;
    return cur;
}

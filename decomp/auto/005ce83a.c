#include "../decomp.h"

/* finds the table entry (12 bytes each) whose second dword equals key, returning its address or 0 */
GAME_FN(0x5ce83a, CDECLCALL, uint32_t, Signal_FindAction, (uint32_t key, uint32_t base)) {
    uint32_t count = Except_TableCount;
    uint32_t end = base + count * 12u;
    uint32_t entry = base;

    if (*(uint32_t *)(uintptr_t)(base + 4) != key) {
        do {
            entry += 12u;
            if (entry >= end)
                break;
        } while (*(uint32_t *)(uintptr_t)(entry + 4) != key);
    }

    if (entry >= end || *(uint32_t *)(uintptr_t)(entry + 4) != key)
        return 0;
    return entry;
}

#include "../decomp.h"

/* checks whether a byte value appears in the zero-terminated table at 0x5ebe58 */
GAME_FN(0x45a2e0, STDCALL, uint32_t, sub_45a2e0_45a2e0, (uint32_t ch)) {
    const uint8_t *p = (const uint8_t *)0x5ebe58;
    if (*p == 0) {
        return (uint32_t)(uintptr_t)p & 0xffffff00u;
    }
    do {
        uint32_t c = *p;
        p++;
        if (c == ch) {
            return ((uint32_t)(uintptr_t)p & 0xffffff00u) | 1;
        }
    } while (*p != 0);
    return (uint32_t)(uintptr_t)p & 0xffffff00u;
}

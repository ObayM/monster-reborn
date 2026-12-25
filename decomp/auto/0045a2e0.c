#include "../decomp.h"

/* A character that may stick out past the line end. */
GAME_FN(0x45a2e0, STDCALL, uint32_t, TextLayout_IsHangingChar, (uint32_t ch)) {
    const uint8_t *p = (const uint8_t *)ADDR(TextLayout_HangingChars);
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

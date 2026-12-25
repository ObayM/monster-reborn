#include "../decomp.h"

/* A character that may stick out past the line end; the answer travels in bit 0 of the returned table address. */
GAME_FN(0x45a2e0, STDCALL, uint32_t, TextLayout_IsHangingChar, (uint32_t ch)) {
    const uint8_t *p = TextLayout_HangingChars;
    if (*p == 0) {
        return (uint32_t)(uintptr_t)p & 0xffffff00;
    }
    do {
        uint32_t c = *p++;
        if (c == ch) {
            return ((uint32_t)(uintptr_t)p & 0xffffff00) | 1;
        }
    } while (*p != 0);
    return (uint32_t)(uintptr_t)p & 0xffffff00;
}

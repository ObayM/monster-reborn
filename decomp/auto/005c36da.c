#include "../decomp.h"

/* copies a null-terminated UTF-16 string from src to dst */
GAME_FN(0x5c36da, CDECLCALL, void, WideStrCpy_5c36da, (uint16_t *dst, const uint16_t *src)) {
    uint16_t c = *src;
    *dst = c;
    for (;;) {
        dst++;
        src++;
        if (c == 0) break;
        c = *src;
        *dst = c;
    }
}

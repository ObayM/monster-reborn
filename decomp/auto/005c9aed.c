#include "../decomp.h"

/* parses a hex string (digits, a-f, A-F) into an integer; non-hex chars are treated with the same -48 offset as digits */
GAME_FN(0x5c9aed, CDECLCALL, int32_t, HexStrToInt_5c9aed, (const char *s)) {
    uint32_t acc = 0;
    for (;;) {
        int8_t c = (int8_t)*s;
        s++;
        if (c == 0) break;
        if (c >= 0x61 && c <= 0x66) {
            c = (int8_t)(c + (int8_t)0xd9);
        } else if (c >= 0x41 && c <= 0x46) {
            c = (int8_t)(c + (int8_t)0xf9);
        }
        acc = ((acc + 0xffffffdu) << 4) + (uint32_t)(int32_t)c;
    }
    return (int32_t)acc;
}

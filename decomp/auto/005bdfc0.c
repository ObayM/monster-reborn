#include "../decomp.h"

/* copies a string up to the first "%d", substituting the value and appending the remaining text */
GAME_FN(0x5bdfc0, CDECLCALL, void, Format_PercentD_5bdfc0, (uint8_t *dst, uint32_t src, uint32_t value)) {
    uint8_t *s;
    uint8_t c;

    *dst = 0;

    if ((src & 0xfffe0000u) == 0) {
        src = CALL_CDECL(0x402560, src);
    }

    s = (uint8_t *)src;
    c = *s;

    while (c != 0) {
        if (c == '%' && s[1] == 'd') {
            break;
        }
        *dst = c;
        dst++;
        s++;
        c = *s;
    }

    *dst = 0;

    if (c == 0) {
        return;
    }

    s += 2;

    if (CALL_CDECL(0x5be150) != 0) {
        CALL_CDECL(0x5bdf20, dst, value);
    } else {
        CALL_CDECL(0x5bdec0, dst, value);
    }

    CALL_CDECL(0x5bde70, dst, s);
}

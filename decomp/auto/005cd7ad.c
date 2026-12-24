#include "../decomp.h"

/* the C library's wctomb */
GAME_FN(0x5cd7ad, CDECLCALL, int, wctomb_5cd7ad, (char *out, uint16_t ch)) {
    if (!out) return 0;
    if (!GAME_VAR(uint32_t, 0xa539dc)) {
        if (ch <= 0xff) {
            *out = (char)ch;
            return 1;
        }
    } else {
        uint32_t unknown = 0;
        int size = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0x220, &ch, 1,
                            out, GAME_VAR(uint32_t, 0x5f11f4), 0, &unknown);
        if (size && !unknown) return size;
    }
    *(uint32_t *)CALL_CDECL(0x5c8513) = 42;   /* EILSEQ */
    return -1;
}

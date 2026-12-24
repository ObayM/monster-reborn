#include "../decomp.h"

/* the C library's GetStringTypeW: goes through the byte version where the system has no wide one */
GAME_FN(0x5cd94e, CDECLCALL, uint32_t, crtGetStringTypeW_5cd94e, (uint32_t info, const uint16_t *text, int length, uint16_t *types, uint32_t codepage, uint32_t locale)) {
    uint32_t *mode = &GAME_VAR(uint32_t, 0xa53c78);
    uint16_t probe[2];
    if (*mode == 0) {
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da0dc), 1, 0x5dde70, 1, probe)) *mode = 1;
        else if (CALL_STD(GAME_VAR(uint32_t, 0x5da0e0), 0, 1, 0x5f3298, 1, probe)) *mode = 2;
        else return 0;
    }
    if (*mode == 1) return CALL_STD(GAME_VAR(uint32_t, 0x5da0dc), info, text, length, types);
    if (*mode != 2) return 0;

    if (codepage == 0) codepage = GAME_VAR(uint32_t, 0xa539ec);
    uint32_t size = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), codepage, 0x220, text, length, 0, 0, 0, 0);
    if (!size) return 0;
    char *bytes = __builtin_alloca((size + 3) & ~3u);
    CALL_CDECL(0x5c9b50, bytes, 0, size);
    if (!CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), codepage, 0x220, text, length, bytes, size, 0, 0)) return 0;

    /* one type more than there should be: if anything lands there, a character took two bytes */
    uint16_t *found = __builtin_alloca((size * 2 + 5) & ~3u);
    if (locale == 0) locale = GAME_VAR(uint32_t, 0xa539dc);
    found[length] = 0xffff;
    found[length - 1] = 0xffff;
    uint32_t result = CALL_STD(GAME_VAR(uint32_t, 0x5da0e0), locale, info, bytes, size, found);
    if (found[length - 1] == 0xffff || found[length] != 0xffff) return 0;
    CALL_CDECL(0x5c38c0, types, found, length * 2);
    return result;
}

#include "../decomp.h"

/* locale/collate-style init: builds a table check using a 0x351-byte scratch buffer, frees it if all entries match */
GAME_FN(0x5c49c9, CDECLCALL, uint32_t, Locale_BuildCompositeString, (void)) {
    uint32_t ok = 1;
    uint32_t p;
    if (GAME_VAR(uint32_t, ADDR(Locale_Categories)) == 0) {
        GAME_VAR(uint32_t, ADDR(Locale_Categories)) = CALL(Crt_Malloc, 0x351);
    }
    FIELD(uint8_t, GAME_VAR(uint32_t, ADDR(Locale_Categories)), 0) = 0;
    CALL(Locale_ConcatStrings, GAME_VAR(uint32_t, ADDR(Locale_Categories)), 3, GAME_VAR(uint32_t, 0x5f0d7c), 0x5ddd3c, GAME_VAR(uint32_t, 0x5f0d80));
    p = 0x5f0d80;
    do {
        uint32_t old = p;
        CALL(Crt_StrAppend, GAME_VAR(uint32_t, ADDR(Locale_Categories)), 0x5ddd34);
        p += 0xc;
        if (CALL(Crt_StrCmp, FIELD(uint32_t, old, 0), FIELD(uint32_t, p, 0)) != 0) {
            ok = 0;
        }
        CALL(Locale_ConcatStrings, GAME_VAR(uint32_t, ADDR(Locale_Categories)), 3, FIELD(uint32_t, p, -4), 0x5ddd3c, FIELD(uint32_t, p, 0));
    } while ((int32_t)p < 0x5f0db0);
    if (ok == 0) {
        return GAME_VAR(uint32_t, ADDR(Locale_Categories));
    }
    CALL(Crt_Free, GAME_VAR(uint32_t, ADDR(Locale_Categories)));
    GAME_VAR(uint32_t, ADDR(Locale_Categories)) = 0;
    return GAME_VAR(uint32_t, 0x5f0d8c);
}

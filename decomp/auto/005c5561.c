#include "../decomp.h"

/* clears the 256-byte block at Codepage_CharFlags plus several related globals */
GAME_FN(0x5c5561, CDECLCALL, void, Crt_ClearMbTables, (void)) {
    uint32_t *p = &GAME_VAR(uint32_t, ADDR(Codepage_CharFlags));
    int i;
    for (i = 0; i < 0x40; i++) {
        p[i] = 0;
    }
    GAME_VAR(uint8_t, 0xa59940) = 0;
    Codepage_Current = 0;
    Codepage_IsMultibyte = 0;
    Codepage_Lcid = 0;
    GAME_VAR(uint32_t, 0xa59720) = 0;
    GAME_VAR(uint32_t, 0xa59724) = 0;
    GAME_VAR(uint32_t, 0xa59728) = 0;
}

#include "../decomp.h"

/* clears the 256-byte block at Codepage_CharFlags plus several related globals */
GAME_FN(0x5c5561, CDECLCALL, void, Crt_ClearMbTables, (void)) {
    uint32_t *flags = &GAME_VAR(uint32_t, ADDR(Codepage_CharFlags));

    for (uint32_t i = 0; i < 0x40; i++) flags[i] = 0;

    GAME_VAR(uint8_t, 0xa59940) = 0;
    Codepage_Current = 0;
    Codepage_IsMultibyte = 0;
    Codepage_Lcid = 0;
    Codepage_MbTable1 = 0;
    Codepage_MbTable2 = 0;
    Codepage_MbTable3 = 0;
}

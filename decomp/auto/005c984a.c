#include "../decomp.h"

/* checks a string against a formatted buffer and flags a match in globals 0xa53a50/54/38 */
GAME_FN(0x5c984a, STDCALL, uint32_t, sub_5c984a, (const char *s)) {
    uint8_t buf[0x78];
    uint32_t esi = CALL(HexStrToInt_5c9aed, s);
    uint32_t t = GAME_VAR(uint32_t, 0xa53a3c);
    uint32_t m = (t != 0) ? 0xFFFFFFFFu : 0u;
    uint32_t arg2 = (m & 0xFFFFF005u) + 0x1002u;
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), esi, arg2, buf, 0x78);
    if (r == 0) {
        GAME_VAR(uint32_t, 0xa53a50) = 0;
        return 1;
    }
    if (CALL(StrICmp_5cdb20, GAME_VAR(uint32_t, 0xa53a4c), buf) == 0) {
        if (CALL(Table_ContainsWord, esi) != 0) {
            GAME_VAR(uint32_t, 0xa53a50) |= 4;
            GAME_VAR(uint32_t, 0xa53a54) = esi;
            GAME_VAR(uint32_t, 0xa53a38) = esi;
        }
    }
    return ((~GAME_VAR(uint32_t, 0xa53a50)) >> 2) & 1;
}

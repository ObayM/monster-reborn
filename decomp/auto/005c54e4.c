#include "../decomp.h"

/* CRT helper: resolves a code page selector (-2 OEM, -3 ANSI, -4 locale default) and sets the "user default" flag */
GAME_FN(0x5c54e4, CDECLCALL, int32_t, CRT_GetCodePage_5c54e4, (int32_t cp)) {
    GAME_VAR(uint32_t, 0xa5391c) = 0;
    if (cp == -2) {
        GAME_VAR(uint32_t, 0xa5391c) = 1;
        return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da158));
    }
    if (cp == -3) {
        GAME_VAR(uint32_t, 0xa5391c) = 1;
        return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da15c));
    }
    if (cp == -4) {
        cp = GAME_VAR(int32_t, 0xa539ec);
        GAME_VAR(uint32_t, 0xa5391c) = 1;
    }
    return cp;
}

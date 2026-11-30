#include "../decomp.h"

/* CRT _setargv: builds argv from the command line */
GAME_FN(0x5cc8a1, CDECLCALL, uint32_t, _setargv_5cc8a1, (void)) {
    int32_t numargs, numchars;
    uint32_t p, str;
    if (GAME_VAR(uint32_t, 0xa59704) == 0) {
        CALL_CDECL(0x5c570f);
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da094), 0, 0xa53b60, 0x104);
    str = GAME_VAR(uint32_t, 0xa59710);
    GAME_VAR(uint32_t, 0xa539c0) = 0xa53b60;
    if (*(char *)str == 0) {
        str = 0xa53b60;
    }
    CALL_CDECL(0x5cc93a, str, 0, 0, &numargs, &numchars);
    p = CALL_CDECL(0x5c5b32, (uint32_t)(numchars + numargs * 4));
    if (p == 0) {
        CALL_CDECL(0x5c5f60, 8);
    }
    CALL_CDECL(0x5cc93a, str, p, (uint32_t)(p + numargs * 4), &numargs, &numchars);
    GAME_VAR(uint32_t, 0xa539a8) = p;
    GAME_VAR(uint32_t, 0xa539a4) = (uint32_t)(numargs - 1);
    return (uint32_t)(numargs - 1);
}

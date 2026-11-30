#include "../decomp.h"

/* CRT doexit(code, quick, retcaller): runs atexit/onexit tables, then exits the process */
GAME_FN(0x5c7053, CDECLCALL, uint32_t, CRT_doexit_5c7053, (uint32_t code, int32_t quick, int32_t retcaller)) {
    CALL_CDECL(0x5c70f8);
    if (GAME_VAR(uint32_t, 0xa539d0) == 1) {
        uint32_t proc = CALL_STD(GAME_VAR(uint32_t, 0x5da124));
        CALL_STD(GAME_VAR(uint32_t, 0x5da128), proc, code);
    }
    GAME_VAR(uint32_t, 0xa539cc) = 1;
    GAME_VAR(uint8_t, 0xa539c8) = (uint8_t)retcaller;
    if (quick == 0) {
        if (GAME_VAR(uint32_t, 0xa5970c) != 0) {
            uint32_t *p = (uint32_t *)(GAME_VAR(uint32_t, 0xa59708) - 4);
            while ((uint32_t)p >= GAME_VAR(uint32_t, 0xa5970c)) {
                uint32_t fn = *p;
                if (fn != 0) {
                    CALL_CDECL(fn);
                }
                p--;
            }
        }
        CALL_CDECL(0x5c710a, 0x5eb400, 0x5eb408);
    }
    CALL_CDECL(0x5c710a, 0x5eb40c, 0x5eb414);
    if (retcaller != 0) {
        return CALL_CDECL(0x5c7101);
    }
    GAME_VAR(uint32_t, 0xa539d0) = 1;
    CALL_STD(GAME_VAR(uint32_t, 0x5da138), code);
    return 0;
}

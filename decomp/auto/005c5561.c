#include "../decomp.h"

/* clears the 256-byte block at 0xa59840 plus several related globals */
GAME_FN(0x5c5561, CDECLCALL, void, sub_5c5561, (void)) {
    uint32_t *p = &GAME_VAR(uint32_t, 0xa59840);
    int i;
    for (i = 0; i < 0x40; i++) {
        p[i] = 0;
    }
    GAME_VAR(uint8_t, 0xa59940) = 0;
    GAME_VAR(uint32_t, 0xa59714) = 0;
    GAME_VAR(uint32_t, 0xa5972c) = 0;
    GAME_VAR(uint32_t, 0xa59944) = 0;
    GAME_VAR(uint32_t, 0xa59720) = 0;
    GAME_VAR(uint32_t, 0xa59724) = 0;
    GAME_VAR(uint32_t, 0xa59728) = 0;
}

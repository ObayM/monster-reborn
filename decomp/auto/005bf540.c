#include "../decomp.h"

/* Releases the global reference-counted string/buffer and clears the three related globals. */
GAME_FN(0x5bf540, CDECLCALL, void, GlobalString_Release_5bf540, (void)) {
    uint32_t p = GAME_VAR(uint32_t, 0xa53764);

    if (p != 0) {
        uint8_t ref = *(uint8_t *)(p - 1);
        if (ref == 0 || ref == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(ref - 1);
        }
    }

    GAME_VAR(uint32_t, 0xa53764) = 0;
    GAME_VAR(uint32_t, 0xa53768) = 0;
    GAME_VAR(uint32_t, 0xa5376c) = 0;
}

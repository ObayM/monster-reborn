#include "../decomp.h"

/* one-time release/cleanup of a global reference-counted buffer */
GAME_FN(0x540d70, CDECLCALL, void, Global_Release_540d70, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0x5f6da8);

    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f6da8) = flag | 1;

        uint32_t ptr = GAME_VAR(uint32_t, 0x5f6db4);
        if (ptr != 0) {
            uint8_t ref = *(uint8_t *)(ptr - 1);
            if (ref == 0 || ref == 0xff) {
                CALL_CDECL(0x54a2d0, ptr - 1);
            } else {
                *(uint8_t *)(ptr - 1) = (uint8_t)(ref - 1);
            }
        }

        GAME_VAR(uint32_t, 0x5f6db4) = 0;
        GAME_VAR(uint32_t, 0x5f6db8) = 0;
        GAME_VAR(uint32_t, 0x5f6dbc) = 0;
    }
}

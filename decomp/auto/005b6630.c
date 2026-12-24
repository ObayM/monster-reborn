#include "../decomp.h"

/* checks a player (request?) against a table of 8-byte entries; returns 1 on first match */
GAME_FN(0x5b6630, CDECLCALL, uint32_t, sub_5b6630, (uint32_t param_1)) {
    uint8_t *entry = (uint8_t *)0x5dd4c0;
    do {
        if (CALL_CDECL(0x5b5e00, param_1, entry) != 0) {
            return 1;
        }
        entry += 8;
    } while ((int32_t)entry < 0x5dd850);
    return 0;
}

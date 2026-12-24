#include "../decomp.h"

/* advances a 3-bit state machine in a global word, returning 0 on success and 1 for the "other" states */
GAME_FN(0x5bdb40, CDECLCALL, uint32_t, sub_5bdb40, (void)) {
    uint32_t v, t;

    if (CALL_CDECL(0x5bd2d0) == 0) {
        return 1;
    }
    v = GAME_VAR(uint32_t, 0xa58260);
    switch (v & 7) {
    case 0:
        CALL_CDECL(0x5bd210);
        goto update_zero;
    case 1:
        if ((v & 8) == 0) {
            return 0;
        }
        t = ((v + 1) ^ v) & 7;
        GAME_VAR(uint32_t, 0xa58260) = v ^ t;
        return 0;
    case 2:
        if (CALL_CDECL(0x444210) != 0) {
            CALL_CDECL(0x5bd2a0);
            goto update_zero;
        }
        v = GAME_VAR(uint32_t, 0xa58260);
        if ((v & 0x10) == 0) {
            return 0;
        }
        t = ((v + 1) ^ v) & 7;
        GAME_VAR(uint32_t, 0xa58260) = v ^ t;
        return 0;
    default:
        return 1;
    }

update_zero:
    v = GAME_VAR(uint32_t, 0xa58260);
    t = ((v + 1) ^ v) & 7;
    GAME_VAR(uint32_t, 0xa58260) = v ^ t;
    return 0;
}

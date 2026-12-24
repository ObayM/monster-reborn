#include "../decomp.h"

/* advances the current phase based on the phase byte and a player slot */
GAME_FN(0x5860e0, CDECLCALL, uint32_t, sub_5860e0, (uint8_t *param_1)) {
    uint8_t phase;
    uint32_t u;
    uint8_t *players;

    if ((param_1[4] & 4) != 0) {
        return 0;
    }

    phase = GAME_VAR(uint8_t, 0xa55c8a);
    players = &GAME_VAR(uint8_t, 0xa55d68);

    switch (phase) {
    case 0x7d:
        CALL_CDECL(0x578b60, 1 - (param_1[2] & 1), 5);
        CALL_CDECL(0x579890);
        return 0x7c;

    case 0x7e:
        CALL_CDECL(0x579810);
        CALL_CDECL(0x578b60, param_1[2] & 1, 5);
        return 0x7d;

    case 0x7f:
        u = param_1[2] & 1;
        if (players[(1 - u) * 0x6a2] == 0) {
            return 0x7e;
        }
        CALL_CDECL(0x575970, 1 - u, 0, 1);
        return 0x7f;

    case 0x80:
        u = param_1[2] & 1;
        if (players[u * 0x6a2] != 0) {
            CALL_CDECL(0x575970, u, 0, 0);
            return 0x80;
        }
        return 0x7f;

    default:
        return 0;
    }
}

#include "../decomp.h"

/* advances the current phase based on the phase byte and a player slot */
GAME_FN(0x5860e0, CDECLCALL, uint16_t, sub_5860e0, (uint8_t *param_1)) {
    uint8_t phase;
    uint32_t u;
    uint8_t *players;

    if ((param_1[4] & 4) != 0) {
        return 0;
    }

    phase = GAME_VAR(uint8_t, Ask_RunStep);
    players = &GAME_VAR(uint8_t, Player_HandCount);

    switch (phase) {
    case 0x7d:
        CALL(Player_Draw, 1 - (param_1[2] & 1), 5);
        CALL(Trigger_Release);
        return 0x7c;

    case 0x7e:
        CALL(Trigger_Hold);
        CALL(Player_Draw, param_1[2] & 1, 5);
        return 0x7d;

    case 0x7f:
        u = param_1[2] & 1;
        if (players[(1 - u) * 0xd44] == 0) {
            return 0x7e;
        }
        CALL(Hand_Discard, 1 - u, 0, 1);
        return 0x7f;

    case 0x80:
        u = param_1[2] & 1;
        if (players[u * 0xd44] != 0) {
            CALL(Hand_Discard, u, 0, 0);
            return 0x80;
        }
        return 0x7f;

    default:
        return 0;
    }
}

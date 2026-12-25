#include "../decomp.h"

GAME_FN(0x5bdb40, CDECLCALL, uint32_t, Net_ExchangeDecks, (void)) {
    uint32_t v, t;

    if (CALL(Net_Receive) == 0) {
        return 1;
    }
    v = GAME_VAR(uint32_t, Pending_Questions);
    switch (v & 7) {
    case 0:
        CALL(Net_SendDeck);
        goto update_zero;
    case 1:
        if ((v & 8) == 0) {
            return 0;
        }
        t = ((v + 1) ^ v) & 7;
        GAME_VAR(uint32_t, Pending_Questions) = v ^ t;
        return 0;
    case 2:
        if (CALL(sub_444210) != 0) {
            CALL(Net_SendCmd_f005);
            goto update_zero;
        }
        v = GAME_VAR(uint32_t, Pending_Questions);
        if ((v & 0x10) == 0) {
            return 0;
        }
        t = ((v + 1) ^ v) & 7;
        GAME_VAR(uint32_t, Pending_Questions) = v ^ t;
        return 0;
    default:
        return 1;
    }

update_zero:
    v = GAME_VAR(uint32_t, Pending_Questions);
    t = ((v + 1) ^ v) & 7;
    GAME_VAR(uint32_t, Pending_Questions) = v ^ t;
    return 0;
}

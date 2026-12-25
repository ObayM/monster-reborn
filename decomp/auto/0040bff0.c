#include "../decomp.h"

/* Scans an input queue for an event matching the configured code, then clears a status flag */
GAME_FN(0x40bff0, CDECLCALL, uint32_t, sub_40bff0, (void)) {
    uint16_t target = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t i;

    CALL(sub_449e10);
    i = CALL(Replay_AtEnd);
    while (i == 0) {
        uint32_t p;

        CALL(Replay_Advance);
        p = CALL(Replay_GetEvent);
        if (*(uint16_t *)p == 0xfa) {
            uint32_t q = CALL(Replay_GetEvent);
            if (*(uint16_t *)(q + 2) == target)
                goto done;
        }
        i = CALL(Replay_AtEnd);
    }
    CALL(sub_449e10);

done: {
    uint32_t v = GAME_VAR(uint32_t, Command_State);
    v &= 0xffffbfffu;
    GAME_VAR(uint32_t, Command_State) = v;
    return v;
}
}

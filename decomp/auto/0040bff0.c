#include "../decomp.h"

/* Scans an input queue for an event matching the configured code, then clears a status flag */
GAME_FN(0x40bff0, CDECLCALL, uint32_t, Command_JumpToLabel, (void)) {
    uint16_t target = Event_Arg1;
    uint32_t i;

    CALL(Replay_Rewind);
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
    CALL(Replay_Rewind);

done: {
    uint32_t v = Command_State;
    v &= 0xffffbfffu;
    Command_State = v;
    return v;
}
}

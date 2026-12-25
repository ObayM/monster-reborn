#include "../types/net.h"

/* an event that came from the other computer: keep it and let the replay record it */
GAME_FN(0x5b93f0, CDECLCALL, uint32_t, Event_Receive, (uint32_t number, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint16_t event[4];
    uint32_t pending;

    /* the word covers the event step and the cost step next to it, only the event step is cleared */
    GAME_VAR(uint16_t, ADDR(Net_EventStep)) &= 0xff00u;

    pending = NET.pending;
    Net_Event = (uint16_t)number;
    event[0] = (uint16_t)number;
    pending |= 0x80u;
    Net_EventArg1 = (uint16_t)arg1;
    Net_EventArg2 = (uint16_t)arg2;
    Net_EventArg3 = (uint16_t)arg3;
    NET.pending = pending;
    event[1] = (uint16_t)arg1;
    event[2] = (uint16_t)arg2;
    event[3] = (uint16_t)arg3;
    return CALL(Replay_AddEvent, event);
}

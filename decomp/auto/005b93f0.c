#include "../decomp.h"

GAME_FN(0x5b93f0, CDECLCALL, uint32_t, Event_Receive, (uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    uint16_t buf[4];
    uint32_t flags;

    GAME_VAR(uint16_t, ADDR(Net_EventStep)) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Net_EventStep)) & 0xff00);

    flags = Pending_Questions;
    Net_Event = (uint16_t)a;
    buf[0] = (uint16_t)a;
    flags |= 0x80;

    Net_EventArg1 = (uint16_t)b;
    Net_EventArg2 = (uint16_t)c;
    Net_EventArg3 = (uint16_t)d;
    Pending_Questions = flags;

    buf[1] = (uint16_t)b;
    buf[2] = (uint16_t)c;
    buf[3] = (uint16_t)d;
    return CALL(Replay_AddEvent, buf);
}

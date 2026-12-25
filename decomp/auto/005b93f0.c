#include "../decomp.h"

GAME_FN(0x5b93f0, CDECLCALL, uint32_t, Event_Receive, (uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    uint16_t buf[4];
    uint32_t flags;

    GAME_VAR(uint16_t, Net_EventStep) = (uint16_t)(GAME_VAR(uint16_t, Net_EventStep) & 0xff00);

    flags = GAME_VAR(uint32_t, Pending_Questions);
    GAME_VAR(uint16_t, Net_Event) = (uint16_t)a;
    buf[0] = (uint16_t)a;
    flags |= 0x80;

    GAME_VAR(uint16_t, 0xa5828e) = (uint16_t)b;
    GAME_VAR(uint16_t, 0xa58290) = (uint16_t)c;
    GAME_VAR(uint16_t, 0xa58292) = (uint16_t)d;
    GAME_VAR(uint32_t, Pending_Questions) = flags;

    buf[1] = (uint16_t)b;
    buf[2] = (uint16_t)c;
    buf[3] = (uint16_t)d;
    return CALL(Replay_AddEvent, buf);
}

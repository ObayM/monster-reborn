#include "../types/net.h"

/* carries out the event the other computer sent, one step per call, and tells it when a step is done */
GAME_FN(0x5b9bf0, CDECLCALL, uint32_t, Event_RunReceived, (void)) {
    uint32_t state = Net_EventStep & 0xff;
    if (state == 0) {
        CALL(MemCopy, ADDR(Event_Current), ADDR(Net_Event), 8);
        uint32_t flags = Command_State;
        uint32_t step = Net_EventStep;
        flags = (flags & 0xffffff80) | 0x4000;
        Command_State = flags;
        uint32_t low = Net_EventStep & 0xff;
        step += 1;
        step = (step & 0xffffff00) | ((step & 0xff) ^ low);
        step &= 0xff;
        Net_EventStep ^= step;
    } else if (state != 1) {
        if (state == 2)
            goto fire;
        return 1;
    }
    CALL(Event_RunHandler);
    if ((Command_State & 0x4000) != 0)
        return 1;
    {
        uint32_t step = Net_EventStep;
        uint32_t low = Net_EventStep & 0xff;
        step += 1;
        step = (step & 0xffffff00) | ((step & 0xff) ^ low);
        step &= 0xff;
        Net_EventStep ^= step;
    }
fire:
    CALL(Net_SendWords, NET_EVENT_DONE, 0, 0, 0);
    Pending_Questions &= 0xffffff7f;
    return 1;
}

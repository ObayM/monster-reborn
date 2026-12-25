#include "../decomp.h"

GAME_FN(0x5b9bf0, CDECLCALL, uint32_t, Event_RunReceived, (void)) {
    uint32_t state = Net_EventStep & 0xffu;
    if (state == 0) {
        CALL(MemCopy, ADDR(Event_Current), ADDR(Net_Event), 8);
        uint32_t v = Command_State;
        uint32_t ecx = Net_EventStep;
        v = (v & 0xffffff80u) | 0x4000u;
        Command_State = v;
        uint32_t al = Net_EventStep & 0xffu;
        ecx += 1;
        ecx = (ecx & 0xffffff00u) | ((ecx & 0xffu) ^ al);
        ecx &= 0xffu;
        Net_EventStep ^= ecx;
    } else if (state != 1) {
        if (state == 2) goto fire;
        return 1;
    }
    CALL(Event_RunHandler);
    if ((Command_State & 0x4000u) != 0)
        return 1;
    {
        uint32_t edx = Net_EventStep;
        uint32_t al = Net_EventStep & 0xffu;
        edx += 1;
        edx = (edx & 0xffffff00u) | ((edx & 0xffu) ^ al);
        edx &= 0xffu;
        Net_EventStep ^= edx;
    }
fire:
    CALL(Net_SendWords, 0xf042, 0, 0, 0);
    {
        uint32_t v = Pending_Questions;
        v &= 0xffffff7fu;
        Pending_Questions = v;
    }
    return 1;
}

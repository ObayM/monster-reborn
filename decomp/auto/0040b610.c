#include "../decomp.h"

/* periodic check on the game's internal counter/state; dispatches to a worker or polls a virtual method */
GAME_FN(0x40b610, CDECLCALL, uint32_t, sub_40b610, (void)) {
    uint32_t v = GAME_VAR(uint32_t, Command_State);

    if ((v & 0x7f) != 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t p = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x133c);
        uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)p, 0x0);
        uint32_t r = CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x4), (void *)(uintptr_t)p);
        if ((r & 0xff) != 0) {
            return r;
        }
        v = GAME_VAR(uint32_t, Command_State);
        v &= ~0x4000u;
        GAME_VAR(uint32_t, Command_State) = v;
        return v;
    }

    uint32_t eax = v;
    uint32_t ecx = (eax + 1) ^ eax;
    uint32_t edx = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    ecx &= 0x7f;
    eax ^= ecx;
    GAME_VAR(uint32_t, Command_State) = eax;
    {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t p = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x133c) + 0xac;
        return CALL(Tutorial_SetBustup, (void *)(uintptr_t)p, edx);
    }
}

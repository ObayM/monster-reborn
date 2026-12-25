#include "../decomp.h"

/* periodic state update: asks a listener using the current 7-bit state, or bumps the counter and updates state */
GAME_FN(0x40c090, CDECLCALL, uint32_t, sub_40c090, (void)) {
    uint32_t v0 = GAME_VAR(uint32_t, Event_Current);
    uint32_t edx = GAME_VAR(uint32_t, Command_State);
    uint32_t v1 = GAME_VAR(uint32_t, Event_Arg2);
    uint32_t ecx = (v0 & 0xffffu) >> 15;
    uint32_t esi = (v0 >> 16) & 0xffffu;
    uint32_t edi = v1 & 0xffffu;
    uint32_t eax = (v1 >> 16) & 0xffffu;

    if ((edx & 0x7fu) != 0) {
        uint32_t p = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t obj = *(uint32_t *)(p + 0x1308);
        eax = p;
        if (obj != 0) {
            uint32_t vt = *(uint32_t *)obj;
            uint32_t r = CALL_FAST(*(uint32_t *)(vt + 4), (void *)obj, edx);
            if ((r & 0xffu) != 0)
                return r;
            eax = r;
            edx = GAME_VAR(uint32_t, Command_State);
        }
        edx &= ~0x4000u;
        GAME_VAR(uint16_t, Dialog_Answer) = GAME_VAR(uint16_t, Selection_Picked);
        GAME_VAR(uint32_t, Command_State) = edx;
        return eax;
    }

    edx ^= (((edx + 1u) ^ edx) & 0x7fu);
    GAME_VAR(uint32_t, Command_State) = edx;
    if (eax == 0)
        eax = (esi != 0xaau) ? 6u : 11u;
    return CALL(Selection_Open, ecx, eax, esi, edi);
}

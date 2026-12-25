#include "../decomp.h"

/* periodic per-cell state machine: promotes a cell's stage counter and drives the slot entry update */
GAME_FN(0x40b370, CDECLCALL, void, sub_40b370, (void)) {
    uint32_t bit15 = (GAME_VAR(uint32_t, Event_Current) & 0x8000u) >> 15;
    uint32_t hi = *(uint16_t *)Event_Arg1;
    uint32_t edi = hi * 0x90u + bit15 * 0xd44u;

    uint32_t stage = (uint32_t)(*(uint16_t *)(Place_Flags + edi) >> 6) & 7u;
    uint32_t ebx = GAME_VAR(uint32_t, Event_Arg2);
    if (stage == 0 || (int32_t)stage > (int32_t)(ebx & 0xffffu)) {
        ebx &= 0xffffu;
    } else {
        ebx = stage;
    }

    if ((*(uint32_t *)(Place_Card + edi) & 0xfffu) == 0) {
        GAME_VAR(uint32_t, Command_State) &= 0xffffbfffu;
        return;
    }

    uint32_t state = GAME_VAR(uint32_t, Command_State) & 0x7fu;
    if (state == 0) {
        uint32_t entry = CALL(Slot_GetEntry, bit15, hi, 0);
        if (entry != 0) {
            uint16_t w = *(uint16_t *)(Place_Flags + edi);
            w = (uint16_t)(((ebx & 7u) << 6) | (w & 0xfe3fu));
            *(uint16_t *)(Place_Flags + edi) = w;
            *(uint32_t *)(entry + 0x18) = 4;
            *(uint32_t *)(entry + 0x1c) = 0x200;
        }
        uint32_t eax = GAME_VAR(uint32_t, Command_State);
        uint32_t edx = (eax + 1) ^ eax;
        edx &= 0x7fu;
        eax ^= edx;
        GAME_VAR(uint32_t, Command_State) = eax;
    } else if (state == 1) {
        uint32_t r = CALL(sub_41d050, GAME_VAR(uint32_t, 0x5f300c));
        if ((r & 0xffu) == 0) {
            GAME_VAR(uint32_t, Command_State) &= 0xffffbfffu;
        }
    }
}

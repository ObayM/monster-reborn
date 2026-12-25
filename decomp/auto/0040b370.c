#include "../decomp.h"

/* periodic per-cell state machine: promotes a cell's stage counter and drives the slot entry update */
GAME_FN(0x40b370, CDECLCALL, void, Command_SetCardStage, (void)) {
    uint32_t bit15 = (Event_Current & 0x8000u) >> 15;
    uint32_t hi = *(uint16_t *)ADDR(Event_Arg1);
    uint32_t edi = hi * 0x90u + bit15 * 0xd44u;

    uint32_t stage = (uint32_t)(*(uint16_t *)(ADDR(Place_Flags) + edi) >> 6) & 7u;
    uint32_t ebx = Event_Arg2;
    if (stage == 0 || (int32_t)stage > (int32_t)(ebx & 0xffffu)) {
        ebx &= 0xffffu;
    } else {
        ebx = stage;
    }

    if ((*(uint32_t *)(ADDR(Place_Card) + edi) & 0xfffu) == 0) {
        Command_State &= 0xffffbfffu;
        return;
    }

    uint32_t state = Command_State & 0x7fu;
    if (state == 0) {
        uint32_t entry = CALL(CardViews_Get, bit15, hi, 0);
        if (entry != 0) {
            uint16_t w = *(uint16_t *)(ADDR(Place_Flags) + edi);
            w = (uint16_t)(((ebx & 7u) << 6) | (w & 0xfe3fu));
            *(uint16_t *)(ADDR(Place_Flags) + edi) = w;
            *(uint32_t *)(entry + 0x18) = 4;
            *(uint32_t *)(entry + 0x1c) = 0x200;
        }
        uint32_t eax = Command_State;
        uint32_t edx = (eax + 1) ^ eax;
        edx &= 0x7fu;
        eax ^= edx;
        Command_State = eax;
    } else if (state == 1) {
        uint32_t r = CALL(CardViews_AnyMoving, Duel_CardViews);
        if ((r & 0xffu) == 0) {
            Command_State &= 0xffffbfffu;
        }
    }
}

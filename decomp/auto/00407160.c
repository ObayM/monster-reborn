#include "../decomp.h"

/* validates the active card/record against state Event_Current..a550a4 and dispatches error notifications */
GAME_FN(0x407160, CDECLCALL, void, sub_407160, (void)) {
    uint32_t esi = (GAME_VAR(uint32_t, Event_Current) & 0xffffu) >> 15;
    uint32_t edi = CALL(Card_FromKind, (uint32_t)GAME_VAR(uint16_t, Event_Arg1)) & 0xffffu;
    uint32_t cur = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    uint32_t state = GAME_VAR(uint32_t, Command_State) & 0x7fu;

    if (state == 0) {
        if (cur != 0) {
            uint32_t x = esi & 1u;
            uint8_t b = *(uint8_t *)(Player_GraveCount + 0xd44u * x);
            uint32_t v = *(uint32_t *)(0xa566ecu + 4u * (uint32_t)b + 0xd44u * x);
            uint32_t expect = ((v >> 12) & 1u) + ((v >> 24) & 0x7fu) * 2u;
            if (expect != cur) {
                CALL(Grave_BringSerialToTop, esi, cur);
                CALL(Sound_PlayMenu, 7);
                uint32_t r = CALL(Record_GetSubBlock, esi, 0xe);
                CALL(sub_43c730, r, edi);
                uint32_t obj = GAME_VAR(uint32_t, 0x5f3280) + 0x3c;
                uint32_t vt = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(vt + 0x24), obj, edi);
            }
        } else {
            uint32_t r = CALL(Record_GetSubBlock, esi, 0xe);
            if (*(uint32_t *)(r + 0x10) != edi) {
                CALL(Grave_BringToTop, esi, edi);
                CALL(Sound_PlayMenu, 7);
                uint32_t r2 = CALL(Record_GetSubBlock, esi, 0xe);
                CALL(sub_43c730, r2, edi);
                uint32_t obj = GAME_VAR(uint32_t, 0x5f3280) + 0x3c;
                uint32_t vt = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(vt + 0x24), obj, edi);
            }
        }
        {
            uint32_t a = GAME_VAR(uint32_t, Command_State);
            GAME_VAR(uint32_t, Command_State) = a ^ (((a + 1u) ^ a) & 0x7fu);
        }
    } else if (state != 1) {
        return;
    }

    {
        uint32_t r = CALL(sub_41d050, GAME_VAR(uint32_t, 0x5f300c));
        if ((r & 0xffu) == 0) {
            uint32_t v = GAME_VAR(uint32_t, Command_State);
            GAME_VAR(uint32_t, Command_State) = v & 0xffffbfffu;
        }
    }
}

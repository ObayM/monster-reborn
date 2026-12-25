#include "../decomp.h"

/* validates the active card/record against state 0xa550a0..a550a4 and dispatches error notifications */
GAME_FN(0x407160, CDECLCALL, void, sub_407160, (void)) {
    uint32_t esi = (GAME_VAR(uint32_t, 0xa550a0) & 0xffffu) >> 15;
    uint32_t edi = CALL(Card_FromKind, (uint32_t)GAME_VAR(uint16_t, 0xa550a2)) & 0xffffu;
    uint32_t cur = GAME_VAR(uint32_t, 0xa550a4) & 0xffffu;
    uint32_t state = GAME_VAR(uint32_t, 0xa558ac) & 0x7fu;

    if (state == 0) {
        if (cur != 0) {
            uint32_t x = esi & 1u;
            uint8_t b = *(uint8_t *)(Player_GraveCount + 0xd44u * x);
            uint32_t v = *(uint32_t *)(0xa566ecu + 4u * (uint32_t)b + 0xd44u * x);
            uint32_t expect = ((v >> 12) & 1u) + ((v >> 24) & 0x7fu) * 2u;
            if (expect != cur) {
                CALL(sub_56c9e0, esi, cur);
                CALL(Event_Dispatch, 7);
                uint32_t r = CALL(Record_GetSubBlock, esi, 0xe);
                CALL(sub_43c730, r, edi);
                uint32_t obj = GAME_VAR(uint32_t, 0x5f3280) + 0x3c;
                uint32_t vt = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(vt + 0x24), obj, edi);
            }
        } else {
            uint32_t r = CALL(Record_GetSubBlock, esi, 0xe);
            if (*(uint32_t *)(r + 0x10) != edi) {
                CALL(sub_56c910, esi, edi);
                CALL(Event_Dispatch, 7);
                uint32_t r2 = CALL(Record_GetSubBlock, esi, 0xe);
                CALL(sub_43c730, r2, edi);
                uint32_t obj = GAME_VAR(uint32_t, 0x5f3280) + 0x3c;
                uint32_t vt = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(vt + 0x24), obj, edi);
            }
        }
        {
            uint32_t a = GAME_VAR(uint32_t, 0xa558ac);
            GAME_VAR(uint32_t, 0xa558ac) = a ^ (((a + 1u) ^ a) & 0x7fu);
        }
    } else if (state != 1) {
        return;
    }

    {
        uint32_t r = CALL(sub_41d050, GAME_VAR(uint32_t, 0x5f300c));
        if ((r & 0xffu) == 0) {
            uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
            GAME_VAR(uint32_t, 0xa558ac) = v & 0xffffbfffu;
        }
    }
}

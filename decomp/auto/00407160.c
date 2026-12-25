#include "../decomp.h"

/* validates the active card/record against state Event_Current..a550a4 and dispatches error notifications */
GAME_FN(0x407160, CDECLCALL, void, Command_ShowGraveCard, (void)) {
    uint32_t esi = (Event_Current & 0xffffu) >> 15;
    uint32_t edi = CALL(Card_FromKind, (uint32_t)Event_Arg1) & 0xffffu;
    uint32_t cur = Event_Arg2 & 0xffffu;
    uint32_t state = Command_State & 0x7fu;

    if (state == 0) {
        if (cur != 0) {
            uint32_t x = esi & 1u;
            uint8_t b = *(uint8_t *)(ADDR(Player_GraveCount) + 0xd44u * x);
            uint32_t v = *(uint32_t *)(0xa566ecu + 4u * (uint32_t)b + 0xd44u * x);
            uint32_t expect = ((v >> 12) & 1u) + ((v >> 24) & 0x7fu) * 2u;
            if (expect != cur) {
                CALL(Grave_BringSerialToTop, esi, cur);
                CALL(Sound_PlayMenu, 7);
                uint32_t r = CALL(CardViews_GetPile, esi, 0xe);
                CALL(Pile_StartNewTop, r, edi);
                uint32_t obj = (uint32_t)DuelField_Instance + 0x3c;
                uint32_t vt = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(vt + 0x24), obj, edi);
            }
        } else {
            uint32_t r = CALL(CardViews_GetPile, esi, 0xe);
            if (*(uint32_t *)(r + 0x10) != edi) {
                CALL(Grave_BringToTop, esi, edi);
                CALL(Sound_PlayMenu, 7);
                uint32_t r2 = CALL(CardViews_GetPile, esi, 0xe);
                CALL(Pile_StartNewTop, r2, edi);
                uint32_t obj = (uint32_t)DuelField_Instance + 0x3c;
                uint32_t vt = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(vt + 0x24), obj, edi);
            }
        }
        {
            uint32_t a = Command_State;
            Command_State = a ^ (((a + 1u) ^ a) & 0x7fu);
        }
    } else if (state != 1) {
        return;
    }

    {
        uint32_t r = CALL(CardViews_AnyMoving, Duel_CardViews);
        if ((r & 0xffu) == 0) {
            uint32_t v = Command_State;
            Command_State = v & 0xffffbfffu;
        }
    }
}

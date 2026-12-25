#include "../decomp.h"

/* state-machine tick updating the game's scenario/event counters */
GAME_FN(0x4072b0, CDECLCALL, void, Command_GraveCardToSpell, (void)) {
    uint32_t ab = Event_Current;
    uint32_t side = (ab & 0xffffu) >> 15;
    uint32_t id = CALL(Card_FromKind, (ab >> 16) & 0xffffu) & 0xffffu;

    uint32_t a4 = Event_Arg2;
    uint32_t local_4 = a4 & 0xffu;
    uint32_t v5 = (a4 >> 8) & 0xffu;
    uint32_t state = Command_State & 0x7fu;

    if (state == 0) {
        uint32_t rec = CALL(CardViews_GetPile, side, 0xe);
        if (*(uint32_t *)(rec + 0x10u) != id) {
            CALL(Grave_BringToTop, side, id);
            CALL(Sound_PlayMenu, 7);
            rec = CALL(CardViews_GetPile, side, 0xe);
            CALL(Pile_StartNewTop, rec, id);
        }
        uint32_t v = Command_State;
        uint32_t d = ((v + 1u) ^ v) & 0x7fu;
        Command_State = v ^ d;
        return;
    }

    if (state == 1) {
        uint32_t r = CALL(CardViews_AnyMoving, Duel_CardViews);
        if ((r & 0xffu) == 0) {
            uint32_t a = side & 1u;
            uint32_t bval = *(uint8_t *)(ADDR(Player_GraveCount) + a * 0xd44u);

            CALL(Grave_TakeAt, side, bval - 1u, 0xa558b0u);

            uint32_t rem = (uint32_t)((int32_t)v5 % 5);
            uint32_t a5 = Moving_Card & 0xfffu;

            uint16_t local_6 = (uint16_t)((side & 1u) | 0x805cu);
            uint16_t local_8 = (uint16_t)(((rem & 0xffu) << 6) | (local_4 & 1u) | 0x800au);

            CALL(Command_ShowCardMove, a5, (uint32_t)&local_6, (uint32_t)&local_8);

            uint32_t v = Command_State;
            uint32_t d = ((v + 1u) ^ v) & 0x7fu;
            Command_State = v ^ d;
        }
        return;
    }

    if (state == 2) {
        CALL(Place_PutSpell, local_4, v5, 0xa558b0u, 1);
        Command_State &= 0xffffbfffu;
    }
}

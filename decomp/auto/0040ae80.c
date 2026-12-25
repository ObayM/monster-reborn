#include "../decomp.h"

/* periodic state-machine update: converts a card id and advances a 7-bit state counter */
GAME_FN(0x40ae80, CDECLCALL, uint32_t, Command_ShuffleCardPile, (void)) {
    uint32_t arg = (uint32_t)Event_Arg1;
    uint32_t idx = (Event_Current & 0xffffu) >> 15;
    CALL(Card_FromKind, arg);

    uint32_t state = Command_State & 0x7fu;
    uint32_t kind = Event_Arg2 & 0xffffu;

    if (state == 0) {
        uint32_t rec = CALL(CardViews_GetPile, idx, kind);
        if (rec != 0) {
            CALL(Sound_PlayMenu, 6);
            CALL(Pile_StartFlip, rec);
        }
        uint32_t old = Command_State;
        uint32_t delta = ((old + 1u) ^ old) & 0x7fu;
        uint32_t nv = old ^ delta;
        Command_State = nv;
        return nv;
    }

    if (state != 1) {
        return state - 1u;
    }

    {
        uint32_t r = CALL(CardViews_AnyMoving, Duel_CardViews);
        if ((uint8_t)r != 0) {
            return r;
        }
        uint32_t v = Command_State & ~0x4000u;
        Command_State = v;
        return v;
    }
}

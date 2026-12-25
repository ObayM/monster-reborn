#include "../decomp.h"

/* advances a 2-state global state machine; state 0 configures an entry, state 1 polls and clears a flag */
GAME_FN(0x40ad90, CDECLCALL, void, Command_PointAtHandCard, (void)) {
    uint32_t id = Event_Current;
    uint32_t bit = (id & 0xffff) >> 15;
    uint32_t hi = (id >> 16) & 0xffff;
    CALL(Card_FromKind, hi);
    uint32_t idx = Event_Arg2 & 0xffff;
    uint32_t entry = CALL(CardViews_Get, bit, 0xb, idx);
    uint32_t st = Command_State;
    uint32_t kind = st & 0x7f;
    if (kind == 0) {
        if (entry != 0) {
            uint16_t buf[2] = {0, 0};
            CALL(CardView_GetSpot, entry, &buf[1]);
            buf[0] = (uint16_t)(buf[1] | 0x8000);
            CALL(CardView_MoveTo, entry, &buf[0]);
            bit &= 1;
            *(uint32_t *)(entry + 0x18) = 1;
            *(uint32_t *)(entry + 0x1c) = 0x200;
            uint32_t *slot = (uint32_t *)ADDR(Player_State) + bit * 849;
            *slot |= 0x10;
            st = Command_State;
        }
        st ^= ((st + 1) ^ st) & 0x7f;
        Command_State = st;
        return;
    }
    if (kind == 1) {
        if (entry != 0) {
            Cursor_CardObject = entry;
        }
        uint32_t obj = Duel_CardViews;
        uint32_t r = CALL(CardViews_AnyMoving, obj);
        if ((uint8_t)r != 0) return;
        uint32_t v = Command_State;
        v &= 0xffffbfffu;
        Command_State = v;
        return;
    }
}

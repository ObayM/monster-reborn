#include "../cards.h"

/* points at a picked card of a hand: turns its view face up where it lies, then waits for the move to finish */
GAME_FN(0x40ad90, CDECLCALL, void, Command_PointAtHandCard, (void)) {
    uint32_t event = Event_Current;
    uint32_t player = (uint16_t)event >> 15;
    CALL(Card_FromKind, event >> 16);       /* the card's kind, the event's first argument */
    uint32_t index = Event_Arg2 & 0xffff;
    uint32_t view = CALL(CardViews_Get, player, 0xb, index);
    uint32_t state = Command_State;
    if ((state & 0x7f) == 0) {
        if (view != 0) {
            uint16_t spot[2] = { 0, 0 };
            CALL(CardView_GetSpot, view, &spot[1]);
            spot[0] = spot[1] | 0x8000;     /* the same place, face up */
            CALL(CardView_MoveTo, view, spot);
            FIELD(uint32_t, view, 0x18) = 1;
            FIELD(uint32_t, view, 0x1c) = 0x200;
            PLAYER_OF(player)->places[PLACE_ITSELF].state |= 1 << PLAYER_FLAG_SHUFFLE_HAND;
            state = Command_State;
        }
        GO_TO_STEP((state & 0x7f) + 1);
        return;
    }
    if ((state & 0x7f) == 1) {
        if (view != 0) Cursor_CardObject = view;
        if ((uint8_t)CALL(CardViews_AnyMoving, Duel_CardViews) != 0) return;
        END_COMMAND();
    }
}

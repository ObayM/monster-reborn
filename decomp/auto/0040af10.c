#include "../cards.h"

/* picks a random hand card: it steps the 7-bit counter on and shows the card it lands on, as an entry of kind 0xb */
GAME_FN(0x40af10, CDECLCALL, void, Command_PickRandomHandCard, (void)) {
    uint32_t player = ((Event_Current & 0xffff) >> 15) & 1;
    uint16_t hand_word = *(uint16_t *)(ADDR(Player_HandCount) + player * SIDE);
    uint32_t hand_count = hand_word & 0xff;

    if (hand_count < 2) {
        Command_State &= 0xffffbfff;
        return;
    }

    uint32_t state = Command_State;
    if ((state & 0x7f) > 0x20) {
        Command_State = state & 0xffffbfff;
        return;
    }

    uint32_t pick = ((state >> 1) & 0x3f) % hand_count;
    state ^= ((state + 1) ^ state) & 0x7f;
    Command_State = state;

    uint32_t view = CALL(CardViews_Get, player, 0xb, pick);
    if (view != 0) {
        Cursor_CardObject = view;
        CardView_HoverGlow = 1;
    }
}

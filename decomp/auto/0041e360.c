#include "../types/card_view.h"

/* Writes each card view in both hands its index within the hand, into the index bits (6 to 13) of its spot */
GAME_FN(0x41e360, THISCALL, void, CardViews_RenumberHands, (CardViews *self)) {
    Vector *hand = &self->side[0].hand;
    int sides = 2;
    do {
        int32_t count = 0;
        if (hand->first)
            count = (int32_t)(hand->last - hand->first) >> 4;
        uint32_t i = 0;
        if (count > 0) {
            uint32_t offset = 0;
            do {
                uint32_t index = i & 0xff;
                CardView *view = (CardView *)*(uint32_t *)(hand->first + offset + 4);
                offset += 0x10;
                i++;
                view->spot.word = (uint16_t)((index << 6) | (view->spot.word & 0xc03f));
            } while ((int32_t)i < count);
        }
        hand = (Vector *)((uint8_t *)hand + 0x460);
        sides--;
    } while (sides != 0);
}

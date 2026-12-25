#include "../types/card_view.h"

/* finds the view of one of a player's cards: places 0 to 10 are table slots, place 0xb is the hand */
GAME_FN(0x41cee0, CDECLCALL, int32_t, CardViews_Get, (int32_t player, int32_t place, uint32_t index)) {
    SideViews *side = &((CardViews *)(uintptr_t)Duel_CardViews)->side[player];

    if (place == 0xb) {
        SharedRef *cards = (SharedRef *)side->hand.first;
        if (cards) {
            int32_t count = (int32_t)(side->hand.last - side->hand.first) >> 4;
            if (index < (uint32_t)count) {
                void *view = cards[index].obj;
                if (view) return (int32_t)(uintptr_t)view;
            }
        }
        return 0;
    }
    if (place > 0xa) return 0;

    int32_t slot;
    if (place + (int32_t)index <= 10) {
        slot = place + (int32_t)index;
    } else if ((int32_t)index < 0x10) {
        slot = place;
    } else {
        slot = place + 0x10;    /* the second row */
    }
    return (int32_t)(uintptr_t)side->table[slot].obj;
}

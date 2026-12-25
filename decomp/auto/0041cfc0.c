#include "../types/card_view.h"

/* whether the card view in a slot has arrived (move_progress 0x100). The upper 24 bits of the result
 * are whatever the original left in EAX, so they are kept as the old code produced them */
GAME_FN(0x41cfc0, CDECLCALL, uint32_t, CardViews_IsSettled, (uint32_t player, uint32_t place, uint32_t index)) {
    SideViews *side = &((CardViews *)Duel_CardViews)->side[player];
    CardView *view;
    if (place == 0xb) {
        SharedRef *cards = (SharedRef *)side->hand.first;
        if (cards == NULL)
            return (uint32_t)side & 0xffffff00u;
        int32_t count = (int32_t)(side->hand.last - side->hand.first) >> 4;
        if (index >= (uint32_t)count)
            return index & 0xffffff00u;
        view = (CardView *)cards[index].obj;
        if (view == NULL)
            return 0;
    } else {
        uint32_t slot = index + place;
        if ((int32_t)slot >= 0x10)
            return (uint32_t)side & 0xffffff00u;
        view = (CardView *)side->table[slot].obj;
        if (view == NULL)
            return 0;
    }
    return ((uint32_t)view & 0xffffff00u) | (view->move_progress == 0x100 ? 1u : 0u);
}

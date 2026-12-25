#include "../types/cursor.h"

/* a picked card's id, or 0 when for this reason only face-up cards of the player not on screen count and Card_IsFaceUp refuses */
GAME_FN(0x40caf0, CDECLCALL, uint32_t, Selection_GetCardValidated, (uint32_t index)) {
    uint32_t owner = SELECTION.cards[index].owner;

    if (SELECTION.why == 4 && owner == (~SEATS.viewer & 1)) {
        if (CALL(Card_IsFaceUp, owner, PLACE_BANISHED, index) == 0) {
            return 0;
        }
    }

    return SELECTION.cards[index].id;
}

#include "../types/cursor.h"

/* the first untaken card of this kind with the given owner bit */
GAME_FN(0x5afd90, CDECLCALL, int32_t, Selection_FindKindOf, (uint32_t owner, uint32_t kind)) {
    uint32_t id = CALL(Card_FromKind, kind) & 0xffff;
    int32_t count = (int32_t)SELECTION.count;

    for (int32_t i = 0; i < count; i++) {
        if (CALL(Selection_IsTaken, (uint32_t)i) != 0)
            continue;
        Card *card = &SELECTION.cards[i];
        if (card->id == id && card->owner == owner)
            return i;
    }
    return -1;
}

#include "../types/cursor.h"

/* the first untaken card of the selection of this kind */
GAME_FN(0x5afc30, CDECLCALL, int32_t, Selection_FindKind, (uint32_t kind)) {
    uint16_t id = (uint16_t)CALL(Card_FromKind, kind);
    for (int32_t i = 0; i < (int32_t)SELECTION.count; i++) {
        if (CALL(Selection_IsTaken, (uint32_t)i) == 0 && SELECTION.cards[i].id == id)
            return i;
    }
    return -1;
}

#include "../types/cursor.h"

/* an untaken card that isn't of the given kind, or any untaken one if there is no other */
GAME_FN(0x5afca0, CDECLCALL, int32_t, Selection_FindOther, (uint32_t kind)) {
    uint32_t id = CALL(Card_FromKind, kind) & 0xffff;

    int32_t eligible = 0;
    for (int32_t i = 0; i < (int32_t)SELECTION.count; i++) {
        if (CALL(Selection_IsTaken, i) == 0 && SELECTION.cards[i].id != id)
            eligible++;
    }

    if (eligible != 0) {
        int32_t pick = CALL(Rand_Range, eligible);
        for (int32_t i = 0; i < (int32_t)SELECTION.count; i++) {
            if (CALL(Selection_IsTaken, i) == 0 && SELECTION.cards[i].id != id) {
                if (pick == 0)
                    return i;
                pick--;
            }
        }
        return -1;
    }

    for (int32_t i = 0; i < (int32_t)SELECTION.count; i++) {
        if (CALL(Selection_IsTaken, i) == 0)
            return i;
    }
    return -1;
}

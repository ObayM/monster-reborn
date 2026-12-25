#include "../types/cursor.h"

/* picks the first card that was picked at the given number, 0xffff if there is none */
GAME_FN(0x40ccb0, CDECLCALL, void, Selection_FindIndexByNumber, (uint32_t number)) {
    uint32_t count = SELECTION.count;
    for (uint32_t i = 0; i < count; ++i) {
        if (SELECTION.marks[i].number == number) {
            SELECTION.picked = i;
            return;
        }
    }
    SELECTION.picked = 0xffff;
}

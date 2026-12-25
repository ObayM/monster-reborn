#include "../types/cursor.h"

/* keeps the low five bits of the reason and sets when the card was picked */
GAME_FN(0x40cc60, CDECLCALL, int32_t, Selection_SetNumber, (int32_t index, uint32_t value)) {
    if (index < 0x80) {
        uint16_t *mark = (uint16_t *)&SELECTION.marks[index];
        *mark = (*mark & 0x1f) + (value << 8);
    }
    return index;
}

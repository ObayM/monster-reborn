#include "../types/cursor.h"

GAME_FN(0x40cc90, CDECLCALL, uint32_t, Selection_GetNumber, (uint32_t index)) {
    return SELECTION.marks[index].number;
}

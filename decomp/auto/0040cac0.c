#include "../types/cursor.h"

/* what the picked card was offered for, without the higher bits */
GAME_FN(0x40cac0, CDECLCALL, uint32_t, Selection_GetPickedType, (void)) {
    return SELECTION.marks[SELECTION.picked].reason & 0x1f;
}

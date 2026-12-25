#include "../types/cursor.h"

GAME_FN(0x40cae0, CDECLCALL, uint32_t, Selection_GetCount, (void)) {
    return SELECTION.count;
}

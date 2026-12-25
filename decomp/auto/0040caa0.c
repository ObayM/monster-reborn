#include "../types/cursor.h"

GAME_FN(0x40caa0, CDECLCALL, void, Selection_Pick, (uint32_t value)) {
    SELECTION.picked = value;
}

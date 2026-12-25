#include "../types/cursor.h"

GAME_FN(0x5b88d0, CDECLCALL, uint32_t, Cursor_HasMoved, (void)) {
    if (CURSOR.old.index == CURSOR.now.index
        && CURSOR.old.player == CURSOR.now.player
        && CURSOR.old.place == CURSOR.now.place) {
        return 0;
    }
    return 1;
}

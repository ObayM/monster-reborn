#include "../decomp.h"

GAME_FN(0x5b88d0, CDECLCALL, uint32_t, Cursor_HasMoved, (void)) {
    if (Cursor_OldIndex == Cursor_Index
        && Cursor_OldPlayer == Cursor_Player
        && Cursor_OldPlace == Cursor_Place) {
        return 0;
    }
    return 1;
}

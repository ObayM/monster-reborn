#include "../decomp.h"

GAME_FN(0x5b88d0, CDECLCALL, uint32_t, Cursor_HasMoved, (void)) {
    if (GAME_VAR(uint32_t, Cursor_OldIndex) == GAME_VAR(uint32_t, Cursor_Index)
        && GAME_VAR(uint32_t, Cursor_OldPlayer) == GAME_VAR(uint32_t, Cursor_Player)
        && GAME_VAR(uint32_t, Cursor_OldPlace) == GAME_VAR(uint32_t, Cursor_Place)) {
        return 0;
    }
    return 1;
}

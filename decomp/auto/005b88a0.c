#include "../decomp.h"

GAME_FN(0x5b88a0, CDECLCALL, void, Cursor_Remember, (void)) {
    uint32_t a = GAME_VAR(uint32_t, Cursor_Index);
    uint32_t b = GAME_VAR(uint32_t, Cursor_Player);
    uint32_t c = GAME_VAR(uint32_t, Cursor_Place);
    GAME_VAR(uint32_t, Cursor_OldIndex) = a;
    GAME_VAR(uint32_t, Cursor_OldPlayer) = b;
    GAME_VAR(uint32_t, Cursor_OldPlace) = c;
}

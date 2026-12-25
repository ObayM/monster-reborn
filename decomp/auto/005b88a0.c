#include "../decomp.h"

GAME_FN(0x5b88a0, CDECLCALL, void, Cursor_Remember, (void)) {
    uint32_t a = Cursor_Index;
    uint32_t b = Cursor_Player;
    uint32_t c = Cursor_Place;
    Cursor_OldIndex = a;
    Cursor_OldPlayer = b;
    Cursor_OldPlace = c;
}

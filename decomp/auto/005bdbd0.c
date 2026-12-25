#include "../decomp.h"

GAME_FN(0x5bdbd0, CDECLCALL, uint32_t, Cursor_Set, (uint32_t a, int32_t b, int32_t c)) {
    Cursor_WantedPlayer = a;
    Cursor_WantedPlace = b;
    Cursor_WantedIndex = c;
    if (b == 0) {
        if (c == 10) {
            Cursor_WantedPlace = c;
            Cursor_WantedIndex = b;
            return CALL(Cursor_MovePointer, a, b, c);
        }
        if (c >= 5) {
            Cursor_WantedIndex = c - 5;
            Cursor_WantedPlace = 5;
        }
    }
    return CALL(Cursor_MovePointer, a, b, c);
}

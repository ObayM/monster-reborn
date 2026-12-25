#include "../decomp.h"

GAME_FN(0x5bdbd0, CDECLCALL, uint32_t, Cursor_Set, (uint32_t a, int32_t b, int32_t c)) {
    GAME_VAR(uint32_t, 0xa55050) = a;
    GAME_VAR(int32_t, 0xa55054) = b;
    GAME_VAR(int32_t, 0xa55058) = c;
    if (b == 0) {
        if (c == 10) {
            GAME_VAR(int32_t, 0xa55054) = c;
            GAME_VAR(int32_t, 0xa55058) = b;
            return CALL(Cursor_MovePointer, a, b, c);
        }
        if (c >= 5) {
            GAME_VAR(int32_t, 0xa55058) = c - 5;
            GAME_VAR(int32_t, 0xa55054) = 5;
        }
    }
    return CALL(Cursor_MovePointer, a, b, c);
}

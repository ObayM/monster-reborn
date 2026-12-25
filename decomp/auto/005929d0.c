#include "../decomp.h"

GAME_FN(0x5929d0, CDECLCALL, void, Hint_WrongTarget, (void)) {
    int32_t v = GAME_VAR(int32_t, ADDR(Cursor_Place));
    if (v >= 0 && v < 0xc) {
        CALL(Hint_Set, 9);
    }
}

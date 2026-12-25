#include "../decomp.h"

/* sets the hint when the cursor is on the table */
GAME_FN(0x5929d0, CDECLCALL, void, Hint_WrongTarget, (void)) {
    int32_t place = GAME_VAR(int32_t, ADDR(Cursor_Place));
    if (place >= 0 && place < 12) {
        CALL(Hint_Set, 9);
    }
}
